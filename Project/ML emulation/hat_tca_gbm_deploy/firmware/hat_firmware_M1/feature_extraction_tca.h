// ==============================================================================
// feature_extraction_tca.h - ESP32-S3 C++ Feature Extractor for TCA-GBM
// ==============================================================================
// Paper: "Temporal Context-Augmented Gradient Boosting for Resource-Constrained
//         Head Gesture Recognition" (COMSNETS 2027)
// Target Architecture: ESP32-S3 + BNO085 IMU (100 Hz sampling)
// Layers:
//   Layer 1: Gesture Boundary FSM (GPSM: Variable-Length Kinematic Bounding)
//   Layer 2: Intra-Gesture Phase Detector (IGPD: Primitive Decomposition)
//   Layer 3: TCA Feature Extractor (K59 / K50 deployable features)
// ==============================================================================

#ifndef FEATURE_EXTRACTION_TCA_H
#define FEATURE_EXTRACTION_TCA_H

#include <math.h>
#include <stdint.h>
#include <string.h>
#include <float.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846f
#endif

#define MAX_GESTURE_SAMPLES 450   // Up to 4.5s @ 100Hz
#define MAX_PHASES 6              // Up to 6 ordered submovements (K_max = 6)

// Sensor sample representation
struct SensorSample {
    float ax, ay, az;             // Accelerometer (m/s^2)
    float gx, gy, gz;             // Calibrated Gyroscope (rad/s)
    float qw, qx, qy, qz;         // Game Rotation Vector quaternion
    uint32_t timestamp_ms;
};

// Gesture metadata produced by Layer 1 FSM
struct GestureMetadata {
    int start_idx;
    int end_idx;
    int peak_idx;
    float onset_duration_ms;
    float return_duration_ms;
    float total_duration_ms;
    float peak_gyro_mag;
    float direction_lock;
    float accum_yaw_arc_deg;
    bool is_valid;
};

// Submovement primitive structure for Layer 2 IGPD
enum PhaseType {
    PHASE_NONE = 0,
    PHASE_YAW_POS,
    PHASE_YAW_NEG,
    PHASE_PITCH_POS,
    PHASE_PITCH_NEG,
    PHASE_ROLL_POS,
    PHASE_ROLL_NEG,
    PHASE_DIAGONAL,
    PHASE_INTERNAL_PAUSE
};

struct PhaseInfo {
    PhaseType type;
    float peak_gmag;
    float duration_ms;
    int peak_idx;
};

// ==============================================================================
// QUATERNION MATH HELPERS
// ==============================================================================
struct Quat {
    float w, x, y, z;

    Quat() : w(1.0f), x(0.0f), y(0.0f), z(0.0f) {}
    Quat(float _w, float _x, float _y, float _z) : w(_w), x(_x), y(_y), z(_z) {}

    Quat normalize() const {
        float norm = sqrtf(w*w + x*x + y*y + z*z);
        if (norm < 1e-9f) return Quat(1.0f, 0.0f, 0.0f, 0.0f);
        float inv = 1.0f / norm;
        return Quat(w * inv, x * inv, y * inv, z * inv);
    }

    Quat conjugate() const {
        return Quat(w, -x, -y, -z);
    }

    Quat multiply(const Quat& o) const {
        return Quat(
            w*o.w - x*o.x - y*o.y - z*o.z,
            w*o.x + x*o.w + y*o.z - z*o.y,
            w*o.y - x*o.z + y*o.w + z*o.x,
            w*o.z + x*o.y - y*o.x + z*o.w
        );
    }

    float dot(const Quat& o) const {
        return w*o.w + x*o.x + y*o.y + z*o.z;
    }
};

inline void compute_net_rotation(Quat q_start, Quat q_end, float &angle_deg, float axis[3]) {
    q_start = q_start.normalize();
    q_end = q_end.normalize();
    float d = q_start.dot(q_end);
    if (d < 0.0f) {
        q_end = Quat(-q_end.w, -q_end.x, -q_end.y, -q_end.z);
        d = -d;
    }
    if (d > 1.0f) d = 1.0f;
    if (d < -1.0f) d = -1.0f;
    angle_deg = 2.0f * acosf(d) * (180.0f / M_PI);

    Quat q_diff = q_start.conjugate().multiply(q_end);
    float norm = sqrtf(q_diff.x*q_diff.x + q_diff.y*q_diff.y + q_diff.z*q_diff.z);
    if (norm > 1e-6f) {
        axis[0] = q_diff.x / norm;
        axis[1] = q_diff.y / norm;
        axis[2] = q_diff.z / norm;
    } else {
        axis[0] = 0.0f; axis[1] = 0.0f; axis[2] = 0.0f;
    }
}

// ==============================================================================
// LAYER 1: GESTURE PHASE STATE MACHINE (GPSM)
// ==============================================================================
class GesturePhaseFSM {
public:
    enum State {
        STATE_REST = 0,
        STATE_ONSET = 1,
        STATE_PEAK = 2,
        STATE_RETURN = 3,
        STATE_COMPLETION = 4
    };

    State state;
    float rest_thresh;          // 8 deg/s (0.1396 rad/s)
    float motion_thresh;        // 25 deg/s (0.4363 rad/s)
    float rest_duration_ms;     // 200 ms
    float min_gesture_ms;       // 300 ms
    float max_gesture_ms_base;  // 4500 ms safety ceiling
    float lpf_alpha;            // 0.3
    float debounce_ms;          // 50 ms
    float baseline_dot_thresh;  // 0.975

    float cooldown_ms;          // 500 ms post-fire cooling guard
    float cooldown_counter_ms;  // Current cooldown countdown

    float gyro_mag_filtered;
    float motion_counter_ms;
    float rest_counter_ms;
    float motion_enter_time_ms;
    float onset_time_ms;
    float peak_time_ms;
    float return_time_ms;
    int gesture_start_idx;
    int peak_idx;
    float peak_gyro_mag;
    float direction_lock;
    float accum_yaw_arc_deg;
    float max_gesture_ms;
    Quat q_start;

    SensorSample buffer[MAX_GESTURE_SAMPLES];
    int buf_len;

    GesturePhaseFSM() {
        rest_thresh = 8.0f * (M_PI / 180.0f);
        motion_thresh = 25.0f * (M_PI / 180.0f);
        rest_duration_ms = 500.0f; // 500ms: prevents premature split during inter-stroke pause
        min_gesture_ms = 1100.0f;  // 1100ms: captures full multi-stroke gestures, rejects twitches
        max_gesture_ms_base = 4500.0f;
        lpf_alpha = 0.3f;
        debounce_ms = 35.0f; // Tuned: 35ms captures smooth pitch-up onsets
        baseline_dot_thresh = 0.975f;
        cooldown_ms = 500.0f; // 500ms post-fire cooling guard
        reset();
    }

    void reset() {
        state = STATE_REST;
        gyro_mag_filtered = 0.0f;
        motion_counter_ms = 0.0f;
        rest_counter_ms = 0.0f;
        cooldown_counter_ms = 0.0f;
        motion_enter_time_ms = 0.0f;
        onset_time_ms = 0.0f;
        peak_time_ms = 0.0f;
        return_time_ms = 0.0f;
        gesture_start_idx = 0;
        peak_idx = 0;
        peak_gyro_mag = 0.0f;
        direction_lock = 0.0f;
        accum_yaw_arc_deg = 0.0f;
        max_gesture_ms = max_gesture_ms_base;
        q_start = Quat(1.0f, 0.0f, 0.0f, 0.0f);
        buf_len = 0;
    }

    bool processSample(const SensorSample& sample, GestureMetadata& outMeta, float dt = 0.01f) {
        outMeta.is_valid = false;
        float dt_ms = dt * 1000.0f;

        float gyro_mag = sqrtf(sample.gx*sample.gx + sample.gy*sample.gy + sample.gz*sample.gz);
        gyro_mag_filtered = lpf_alpha * gyro_mag + (1.0f - lpf_alpha) * gyro_mag_filtered;

        Quat q_cur(sample.qw, sample.qx, sample.qy, sample.qz);
        bool near_baseline = true;
        if (state != STATE_REST) {
            Quat q_norm = q_cur.normalize();
            float dot_start = fabsf(q_start.dot(q_norm));
            near_baseline = (dot_start >= baseline_dot_thresh);
        }

        // Universal Timeout Check with Graceful Return
        if (state == STATE_ONSET || state == STATE_PEAK || state == STATE_RETURN) {
            float elapsed_ms = (float)sample.timestamp_ms - motion_enter_time_ms;
            float effective_max_ms = max_gesture_ms;
            if (accum_yaw_arc_deg > 180.0f) {
                effective_max_ms = max_gesture_ms_base * 1.25f;
            }

            if (elapsed_ms > effective_max_ms) {
                if (state == STATE_ONSET || state == STATE_PEAK) {
                    state = STATE_RETURN;
                    return_time_ms = (float)sample.timestamp_ms;
                } else if (state == STATE_RETURN) {
                    if ((gyro_mag_filtered < rest_thresh * 1.5f) || near_baseline || (elapsed_ms > effective_max_ms + 600.0f)) {
                        state = STATE_COMPLETION;
                    }
                }
            }
        }

        // FSM Transitions
        if (state == STATE_REST) {
            if (cooldown_counter_ms > 0.0f) {
                cooldown_counter_ms -= dt_ms;
                motion_counter_ms = 0.0f;
            } else if (gyro_mag_filtered > motion_thresh) {
                motion_counter_ms += dt_ms;
                if (motion_counter_ms >= debounce_ms) {
                    state = STATE_ONSET;
                    buf_len = 0;
                    if (buf_len < MAX_GESTURE_SAMPLES) buffer[buf_len++] = sample;

                    motion_enter_time_ms = (float)sample.timestamp_ms;
                    onset_time_ms = (float)sample.timestamp_ms;
                    peak_gyro_mag = gyro_mag;
                    peak_idx = 0;
                    rest_counter_ms = 0.0f;
                    accum_yaw_arc_deg = 0.0f;
                    max_gesture_ms = max_gesture_ms_base;
                    q_start = q_cur.normalize();

                    float abs_gx = fabsf(sample.gx), abs_gy = fabsf(sample.gy), abs_gz = fabsf(sample.gz);
                    if (abs_gz >= abs_gx && abs_gz >= abs_gy) {
                        direction_lock = (sample.gz > 0.0f) ? 1.0f : -1.0f;
                    } else if (abs_gy >= abs_gx) {
                        direction_lock = (sample.gy > 0.0f) ? 1.0f : -1.0f;
                    } else {
                        direction_lock = (sample.gx > 0.0f) ? 1.0f : -1.0f;
                    }
                }
            } else {
                motion_counter_ms = 0.0f;
            }
        }
        else if (state == STATE_ONSET) {
            if (buf_len < MAX_GESTURE_SAMPLES) buffer[buf_len++] = sample;
            accum_yaw_arc_deg += fabsf(sample.gz) * dt * (180.0f / M_PI);

            if (gyro_mag > peak_gyro_mag) {
                peak_gyro_mag = gyro_mag;
                peak_idx = buf_len - 1;
            }

            if (((float)sample.timestamp_ms - onset_time_ms >= 100.0f) || (gyro_mag < 0.9f * peak_gyro_mag)) {
                state = STATE_PEAK;
                peak_time_ms = (float)sample.timestamp_ms;
            }
        }
        else if (state == STATE_PEAK) {
            if (buf_len < MAX_GESTURE_SAMPLES) buffer[buf_len++] = sample;
            accum_yaw_arc_deg += fabsf(sample.gz) * dt * (180.0f / M_PI);

            if (gyro_mag > peak_gyro_mag) {
                peak_gyro_mag = gyro_mag;
                peak_idx = buf_len - 1;
                peak_time_ms = (float)sample.timestamp_ms;
            }

            // Adaptive circular drop threshold: prevent mid-circle premature cutoffs
            float drop_ratio = (accum_yaw_arc_deg > 90.0f) ? 0.45f : 0.70f;
            if (gyro_mag_filtered < drop_ratio * peak_gyro_mag) {
                state = STATE_RETURN;
                return_time_ms = (float)sample.timestamp_ms;
                rest_counter_ms = 0.0f;
            }
        }
        else if (state == STATE_RETURN) {
            if (buf_len < MAX_GESTURE_SAMPLES) buffer[buf_len++] = sample;
            accum_yaw_arc_deg += fabsf(sample.gz) * dt * (180.0f / M_PI);

            // Stroke-2 Revive: If user initiates second stroke, return to STATE_PEAK
            if (gyro_mag_filtered > motion_thresh * 1.2f) {
                state = STATE_PEAK;
                rest_counter_ms = 0.0f;
                if (gyro_mag > peak_gyro_mag) {
                    peak_gyro_mag = gyro_mag;
                    peak_idx = buf_len - 1;
                    peak_time_ms = (float)sample.timestamp_ms;
                }
            } else if (gyro_mag_filtered < rest_thresh) {
                rest_counter_ms += dt_ms;
                bool is_completed = (near_baseline && rest_counter_ms >= rest_duration_ms) || (rest_counter_ms >= 600.0f);
                if (is_completed) {
                    state = STATE_COMPLETION;
                }
            } else {
                rest_counter_ms = 0.0f;
            }
        }

        if (state == STATE_COMPLETION) {
            float duration_ms = (float)sample.timestamp_ms - motion_enter_time_ms;
            if (duration_ms >= min_gesture_ms && buf_len >= 15) {
                outMeta.start_idx = 0;
                outMeta.end_idx = buf_len - 1;
                outMeta.peak_idx = peak_idx;
                outMeta.onset_duration_ms = (peak_time_ms > onset_time_ms) ? (peak_time_ms - onset_time_ms) : 0.0f;
                outMeta.return_duration_ms = ((float)sample.timestamp_ms > return_time_ms) ? ((float)sample.timestamp_ms - return_time_ms) : 0.0f;
                outMeta.total_duration_ms = duration_ms;
                outMeta.peak_gyro_mag = peak_gyro_mag;
                outMeta.direction_lock = direction_lock;
                outMeta.accum_yaw_arc_deg = accum_yaw_arc_deg;
                outMeta.is_valid = true;
            }

            state = STATE_REST;
            motion_counter_ms = 0.0f;
            rest_counter_ms = 0.0f;
            cooldown_counter_ms = cooldown_ms;
            return outMeta.is_valid;
        }

        return false;
    }
};

// ==============================================================================
// LAYER 2: INTRA-GESTURE PHASE DETECTOR (IGPD)
// ==============================================================================
class IntraGesturePhaseDetector {
public:
    float min_peak_rad_s;
    float min_valley_rad_s;
    float pause_min_dur_ms;
    float baseline_dot_thresh;

    IntraGesturePhaseDetector() {
        min_peak_rad_s = 20.0f * (M_PI / 180.0f);
        min_valley_rad_s = 10.0f * (M_PI / 180.0f);
        pause_min_dur_ms = 80.0f;
        baseline_dot_thresh = 0.975f;
    }

    int detectPhases(const SensorSample* samples, int n, PhaseInfo* outPhases, int max_out, float dt = 0.01f) {
        if (n < 10 || max_out <= 0) return 0;

        static float gmag[MAX_GESTURE_SAMPLES];
        for (int i = 0; i < n; i++) {
            gmag[i] = sqrtf(samples[i].gx*samples[i].gx + samples[i].gy*samples[i].gy + samples[i].gz*samples[i].gz);
        }

        Quat q_start(samples[0].qw, samples[0].qx, samples[0].qy, samples[0].qz);
        q_start = q_start.normalize();

        static int peaks[20];
        int num_peaks = 0;
        for (int i = 1; i < n - 1; i++) {
            if (gmag[i] > gmag[i-1] && gmag[i] >= gmag[i+1] && gmag[i] >= min_peak_rad_s) {
                if (num_peaks == 0 || (i - peaks[num_peaks - 1]) >= 8) {
                    if (num_peaks < 20) peaks[num_peaks++] = i;
                }
            }
        }

        if (num_peaks == 0) {
            int max_idx = 0;
            float max_val = gmag[0];
            for (int i = 1; i < n; i++) {
                if (gmag[i] > max_val) { max_val = gmag[i]; max_idx = i; }
            }
            if (max_val >= min_peak_rad_s * 0.8f) {
                peaks[0] = max_idx;
                num_peaks = 1;
            } else {
                return 0;
            }
        }

        static int valley_indices[20];
        for (int i = 0; i < num_peaks - 1; i++) {
            int p_cur = peaks[i];
            int p_next = peaks[i+1];
            int v_min_idx = p_cur;
            float v_min_val = gmag[p_cur];
            for (int j = p_cur + 1; j <= p_next; j++) {
                if (gmag[j] < v_min_val) { v_min_val = gmag[j]; v_min_idx = j; }
            }
            valley_indices[i] = v_min_idx;
        }

        static int b_left[20], b_right[20], b_peak[20];
        for (int i = 0; i < num_peaks; i++) {
            int p = peaks[i];
            b_peak[i] = p;
            if (i == 0) {
                int left = p;
                while (left > 0 && gmag[left] > min_valley_rad_s) left--;
                b_left[i] = left;
            } else {
                b_left[i] = valley_indices[i - 1];
            }

            if (i == num_peaks - 1) {
                int right = p;
                while (right < n - 1 && gmag[right] > min_valley_rad_s) right++;
                b_right[i] = right;
            } else {
                b_right[i] = valley_indices[i];
            }
        }

        int min_pause_samples = (int)(pause_min_dur_ms / (dt * 1000.0f));
        if (min_pause_samples < 6) min_pause_samples = 6;

        static PhaseInfo raw_phases[30];
        int raw_count = 0;

        for (int i = 0; i < num_peaks && raw_count < 28; i++) {
            int left = b_left[i];
            int right = b_right[i];
            int p = b_peak[i];

            if (i > 0) {
                int prev_p = b_peak[i - 1];
                int quiet_len = 0;
                float quiet_min = 1e9f;
                for (int j = prev_p; j <= p; j++) {
                    if (gmag[j] < min_valley_rad_s) {
                        quiet_len++;
                        if (gmag[j] < quiet_min) quiet_min = gmag[j];
                    }
                }
                if (quiet_len >= min_pause_samples) {
                    int quiet_mid_idx = prev_p + (p - prev_p) / 2;
                    Quat q_mid(samples[quiet_mid_idx].qw, samples[quiet_mid_idx].qx,
                               samples[quiet_mid_idx].qy, samples[quiet_mid_idx].qz);
                    q_mid = q_mid.normalize();
                    float dot_mid = fabsf(q_start.dot(q_mid));
                    if (dot_mid < baseline_dot_thresh) {
                        raw_phases[raw_count].type = PHASE_INTERNAL_PAUSE;
                        raw_phases[raw_count].peak_gmag = (quiet_min < 1e8f) ? quiet_min : 0.0f;
                        raw_phases[raw_count].duration_ms = (float)quiet_len * dt * 1000.0f;
                        raw_phases[raw_count].peak_idx = b_right[i - 1];
                        raw_count++;
                    }
                }
            }

            float gx_p = samples[p].gx, gy_p = samples[p].gy, gz_p = samples[p].gz;
            float agx = fabsf(gx_p), agy = fabsf(gy_p), agz = fabsf(gz_p);
            float pmag = gmag[p];

            bool coupled_yz = (agy > 0.35f * agz) && (agz > 0.35f * agy) && (agz > 0.279f) && (agy > 0.279f);
            bool coupled_xy = (agx > 0.35f * agy) && (agy > 0.35f * agx) && (agx > 0.279f) && (agy > 0.279f);
            bool coupled_xz = (agx > 0.35f * agz) && (agz > 0.35f * agx) && (agx > 0.279f) && (agz > 0.279f);
            bool coupled_tri = (agx > 0.25f * pmag) && (agy > 0.25f * pmag) && (agz > 0.25f * pmag) && (pmag > 0.349f);

            PhaseType ptype;
            if (coupled_yz || coupled_xy || coupled_xz || coupled_tri) {
                ptype = PHASE_DIAGONAL;
            } else if (agz >= agx && agz >= agy) {
                ptype = (gz_p > 0.0f) ? PHASE_YAW_POS : PHASE_YAW_NEG;
            } else if (agy >= agx) {
                ptype = (gy_p > 0.0f) ? PHASE_PITCH_POS : PHASE_PITCH_NEG;
            } else {
                ptype = (gx_p > 0.0f) ? PHASE_ROLL_POS : PHASE_ROLL_NEG;
            }

            float sub_dur_ms = (float)(right - left) * dt * 1000.0f;
            if (sub_dur_ms < 10.0f) sub_dur_ms = 10.0f;

            raw_phases[raw_count].type = ptype;
            raw_phases[raw_count].peak_gmag = pmag;
            raw_phases[raw_count].duration_ms = sub_dur_ms;
            raw_phases[raw_count].peak_idx = p;
            raw_count++;
        }

        int merged_count = 0;
        for (int i = 0; i < raw_count && merged_count < max_out; i++) {
            if (merged_count > 0 && outPhases[merged_count - 1].type == raw_phases[i].type && raw_phases[i].type != PHASE_INTERNAL_PAUSE) {
                outPhases[merged_count - 1].duration_ms += raw_phases[i].duration_ms;
                if (raw_phases[i].peak_gmag > outPhases[merged_count - 1].peak_gmag) {
                    outPhases[merged_count - 1].peak_gmag = raw_phases[i].peak_gmag;
                }
            } else {
                if (merged_count < max_out) {
                    outPhases[merged_count] = raw_phases[i];
                    merged_count++;
                }
            }
        }

        return merged_count;
    }
};

// ==============================================================================
// LAYER 3: TCA FEATURE EXTRACTOR (K59 Selected Features)
// ==============================================================================
class TCAFeatureExtractor {
private:
    IntraGesturePhaseDetector igpd;

public:
    void extractFeatures127(const SensorSample* samples, int n, const GestureMetadata& meta, float outFeatures[127], float dt = 0.01f) {
        if (n <= 0) {
            memset(outFeatures, 0, 127 * sizeof(float));
            return;
        }

        double sum_ax = 0, sum_ay = 0, sum_az = 0;
        double sum_gx = 0, sum_gy = 0, sum_gz = 0;

        float max_gx_deg = 0, max_gy_deg = 0, max_gz_deg = 0;
        float min_acc_mag = FLT_MAX, max_acc_mag = -FLT_MAX;
        float max_gyro_mag = 0.0f;

        static float gmag_arr[MAX_GESTURE_SAMPLES];
        static float amag_arr[MAX_GESTURE_SAMPLES];

        for (int i = 0; i < n; i++) {
            float ax = samples[i].ax, ay = samples[i].ay, az = samples[i].az;
            float gx = samples[i].gx, gy = samples[i].gy, gz = samples[i].gz;

            sum_ax += ax; sum_ay += ay; sum_az += az;
            sum_gx += gx; sum_gy += gy; sum_gz += gz;

            float agx_deg = fabsf(gx) * (180.0f / M_PI);
            float agy_deg = fabsf(gy) * (180.0f / M_PI);
            float agz_deg = fabsf(gz) * (180.0f / M_PI);

            if (agx_deg > max_gx_deg) max_gx_deg = agx_deg;
            if (agy_deg > max_gy_deg) max_gy_deg = agy_deg;
            if (agz_deg > max_gz_deg) max_gz_deg = agz_deg;

            float amag = sqrtf(ax*ax + ay*ay + az*az);
            float gmag = sqrtf(gx*gx + gy*gy + gz*gz);

            amag_arr[i] = amag;
            gmag_arr[i] = gmag;

            if (amag < min_acc_mag) min_acc_mag = amag;
            if (amag > max_acc_mag) max_acc_mag = amag;
            if (gmag > max_gyro_mag) max_gyro_mag = gmag;
        }

        float mean_ax = (float)(sum_ax / n);
        float mean_ay = (float)(sum_ay / n);
        float mean_az = (float)(sum_az / n);
        float mean_gx = (float)(sum_gx / n);
        float mean_gy = (float)(sum_gy / n);
        float mean_gz = (float)(sum_gz / n);

        double var_ax = 0, var_ay = 0, var_az = 0;
        double var_gx = 0, var_gy = 0, var_gz = 0;
        double sum_amag = 0, sum_gmag = 0;

        for (int i = 0; i < n; i++) {
            float dax = samples[i].ax - mean_ax;
            float day = samples[i].ay - mean_ay;
            float daz = samples[i].az - mean_az;
            float dgx = samples[i].gx - mean_gx;
            float dgy = samples[i].gy - mean_gy;
            float dgz = samples[i].gz - mean_gz;

            var_ax += dax * dax;
            var_ay += day * day;
            var_az += daz * daz;
            var_gx += dgx * dgx;
            var_gy += dgy * dgy;
            var_gz += dgz * dgz;

            sum_amag += amag_arr[i];
            sum_gmag += gmag_arr[i];
        }

        float std_ax = sqrtf((float)(var_ax / n));
        float std_ay = sqrtf((float)(var_ay / n));
        float std_az = sqrtf((float)(var_az / n));
        float std_gx = sqrtf((float)(var_gx / n));
        float std_gy = sqrtf((float)(var_gy / n));
        float std_gz = sqrtf((float)(var_gz / n));

        float mean_amag = (float)(sum_amag / n);
        float mean_gmag = (float)(sum_gmag / n);

        double var_amag = 0, var_gmag = 0;
        double m3_gmag = 0, m4_gmag = 0;

        for (int i = 0; i < n; i++) {
            float damag = amag_arr[i] - mean_amag;
            float dgmag = gmag_arr[i] - mean_gmag;
            var_amag += damag * damag;
            var_gmag += dgmag * dgmag;
            m3_gmag += dgmag * dgmag * dgmag;
            m4_gmag += dgmag * dgmag * dgmag * dgmag;
        }

        float std_amag = sqrtf((float)(var_amag / n));
        float std_gmag = sqrtf((float)(var_gmag / n));
        float acc_mag_range = max_acc_mag - min_acc_mag;

        float gyro_mag_skew = (n > 2 && std_gmag > 1e-6f) ? (float)((m3_gmag / n) / (std_gmag * std_gmag * std_gmag)) : 0.0f;
        float gyro_mag_kurt = (n > 3 && std_gmag > 1e-6f) ? (float)((m4_gmag / n) / (std_gmag * std_gmag * std_gmag * std_gmag) - 3.0f) : 0.0f;

        double trap_pitch = 0, trap_roll = 0, trap_yaw = 0;
        double pitch_arc = 0, roll_arc = 0, yaw_arc = 0;
        double gyro_mag_integral = 0;

        for (int i = 0; i < n - 1; i++) {
            float gy_deg0 = samples[i].gy * (180.0f / M_PI);
            float gy_deg1 = samples[i+1].gy * (180.0f / M_PI);
            float gx_deg0 = samples[i].gx * (180.0f / M_PI);
            float gx_deg1 = samples[i+1].gx * (180.0f / M_PI);
            float gz_deg0 = samples[i].gz * (180.0f / M_PI);
            float gz_deg1 = samples[i+1].gz * (180.0f / M_PI);

            trap_pitch += 0.5 * (gy_deg0 + gy_deg1) * dt;
            trap_roll  += 0.5 * (gx_deg0 + gx_deg1) * dt;
            trap_yaw   += 0.5 * (gz_deg0 + gz_deg1) * dt;

            pitch_arc += 0.5 * (fabsf(gy_deg0) + fabsf(gy_deg1)) * dt;
            roll_arc  += 0.5 * (fabsf(gx_deg0) + fabsf(gx_deg1)) * dt;
            yaw_arc   += 0.5 * (fabsf(gz_deg0) + fabsf(gz_deg1)) * dt;

            gyro_mag_integral += 0.5 * (gmag_arr[i] + gmag_arr[i+1]) * dt;
        }

        float signed_pitch_integral = (float)trap_pitch;
        float signed_roll_integral  = (float)trap_roll;
        float signed_yaw_integral   = (float)trap_yaw;

        float pitch_efficiency = fabsf(signed_pitch_integral) / ((float)pitch_arc + 1.0f);
        float roll_efficiency  = fabsf(signed_roll_integral) / ((float)roll_arc + 1.0f);
        float yaw_efficiency   = fabsf(signed_yaw_integral) / ((float)yaw_arc + 1.0f);

        Quat q_start(samples[0].qw, samples[0].qx, samples[0].qy, samples[0].qz);
        Quat q_end(samples[n-1].qw, samples[n-1].qx, samples[n-1].qy, samples[n-1].qz);
        float quat_dot_start_end = fabsf(q_start.normalize().dot(q_end.normalize()));

        float net_rot_deg = 0.0f;
        float rot_axis[3] = {0.0f, 0.0f, 0.0f};
        compute_net_rotation(q_start, q_end, net_rot_deg, rot_axis);

        float delta_pitch = rot_axis[1] * net_rot_deg;
        float delta_yaw   = rot_axis[2] * net_rot_deg;
        float delta_roll  = rot_axis[0] * net_rot_deg;

        float dominant_axis = 0.0f;
        if (pitch_arc > roll_arc && pitch_arc >= yaw_arc) dominant_axis = 1.0f;
        else if (yaw_arc > roll_arc && yaw_arc > pitch_arc) dominant_axis = 2.0f;

        double area_yz = 0.0, area_xy = 0.0;
        if (n > 2) {
            for (int i = 0; i < n - 1; i++) {
                float dgz = samples[i+1].gz - samples[i].gz;
                float dgy = samples[i+1].gy - samples[i].gy;
                float dgx = samples[i+1].gx - samples[i].gx;

                area_yz += (samples[i].gy * dgz - samples[i].gz * dgy);
                area_xy += (samples[i].gx * dgy - samples[i].gy * dgx);
            }
        }

        int peak_gz_idx = 0;
        float max_abs_gz = fabsf(samples[0].gz);
        for (int i = 1; i < n; i++) {
            float agz = fabsf(samples[i].gz);
            if (agz > max_abs_gz) { max_abs_gz = agz; peak_gz_idx = i; }
        }
        float sign_peak = (samples[peak_gz_idx].gz >= 0.0f) ? 1.0f : -1.0f;
        int excursion_end = n;
        for (int i = peak_gz_idx; i < n; i++) {
            float s = (samples[i].gz >= 0.0f) ? 1.0f : -1.0f;
            if (s != sign_peak) { excursion_end = i; break; }
        }
        if (excursion_end < 3) excursion_end = 3;
        double excursion_yaw = 0.0;
        for (int i = 0; i < excursion_end - 1; i++) {
            float gz0 = samples[i].gz * (180.0f / M_PI);
            float gz1 = samples[i+1].gz * (180.0f / M_PI);
            excursion_yaw += 0.5 * (gz0 + gz1) * dt;
        }
        float excursion_yaw_integral = (float)excursion_yaw;

        int num_zero_crossings_gyro_z = 0;
        int num_zero_crossings_gyro_y = 0;
        for (int i = 0; i < n - 1; i++) {
            if ((samples[i].gz >= 0.0f) != (samples[i+1].gz >= 0.0f)) {
                num_zero_crossings_gyro_z++;
            }
            if ((samples[i].gy >= 0.0f) != (samples[i+1].gy >= 0.0f)) {
                num_zero_crossings_gyro_y++;
            }
        }

        double jerk_x_sum = 0, jerk_y_sum = 0, jerk_z_sum = 0;
        static float jx[MAX_GESTURE_SAMPLES], jy[MAX_GESTURE_SAMPLES], jz[MAX_GESTURE_SAMPLES], jmag[MAX_GESTURE_SAMPLES];
        float max_jerk_mag = 0.0f;
        int n_jerk = (n > 1) ? (n - 1) : 0;

        double sum_jmag = 0;
        for (int i = 0; i < n_jerk; i++) {
            jx[i] = (samples[i+1].gx - samples[i].gx) / dt;
            jy[i] = (samples[i+1].gy - samples[i].gy) / dt;
            jz[i] = (samples[i+1].gz - samples[i].gz) / dt;
            jmag[i] = sqrtf(jx[i]*jx[i] + jy[i]*jy[i] + jz[i]*jz[i]);

            jerk_x_sum += jx[i];
            jerk_y_sum += jy[i];
            jerk_z_sum += jz[i];
            sum_jmag += jmag[i];

            if (jmag[i] > max_jerk_mag) max_jerk_mag = jmag[i];
        }

        float jerk_x_mean = (n_jerk > 0) ? (float)(jerk_x_sum / n_jerk) : 0.0f;
        float jerk_y_mean = (n_jerk > 0) ? (float)(jerk_y_sum / n_jerk) : 0.0f;
        float jerk_z_mean = (n_jerk > 0) ? (float)(jerk_z_sum / n_jerk) : 0.0f;

        double var_jx = 0, var_jy = 0, var_jz = 0, var_jmag = 0;
        float mean_jmag = (n_jerk > 0) ? (float)(sum_jmag / n_jerk) : 0.0f;
        for (int i = 0; i < n_jerk; i++) {
            var_jx += (jx[i] - jerk_x_mean) * (jx[i] - jerk_x_mean);
            var_jy += (jy[i] - jerk_y_mean) * (jy[i] - jerk_y_mean);
            var_jz += (jz[i] - jerk_z_mean) * (jz[i] - jerk_z_mean);
            var_jmag += (jmag[i] - mean_jmag) * (jmag[i] - mean_jmag);
        }

        float jerk_x_std = (n_jerk > 0) ? sqrtf((float)(var_jx / n_jerk)) : 0.0f;
        float jerk_y_std = (n_jerk > 0) ? sqrtf((float)(var_jy / n_jerk)) : 0.0f;
        float jerk_z_std = (n_jerk > 0) ? sqrtf((float)(var_jz / n_jerk)) : 0.0f;
        float std_jmag   = (n_jerk > 0) ? sqrtf((float)(var_jmag / n_jerk)) : 0.0f;

        float jerk_spikes = 0.0f;
        for (int i = 0; i < n_jerk; i++) {
            if (jmag[i] > (3.0f * std_jmag)) jerk_spikes += 1.0f;
        }

        float total_dur = (float)n * dt * 1000.0f;
        float peak_time_ratio = (total_dur > 0.0f) ? (meta.onset_duration_ms / total_dur) : 0.4f;
        float onset_return_ratio = meta.onset_duration_ms / (meta.return_duration_ms + 1.0f);
        float direction_lock = meta.direction_lock;

        float rotation_axis_dominant = 0.0f;
        float ax0 = fabsf(rot_axis[0]), ax1 = fabsf(rot_axis[1]), ax2 = fabsf(rot_axis[2]);
        if (ax1 > ax0 && ax1 >= ax2) rotation_axis_dominant = 1.0f;
        else if (ax2 > ax0 && ax2 > ax1) rotation_axis_dominant = 2.0f;

        static PhaseInfo phases[MAX_PHASES];
        int num_phases = igpd.detectPhases(samples, n, phases, MAX_PHASES, dt);

        float has_diagonal_phase = 0.0f;
        for (int i = 0; i < num_phases; i++) {
            if (phases[i].type == PHASE_DIAGONAL) has_diagonal_phase = 1.0f;
        }

        static PhaseType motion_p[MAX_PHASES];
        int n_motion = 0;
        for (int i = 0; i < num_phases; i++) {
            if (phases[i].type != PHASE_INTERNAL_PAUSE) {
                motion_p[n_motion++] = phases[i].type;
            }
        }

        float phase_repetition = 0.0f;
        if (n_motion >= 3 && motion_p[0] == motion_p[2] && motion_p[0] != PHASE_NONE) {
            phase_repetition = 1.0f;
        }

        float phase_alternation = 0.0f;
        if (n_motion >= 2) {
            PhaseType m1 = motion_p[0];
            PhaseType m2 = motion_p[1];
            if ((m1 == PHASE_YAW_POS && m2 == PHASE_YAW_NEG) || (m1 == PHASE_YAW_NEG && m2 == PHASE_YAW_POS)) {
                phase_alternation = 1.0f;
            } else if ((m1 == PHASE_PITCH_POS && m2 == PHASE_PITCH_NEG) || (m1 == PHASE_PITCH_NEG && m2 == PHASE_PITCH_POS)) {
                phase_alternation = 1.0f;
            } else if ((m1 == PHASE_ROLL_POS && m2 == PHASE_ROLL_NEG) || (m1 == PHASE_ROLL_NEG && m2 == PHASE_ROLL_POS)) {
                phase_alternation = 1.0f;
            }
        }

        float is_circular_phase_pattern = 0.0f;
        if (n > 10) {
            float prev_phi = atan2f(samples[0].gz, samples[0].gy);
            float accum_phi = 0.0f;
            for (int i = 1; i < n; i++) {
                float cur_phi = atan2f(samples[i].gz, samples[i].gy);
                float diff = cur_phi - prev_phi;
                while (diff > (float)M_PI) diff -= 2.0f * (float)M_PI;
                while (diff < -(float)M_PI) diff += 2.0f * (float)M_PI;
                accum_phi += diff;
                prev_phi = cur_phi;
            }
            if (fabsf(accum_phi) >= 1.5f * (float)M_PI) {
                is_circular_phase_pattern = 1.0f;
            }
        }

        // =========================================================================
        // FULL 127 FEATURE MAPPING (Exact match with feature_names_127.json)
        // =========================================================================
        // 1. Basic Statistical (12)
        outFeatures[0]  = mean_ax;                                // ax_mean
        outFeatures[1]  = std_ax;                                 // ax_std
        outFeatures[2]  = mean_ay;                                // ay_mean
        outFeatures[3]  = std_ay;                                 // ay_std
        outFeatures[4]  = mean_az;                                // az_mean
        outFeatures[5]  = std_az;                                 // az_std
        outFeatures[6]  = mean_gx;                                // gx_mean
        outFeatures[7]  = std_gx;                                 // gx_std
        outFeatures[8]  = mean_gy;                                // gy_mean
        outFeatures[9]  = std_gy;                                 // gy_std
        outFeatures[10] = mean_gz;                                // gz_mean
        outFeatures[11] = std_gz;                                 // gz_std

        // 2. Energy & Magnitude (8)
        outFeatures[12] = mean_gmag;                              // gyro_mag_mean
        outFeatures[13] = max_gyro_mag;                           // gyro_mag_max
        outFeatures[14] = (float)gyro_mag_integral;               // gyro_mag_integral
        outFeatures[15] = mean_amag;                              // acc_mag_mean
        outFeatures[16] = std_amag;                               // acc_mag_std
        outFeatures[17] = acc_mag_range;                          // acc_mag_range
        outFeatures[18] = gyro_mag_skew;                          // gyro_mag_skew
        outFeatures[19] = gyro_mag_kurt;                          // gyro_mag_kurt

        // 3. Orientation Trajectory (16)
        outFeatures[20] = delta_yaw;                              // delta_yaw
        outFeatures[21] = delta_pitch;                            // delta_pitch
        outFeatures[22] = delta_roll;                             // delta_roll
        outFeatures[23] = (float)yaw_arc;                         // yaw_arc
        outFeatures[24] = (float)pitch_arc;                       // pitch_arc
        outFeatures[25] = (float)roll_arc;                        // roll_arc
        outFeatures[26] = yaw_efficiency;                         // yaw_efficiency
        outFeatures[27] = pitch_efficiency;                       // pitch_efficiency
        outFeatures[28] = roll_efficiency;                        // roll_efficiency
        outFeatures[29] = signed_yaw_integral;                    // signed_yaw_integral
        outFeatures[30] = signed_pitch_integral;                  // signed_pitch_integral
        outFeatures[31] = signed_roll_integral;                   // signed_roll_integral
        outFeatures[32] = max_gz_deg;                             // max_yaw_rate
        outFeatures[33] = max_gy_deg;                             // max_pitch_rate
        outFeatures[34] = max_gx_deg;                             // max_roll_rate
        outFeatures[35] = dominant_axis;                          // dominant_axis

        // 4. Phase Profile & Physical Invariants (12)
        outFeatures[36] = meta.onset_duration_ms;                 // onset_duration_ms
        outFeatures[37] = meta.return_duration_ms;                // return_duration_ms
        outFeatures[38] = total_dur;                              // total_duration_ms
        outFeatures[39] = peak_time_ratio;                        // peak_time_ratio
        outFeatures[40] = onset_return_ratio;                     // onset_return_ratio
        outFeatures[41] = direction_lock;                         // direction_lock
        outFeatures[42] = (float)area_yz;                         // area_yz
        outFeatures[43] = (float)area_xy;                         // area_xy
        outFeatures[44] = excursion_yaw_integral;                 // excursion_yaw_integral
        outFeatures[45] = mean_ax;                                // gravity_pitch_tilt
        outFeatures[46] = (float)num_zero_crossings_gyro_z;       // num_zero_crossings_gyro_z
        outFeatures[47] = (float)num_zero_crossings_gyro_y;       // num_zero_crossings_gyro_y

        // 5. Jerk & Dynamics (8)
        outFeatures[48] = jerk_x_mean;                            // jerk_x_mean
        outFeatures[49] = jerk_y_mean;                            // jerk_y_mean
        outFeatures[50] = jerk_z_mean;                            // jerk_z_mean
        outFeatures[51] = jerk_x_std;                             // jerk_x_std
        outFeatures[52] = jerk_y_std;                             // jerk_y_std
        outFeatures[53] = jerk_z_std;                             // jerk_z_std
        outFeatures[54] = max_jerk_mag;                           // jerk_mag_max
        outFeatures[55] = jerk_spikes;                            // jerk_spikes

        // 6. Quaternion-Based Rotation (6)
        outFeatures[56] = quat_dot_start_end;                     // quat_dot_start_end
        outFeatures[57] = net_rot_deg;                            // quat_angle_diff
        outFeatures[58] = rot_axis[0];                            // rotation_axis_x
        outFeatures[59] = rot_axis[1];                            // rotation_axis_y
        outFeatures[60] = rot_axis[2];                            // rotation_axis_z
        outFeatures[61] = rotation_axis_dominant;                 // rotation_axis_dominant

        // 7. Intra-Gesture Temporal Context (65)
        outFeatures[62] = (float)num_phases;                      // phase_count

        // Phases 1 to 6 (60 features)
        int feat_idx = 63;
        for (int p = 0; p < 6; p++) {
            if (p < num_phases) {
                outFeatures[feat_idx++] = (phases[p].type == PHASE_YAW_POS) ? 1.0f : 0.0f;
                outFeatures[feat_idx++] = (phases[p].type == PHASE_YAW_NEG) ? 1.0f : 0.0f;
                outFeatures[feat_idx++] = (phases[p].type == PHASE_PITCH_POS) ? 1.0f : 0.0f;
                outFeatures[feat_idx++] = (phases[p].type == PHASE_PITCH_NEG) ? 1.0f : 0.0f;
                outFeatures[feat_idx++] = (phases[p].type == PHASE_ROLL_POS) ? 1.0f : 0.0f;
                outFeatures[feat_idx++] = (phases[p].type == PHASE_ROLL_NEG) ? 1.0f : 0.0f;
                outFeatures[feat_idx++] = (phases[p].type == PHASE_DIAGONAL) ? 1.0f : 0.0f;
                outFeatures[feat_idx++] = (phases[p].type == PHASE_INTERNAL_PAUSE) ? 1.0f : 0.0f;
                outFeatures[feat_idx++] = phases[p].duration_ms;
                outFeatures[feat_idx++] = phases[p].peak_gmag;
            } else {
                for (int k = 0; k < 10; k++) {
                    outFeatures[feat_idx++] = 0.0f;
                }
            }
        }

        // Sequences & Patterns (4)
        outFeatures[123] = has_diagonal_phase;                    // has_diagonal_phase
        outFeatures[124] = phase_repetition;                      // phase_repetition
        outFeatures[125] = phase_alternation;                     // phase_alternation
        outFeatures[126] = is_circular_phase_pattern;             // is_circular_phase_pattern
    }

    // Backward compatibility wrapper
    void extractFeaturesK59(const SensorSample* samples, int n, const GestureMetadata& meta, float outFeatures[127], float dt = 0.01f) {
        extractFeatures127(samples, n, meta, outFeatures, dt);
    }

    // Ablation Helper: Extract only 62 Physical Descriptors (M0, M1, M2)
    void extractPhysicalFeatures62(const SensorSample* samples, int n, const GestureMetadata& meta, float outFeatures[62], float dt = 0.01f) {
        float full127[127];
        extractFeatures127(samples, n, meta, full127, dt);
        memcpy(outFeatures, full127, 62 * sizeof(float));
    }

    // Ablation Helper: Extract only 65 Intra-Gesture Phase Tokens (M3 Sequence-Only)
    void extractIGTCFeatures65(const SensorSample* samples, int n, const GestureMetadata& meta, float outFeatures[65], float dt = 0.01f) {
        float full127[127];
        extractFeatures127(samples, n, meta, full127, dt);
        memcpy(outFeatures, &full127[62], 65 * sizeof(float));
    }
};

#endif // FEATURE_EXTRACTION_TCA_H
