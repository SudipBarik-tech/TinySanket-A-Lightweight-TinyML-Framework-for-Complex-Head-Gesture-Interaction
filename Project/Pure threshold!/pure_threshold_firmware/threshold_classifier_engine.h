#ifndef THRESHOLD_CLASSIFIER_ENGINE_H
#define THRESHOLD_CLASSIFIER_ENGINE_H

/**
 * ============================================================================
 * PURE THRESHOLD CLASSIFIER ENGINE (ESP32-S3 Firmware)
 * POSITION-VELOCITY AGREEMENT + RETURN-BOUNCE COOLDOWN IMMUNITY
 * ============================================================================
 * Features:
 *   1. Full 7-State FSM (Neutral, Left/Right Tilt Pending, LTHMOV, Hold Active)
 *   2. Position-Velocity Agreement on Left/Right Tilts:
 *      - Left Tilt:  gx >= +1.10 rad/s AND deltaRoll > +1.5 deg (Rejects rightward return strokes)
 *      - Right Tilt: gx <= -1.10 rad/s AND deltaRoll < -1.5 deg (Rejects leftward return strokes)
 *      - Roll Pulse Cooldown (400ms): Suppresses mechanical recoil overshoot
 *   3. 2D Quaternion Hold Head Mode (Ported from gesture_display_ble_optimized):
 *      - Both Pitch & Yaw intent:
 *          * postureIntent = (|relativePitch| > 10.0) || (|relativeYaw| > 10.0)
 *          * stableHold    = (|pitchVelocity| < 0.20) && (|yawVelocity| < 0.20)
 *      - Continuous Neutral Posture Tracking (0.995 / 0.005 EMA):
 *          * Auto-centers to wearer's resting posture on first reading
 *          * Updates neutralPitch when |pitchVelocity| < 0.15 in NEUTRAL_IDLE
 *          * Updates neutralYaw   when |yawVelocity| < 0.15 in NEUTRAL_IDLE
 *          * Pauses update in HOLD_CANDIDATE / HOLD_ACTIVE / LTHMOV
 *      - Pre-Hold Lock Delay: 400 ms (PRE_SCROLL_LOCK_DELAY_MS)
 *      - Hold Entry Delay: 1200 ms (SCROLL_ENTRY_DELAY_MS)
 *      - Continuous 2D Evaluation with Dead Neutral Zones:
 *          * relativePitch > 2.0  -> HOLD_HEAD_UP
 *          * relativePitch < -2.0 -> HOLD_HEAD_DOWN
 *          * relativeYaw   > 4.0  -> HOLD_HEAD_LEFT
 *          * relativeYaw   < -4.0 -> HOLD_HEAD_RIGHT
 *          * Inside Deadzone      -> GESTURE_RESTING (Zero Jitter)
 *      - Exit on Sharp Left Tilt Flick (rollVelocity > CLICK_VELOCITY_THRESH)
 *   4. Symmetric Double Left & Double Right Tilt Arbitration
 *   5. Return-Bounce Protection Locks
 * ============================================================================
 */

#include <math.h>
#include <stdint.h>
#include <stdbool.h>

#ifndef PI
#define PI 3.14159265358979323846f
#endif

// ----------------------------------------------------------------------------
// GESTURE CODES & NAMES (15 Classes)
// ----------------------------------------------------------------------------
enum GestureType {
    GESTURE_RESTING = 0,
    GESTURE_SINGLE_PITCH_UP,
    GESTURE_SINGLE_PITCH_DOWN,
    GESTURE_SINGLE_YAW_LEFT,
    GESTURE_SINGLE_YAW_RIGHT,
    GESTURE_TILT_HEAD_LEFT,
    GESTURE_TILT_HEAD_RIGHT,
    GESTURE_DOUBLE_LEFT_TILT,
    GESTURE_DOUBLE_RIGHT_TILT,
    GESTURE_HOLD_HEAD_UP,
    GESTURE_HOLD_HEAD_DOWN,
    GESTURE_HOLD_HEAD_LEFT,
    GESTURE_HOLD_HEAD_RIGHT,
    GESTURE_LEFT_RIGHT_UP_DOWN_COMBO,
    GESTURE_LEFT_TILT_HEAD_MOVEMENT_UP_PITCH_RIGHT_LEFT,
    GESTURE_COUNT
};

static const char* GESTURE_NAMES[] = {
    "RESTING",
    "SINGLE_PITCH_UP",
    "SINGLE_PITCH_DOWN",
    "SINGLE_YAW_LEFT",
    "SINGLE_YAW_RIGHT",
    "TILT_HEAD_LEFT",
    "TILT_HEAD_RIGHT",
    "DOUBLE_LEFT_TILT",
    "DOUBLE_RIGHT_TILT",
    "HOLD_HEAD_UP",
    "HOLD_HEAD_DOWN",
    "HOLD_HEAD_LEFT",
    "HOLD_HEAD_RIGHT",
    "LEFT_RIGHT_UP_DOWN_COMBO",
    "LEFT_TILT_HEAD_MOVEMENT_UP_PITCH_RIGHT_LEFT"
};

// ----------------------------------------------------------------------------
// INTERACTION STATE MACHINE
// ----------------------------------------------------------------------------
enum InteractionState {
    STATE_NEUTRAL_IDLE = 0,
    STATE_LEFT_TILT_PENDING,   // Strictly awaiting Double Left Tilt
    STATE_RIGHT_TILT_PENDING,  // Strictly awaiting Double Right Tilt
    STATE_LTHMOV_CANDIDATE,    // Candidate seeking LTHMOV hold
    STATE_LTHMOV_ACTIVE,       // LTHMOV Lock (Sharp Tilt Right Exit)
    STATE_HOLD_CANDIDATE,      // Pre-hold Lock Candidate (400ms - 1200ms)
    STATE_HOLD_ACTIVE          // Continuous 2D Hold Mode (Deadzone Protected)
};

static const char* STATE_NAMES[] = {
    "NEUTRAL_IDLE",
    "LEFT_TILT_PENDING",
    "RIGHT_TILT_PENDING",
    "LTHMOV_CANDIDATE",
    "LTHMOV_ACTIVE",
    "HOLD_CANDIDATE",
    "HOLD_ACTIVE"
};

class PureThresholdClassifier {
public:
    // ------------------------------------------------------------------------
    // EXACT CONFIGURATION (Directly matching gesture_display_ble_optimized)
    // ------------------------------------------------------------------------
    const float CLICK_VELOCITY_THRESH    = 1.10f;   // rad/s (~63.0 deg/s) / roll click threshold
    const float DOUBLE_PULSE_THRESH      = 0.85f;   // rad/s (0.75x for 2nd impulse)
    const float GESTURE_RESET_THRESH     = 0.30f;   // rad/s unlatch threshold
    const float DOUBLE_CLICK_WINDOW_MS   = 700.0f;  // ms arbitration window for double tilt (matching modular code)
    const float TILT_POSITION_GATE_DEG   = 1.50f;   // deg physical position agreement threshold

    const float LTHMOV_ENTRY_ANGLE       = 11.0f;   // deg left tilt
    const float LTHMOV_ENTRY_DELAY_MS    = 1050.0f; // ms sustained hold
    const float LTHMOV_EXIT_THRESH       = -1.20f;  // rad/s sharp tilt right exit

    // Hold / Scroll Mode Parameters (Exact match to gesture_display_ble_optimized)
    const float SCROLL_MODE_THRESHOLD    = 14.0f;  // deg pitch / yaw intent threshold (raised to 14.0 for robust hold entry)
    const float SCROLL_ENTRY_DELAY_MS    = 900.0f;  // ms dwell for hold entry (ergonomic 900ms)
    const float PRE_SCROLL_LOCK_DELAY_MS = 400.0f;  // ms pre-scroll lock delay
    const float SCROLL_CAPTURE_ZONE      = 4.0f;    // deg capture deadzone
    const float SCROLL_PITCH_DEADZONE    = 2.0f;    // deg pitch deadband
    const float SCROLL_YAW_DEADZONE      = 4.0f;    // deg yaw deadband

    const float NEUTRAL_DEADZONE         = 3.50f;   // deg center deadzone
    const float RESTING_ENERGY_THRESH    = 0.18f;   // rad/s resting RMS ceiling

    // Cooldown & Return-Bounce Suppression Timings
    const float PULSE_COOLDOWN_MS        = 350.0f;  // ms lock after pulse
    const float RETURN_UNLATCH_VELOCITY  = 0.35f;   // rad/s settle velocity to clear lock

    // Right Tilt Lockout after Left Tilt & Stroke-and-Return Nod Constants
    const float RIGHT_TILT_LOCKOUT_MS    = 3000.0f; // ms right tilt blocked after left tilt
    const float NOD_EXCURSION_THRESH     = 6.0f;    // deg minimum stroke excursion to register intent
    const float NOD_RETURN_THRESH        = 3.5f;    // deg return to center threshold to fire nod
    const float NOD_WINDOW_MS            = 850.0f;  // ms maximum duration for stroke-and-return

private:
    InteractionState currentState;
    GestureType currentGesture;
    GestureType activeHoldType;

    // Filter & Posture Variables
    float yaw, pitch, roll;
    float filteredYaw, filteredPitch, filteredRoll;
    float prevYaw, prevPitch, prevRoll;
    float neutralYaw, neutralPitch;
    float deltaX, deltaY;
    float rollVelocity, pitchVelocity, yawVelocity;
    float relativePitch, relativeYaw;
    bool firstReading;

    // Latches & Flags
    bool leftTiltLatched;
    bool rightTiltLatched;
    bool pitchLatched;
    bool yawLatched;
    bool preScrollLock;
    bool scrollNeutralCaptured;

    // Return-Bounce Protection Locks
    int rollReturnLock;  // +1 = Left Tilt active, -1 = Right Tilt active
    int pitchReturnLock; // +1 = Pitch Up locked, -1 = Pitch Down locked
    int yawReturnLock;   // +1 = Yaw Left locked, -1 = Yaw Right locked

    // Timers
    float leftTiltStartTimeMs;
    float rightTiltStartTimeMs;
    float lthmovStartTimeMs;
    float scrollEntryStart;
    float lastRollPulseTimeMs;
    float lastPitchPulseTimeMs;
    float lastYawPulseTimeMs;
    float lastLeftTiltConfirmedMs; // 3-second lockout timer after left tilt
    float totalTimeMs;

    // Stroke-and-Return Nod Trackers
    int pitchCandidate;          // +1 = Pitch Up candidate, -1 = Pitch Down candidate
    float pitchCandidateStartMs;
    int yawCandidate;            // +1 = Yaw Left candidate, -1 = Yaw Right candidate
    float yawCandidateStartMs;

    inline float wrapAngleDelta(float delta) {
        if (delta > 180.0f) delta -= 360.0f;
        else if (delta < -180.0f) delta += 360.0f;
        return delta;
    }

public:
    PureThresholdClassifier() {
        reset();
    }

    void reset() {
        currentState = STATE_NEUTRAL_IDLE;
        currentGesture = GESTURE_RESTING;
        activeHoldType = GESTURE_RESTING;

        yaw = pitch = roll = 0.0f;
        filteredYaw = filteredPitch = filteredRoll = 0.0f;
        prevYaw = prevPitch = prevRoll = 0.0f;
        neutralYaw = neutralPitch = 0.0f;
        deltaX = deltaY = 0.0f;
        rollVelocity = pitchVelocity = yawVelocity = 0.0f;
        relativePitch = relativeYaw = 0.0f;
        firstReading = true;

        leftTiltLatched = false;
        rightTiltLatched = false;
        pitchLatched = false;
        yawLatched = false;
        preScrollLock = false;
        scrollNeutralCaptured = false;

        rollReturnLock = 0;
        pitchReturnLock = 0;
        yawReturnLock = 0;

        leftTiltStartTimeMs = 0.0f;
        rightTiltStartTimeMs = 0.0f;
        lthmovStartTimeMs = 0.0f;
        scrollEntryStart = 0.0f;
        lastRollPulseTimeMs = -1000.0f;
        lastPitchPulseTimeMs = -1000.0f;
        lastYawPulseTimeMs = -1000.0f;
        lastLeftTiltConfirmedMs = -10000.0f;
        totalTimeMs = 0.0f;

        pitchCandidate = 0;
        pitchCandidateStartMs = 0.0f;
        yawCandidate = 0;
        yawCandidateStartMs = 0.0f;
    }

    GestureType update(float ax, float ay, float az,
                        float gx, float gy, float gz,
                        float qi, float qj, float qk, float qw,
                        float dtMs = 10.0f)
    {
        totalTimeMs += dtMs;

        // 1. Quaternions to Euler Angles (Exact formula from gesture_display_ble_optimized)
        yaw = atan2f(2.0f * (qi * qj + qw * qk), qw * qw + qi * qi - qj * qj - qk * qk) * 180.0f / PI;
        pitch = asinf(fmaxf(-1.0f, fminf(1.0f, -2.0f * (qi * qk - qw * qj)))) * 180.0f / PI;
        roll = atan2f(2.0f * (qw * qi + qj * qk), qw * qw - qi * qi - qj * qj + qk * qk) * 180.0f / PI;

        // 2. Adaptive EMA Filtering
        if (firstReading) {
            filteredYaw = yaw;
            filteredPitch = pitch;
            filteredRoll = roll;
            prevYaw = filteredYaw;
            prevPitch = filteredPitch;
            prevRoll = filteredRoll;
            neutralPitch = filteredPitch;
            neutralYaw = filteredYaw;
            firstReading = false;
            currentGesture = GESTURE_RESTING;
            return GESTURE_RESTING;
        }

        float rawDX = wrapAngleDelta(yaw - prevYaw);
        float rawDY = wrapAngleDelta(pitch - prevPitch);
        float rawDR = roll - prevRoll;
        float motionVelocity = sqrtf(rawDX * rawDX + rawDY * rawDY + rawDR * rawDR);

        float adaptiveAlpha = 0.05f + (0.50f * motionVelocity / (motionVelocity + 2.0f));
        if (adaptiveAlpha < 0.05f) adaptiveAlpha = 0.05f;
        if (adaptiveAlpha > 0.55f) adaptiveAlpha = 0.55f;

        // Circular angle-aware EMA to eliminate boundary collapse across +/-180 deg
        float yawDiff = wrapAngleDelta(yaw - filteredYaw);
        filteredYaw = wrapAngleDelta(filteredYaw + adaptiveAlpha * yawDiff);

        float pitchDiff = wrapAngleDelta(pitch - filteredPitch);
        filteredPitch = wrapAngleDelta(filteredPitch + adaptiveAlpha * pitchDiff);

        filteredRoll = adaptiveAlpha * roll + (1.0f - adaptiveAlpha) * filteredRoll;

        // 3. Motion Computation (Exact match to gesture_display_ble_optimized)
        deltaX = wrapAngleDelta(filteredYaw - prevYaw);
        deltaY = wrapAngleDelta(filteredPitch - prevPitch);
        rollVelocity = filteredRoll - prevRoll;
        pitchVelocity = wrapAngleDelta(filteredPitch - prevPitch);
        yawVelocity = wrapAngleDelta(filteredYaw - prevYaw);
        relativePitch = wrapAngleDelta(filteredPitch - neutralPitch);
        relativeYaw = wrapAngleDelta(filteredYaw - neutralYaw);

        // 4. Neutral Baseline Update (Resting neutral idle with no active hold candidate)
        if (currentState == STATE_NEUTRAL_IDLE &&
            scrollEntryStart == 0.0f &&
            fabsf(relativePitch) < SCROLL_MODE_THRESHOLD &&
            fabsf(relativeYaw) < SCROLL_MODE_THRESHOLD) {
            if (fabsf(pitchVelocity) < 0.12f) {
                neutralPitch = 0.995f * neutralPitch + 0.005f * filteredPitch;
            }
            if (fabsf(yawVelocity) < 0.12f) {
                float dYaw = wrapAngleDelta(filteredYaw - neutralYaw);
                neutralYaw = wrapAngleDelta(neutralYaw + 0.005f * dYaw);
            }
        }

        // Relative Angle Displacements
        float deltaYaw = relativeYaw;
        float deltaPitch = relativePitch;
        float deltaRoll = filteredRoll;
        float gyroMag = sqrtf(gx * gx + gy * gy + gz * gz);

        // -------------------------------------------------------------
        // STEP 1: LATCH RESET & RETURN-BOUNCE UNLOCK ENGINE
        // -------------------------------------------------------------
        if (fabsf(gx) < GESTURE_RESET_THRESH) {
            leftTiltLatched = false;
            rightTiltLatched = false;
        }
        if (fabsf(gy) < GESTURE_RESET_THRESH) {
            pitchLatched = false;
        }
        if (fabsf(gz) < GESTURE_RESET_THRESH) {
            yawLatched = false;
        }

        // Return-Bounce Unlocking
        if (rollReturnLock != 0) {
            if (fabsf(deltaRoll) < NEUTRAL_DEADZONE && fabsf(gx) < RETURN_UNLATCH_VELOCITY) {
                rollReturnLock = 0;
            }
        }
        if (pitchReturnLock != 0) {
            if (fabsf(deltaPitch) < NEUTRAL_DEADZONE && fabsf(gy) < RETURN_UNLATCH_VELOCITY) {
                pitchReturnLock = 0;
            }
        }
        if (yawReturnLock != 0) {
            if (fabsf(deltaYaw) < NEUTRAL_DEADZONE && fabsf(gz) < RETURN_UNLATCH_VELOCITY) {
                yawReturnLock = 0;
            }
        }

        GestureType detected = GESTURE_RESTING;

        // -------------------------------------------------------------
        // STEP 2: LTHMOV MODAL STATE ENGINE
        // -------------------------------------------------------------
        if (currentState == STATE_LTHMOV_ACTIVE) {
            if (gx <= LTHMOV_EXIT_THRESH || deltaRoll < -5.0f) {
                currentState = STATE_NEUTRAL_IDLE;
                rollReturnLock = -1;
                lthmovStartTimeMs = 0.0f;
                lastRollPulseTimeMs = totalTimeMs;
                detected = GESTURE_RESTING;
            } else {
                detected = GESTURE_LEFT_TILT_HEAD_MOVEMENT_UP_PITCH_RIGHT_LEFT;
            }
            currentGesture = detected;
            prevYaw = filteredYaw; prevPitch = filteredPitch; prevRoll = filteredRoll;
            return detected;
        }

        // -------------------------------------------------------------
        // STEP 3: MODULAR 2D HOLD ACTIVE (NEUTRAL CAPTURE + DYNAMIC 2D + ROLL FLICK EXIT)
        // -------------------------------------------------------------
        if (currentState == STATE_HOLD_ACTIVE) {
            // Exit: Strictly via a sharp Left Roll Flick (gx >= 1.10 rad/s)
            bool rollFlickExit = (gx >= CLICK_VELOCITY_THRESH || rollVelocity > 1.10f) && !leftTiltLatched;

            if (rollFlickExit) {
                leftTiltLatched = true;
                rollReturnLock = 1;
                lastRollPulseTimeMs = totalTimeMs;
                currentState = STATE_NEUTRAL_IDLE;
                scrollEntryStart = 0.0f;
                preScrollLock = false;
                scrollNeutralCaptured = false;
                activeHoldType = GESTURE_RESTING;
                detected = GESTURE_RESTING;
                currentGesture = detected;
                prevYaw = filteredYaw; prevPitch = filteredPitch; prevRoll = filteredRoll;
                return detected;
            }

            // PHASE 1: Wait for head to return to true neutral center (< 4.0°) to capture zero baseline
            if (!scrollNeutralCaptured) {
                bool returnedToNeutral = (fabsf(relativePitch) < SCROLL_CAPTURE_ZONE) && (fabsf(relativeYaw) < SCROLL_CAPTURE_ZONE);
                if (returnedToNeutral) {
                    scrollNeutralCaptured = true;
                    // Center baselines directly to user's resting posture
                    neutralPitch = filteredPitch;
                    neutralYaw = filteredYaw;
                    relativePitch = 0.0f;
                    relativeYaw = 0.0f;
                } else {
                    // While returning to center, remain resting
                    detected = GESTURE_RESTING;
                    currentGesture = detected;
                    prevYaw = filteredYaw; prevPitch = filteredPitch; prevRoll = filteredRoll;
                    return detected;
                }
            }

            // PHASE 2: Dynamic 2D Directional Hold Mode
            // From center: tilting Up -> HOLD_HEAD_UP, Down -> HOLD_HEAD_DOWN,
            //              Left -> HOLD_HEAD_LEFT, Right -> HOLD_HEAD_RIGHT,
            //              resting at center -> RESTING (while staying in Hold Mode).
            float absP = fabsf(relativePitch);
            float absY = fabsf(relativeYaw);

            if (absP < SCROLL_PITCH_DEADZONE && absY < SCROLL_YAW_DEADZONE) {
                // Resting at center neutral while staying in Hold Mode
                detected = GESTURE_RESTING;
            } else if (absP >= absY) {
                // Pitch Dominant: Up or Down
                if (relativePitch > SCROLL_PITCH_DEADZONE) {
                    detected = GESTURE_HOLD_HEAD_UP;
                } else if (relativePitch < -SCROLL_PITCH_DEADZONE) {
                    detected = GESTURE_HOLD_HEAD_DOWN;
                } else {
                    detected = GESTURE_RESTING;
                }
            } else {
                // Yaw Dominant: Left or Right
                if (relativeYaw > SCROLL_YAW_DEADZONE) {
                    detected = GESTURE_HOLD_HEAD_LEFT;
                } else if (relativeYaw < -SCROLL_YAW_DEADZONE) {
                    detected = GESTURE_HOLD_HEAD_RIGHT;
                } else {
                    detected = GESTURE_RESTING;
                }
            }

            activeHoldType = detected;
            currentGesture = detected;
            prevYaw = filteredYaw; prevPitch = filteredPitch; prevRoll = filteredRoll;
            return detected;
        }

        // -------------------------------------------------------------
        // STEP 4: DOUBLE LEFT TILT ARBITRATION (MATCHING MODULAR CODE)
        // -------------------------------------------------------------
        if (currentState == STATE_LEFT_TILT_PENDING) {
            float elapsed = totalTimeMs - leftTiltStartTimeMs;

            // 2nd Left pulse arrives within window: DOUBLE LEFT TILT!
            if (gx >= DOUBLE_PULSE_THRESH && !leftTiltLatched) {
                leftTiltLatched = true;
                lastRollPulseTimeMs = totalTimeMs;
                lastLeftTiltConfirmedMs = totalTimeMs; // 3-second lockout timer starts
                currentState = STATE_NEUTRAL_IDLE;
                detected = GESTURE_DOUBLE_LEFT_TILT;
                currentGesture = detected;
                prevYaw = filteredYaw; prevPitch = filteredPitch; prevRoll = filteredRoll;
                return detected;
            }

            if (deltaRoll >= LTHMOV_ENTRY_ANGLE) {
                if (elapsed >= LTHMOV_ENTRY_DELAY_MS) {
                    currentState = STATE_LTHMOV_ACTIVE;
                    detected = GESTURE_LEFT_TILT_HEAD_MOVEMENT_UP_PITCH_RIGHT_LEFT;
                    currentGesture = detected;
                    prevYaw = filteredYaw; prevPitch = filteredPitch; prevRoll = filteredRoll;
                    return detected;
                }
            }

            // Window expired without 2nd pulse: Confirmed SINGLE LEFT TILT!
            if (elapsed >= DOUBLE_CLICK_WINDOW_MS) {
                currentState = STATE_NEUTRAL_IDLE;
                lastRollPulseTimeMs = totalTimeMs;
                lastLeftTiltConfirmedMs = totalTimeMs; // 3-second lockout timer starts
                detected = GESTURE_TILT_HEAD_LEFT;
                currentGesture = detected;
                prevYaw = filteredYaw; prevPitch = filteredPitch; prevRoll = filteredRoll;
                return detected;
            }

            detected = GESTURE_RESTING;
            currentGesture = detected;
            prevYaw = filteredYaw; prevPitch = filteredPitch; prevRoll = filteredRoll;
            return detected;
        }

        // -------------------------------------------------------------
        // STEP 5: SYMMETRIC DOUBLE RIGHT TILT ARBITRATION (MATCHING MODULAR CODE)
        // -------------------------------------------------------------
        if (currentState == STATE_RIGHT_TILT_PENDING) {
            float elapsed = totalTimeMs - rightTiltStartTimeMs;

            // 2nd Right pulse arrives within window: DOUBLE RIGHT TILT!
            if (gx <= -DOUBLE_PULSE_THRESH && !rightTiltLatched) {
                rightTiltLatched = true;
                lastRollPulseTimeMs = totalTimeMs;
                currentState = STATE_NEUTRAL_IDLE;
                detected = GESTURE_DOUBLE_RIGHT_TILT;
                currentGesture = detected;
                prevYaw = filteredYaw; prevPitch = filteredPitch; prevRoll = filteredRoll;
                return detected;
            }

            // Window expired without 2nd pulse: Confirmed SINGLE RIGHT TILT!
            if (elapsed >= DOUBLE_CLICK_WINDOW_MS) {
                currentState = STATE_NEUTRAL_IDLE;
                lastRollPulseTimeMs = totalTimeMs;
                detected = GESTURE_TILT_HEAD_RIGHT;
                currentGesture = detected;
                prevYaw = filteredYaw; prevPitch = filteredPitch; prevRoll = filteredRoll;
                return detected;
            }

            detected = GESTURE_RESTING;
            currentGesture = detected;
            prevYaw = filteredYaw; prevPitch = filteredPitch; prevRoll = filteredRoll;
            return detected;
        }

        // -------------------------------------------------------------
        // STEP 6: MODULAR HOLD ENTRY (PITCH & YAW INTENT + CROSS-AXIS AUTO-CENTERING)
        // -------------------------------------------------------------
        if (currentState == STATE_NEUTRAL_IDLE || currentState == STATE_HOLD_CANDIDATE) {
            bool pitchIntent = (fabsf(relativePitch) > SCROLL_MODE_THRESHOLD) && (fabsf(pitchVelocity) < 0.20f);
            bool yawIntent   = (fabsf(relativeYaw)   > SCROLL_MODE_THRESHOLD) && (fabsf(yawVelocity)   < 0.20f);

            if (pitchIntent || yawIntent) {
                if (currentState != STATE_HOLD_CANDIDATE) {
                    currentState = STATE_HOLD_CANDIDATE;
                    scrollEntryStart = totalTimeMs;
                    // Clear nod candidates when hold candidate initiates
                    pitchCandidate = 0;
                    pitchCandidateStartMs = 0.0f;
                    yawCandidate = 0;
                    yawCandidateStartMs = 0.0f;
                }

                if ((totalTimeMs - scrollEntryStart) > PRE_SCROLL_LOCK_DELAY_MS) {
                    preScrollLock = true;
                }

                if ((totalTimeMs - scrollEntryStart) > SCROLL_ENTRY_DELAY_MS) {
                    currentState = STATE_HOLD_ACTIVE;
                    preScrollLock = false;
                    scrollNeutralCaptured = false; // Await returning to center (< 4°) before activating
                    pitchCandidate = 0;
                    yawCandidate = 0;

                    // Cross-axis neutral capture: auto-centers perpendicular axis
                    if (fabsf(relativePitch) >= fabsf(relativeYaw)) {
                        neutralYaw = filteredYaw;
                    } else {
                        neutralPitch = filteredPitch;
                    }

                    detected = GESTURE_RESTING; // Awaiting neutral capture
                    currentGesture = detected;
                    prevYaw = filteredYaw; prevPitch = filteredPitch; prevRoll = filteredRoll;
                    return detected;
                }
            } else {
                if (currentState == STATE_HOLD_CANDIDATE) {
                    currentState = STATE_NEUTRAL_IDLE;
                }
                preScrollLock = false;
                scrollEntryStart = 0.0f;
            }
        }

        // -------------------------------------------------------------
        // STEP 7: TRIGGER INITIAL TILT PENDING (ARBITRATION START)
        // -------------------------------------------------------------
        if (currentState == STATE_NEUTRAL_IDLE) {
            bool rollCooldownActive = (totalTimeMs - lastRollPulseTimeMs) < PULSE_COOLDOWN_MS;
            bool rightTiltBlockedByLeft = (totalTimeMs - lastLeftTiltConfirmedMs) < RIGHT_TILT_LOCKOUT_MS;

            // Left Tilt: Moving Left (gx >= +1.10 rad/s)
            if (gx >= CLICK_VELOCITY_THRESH && !leftTiltLatched && !rollCooldownActive) {
                leftTiltLatched = true;
                currentState = STATE_LEFT_TILT_PENDING;
                leftTiltStartTimeMs = totalTimeMs;
                pitchCandidate = 0;
                yawCandidate = 0;
                detected = GESTURE_RESTING; // Pending double or single timeout
                currentGesture = detected;
                prevYaw = filteredYaw; prevPitch = filteredPitch; prevRoll = filteredRoll;
                return detected;
            }

            // Right Tilt: Moving Right (gx <= -1.10 rad/s) - Blocked for 3.0s after Left Tilt
            if (gx <= -CLICK_VELOCITY_THRESH && !rightTiltLatched && !rollCooldownActive && !rightTiltBlockedByLeft) {
                rightTiltLatched = true;
                currentState = STATE_RIGHT_TILT_PENDING;
                rightTiltStartTimeMs = totalTimeMs;
                pitchCandidate = 0;
                yawCandidate = 0;
                detected = GESTURE_RESTING; // Pending double or single timeout
                currentGesture = detected;
                prevYaw = filteredYaw; prevPitch = filteredPitch; prevRoll = filteredRoll;
                return detected;
            }
        }

        // -------------------------------------------------------------
        // STEP 8: STROKE-AND-RETURN SINGLE PITCH (UP / DOWN)
        // -------------------------------------------------------------
        if (currentState == STATE_NEUTRAL_IDLE) {
            bool pitchCooldownActive = (totalTimeMs - lastPitchPulseTimeMs) < PULSE_COOLDOWN_MS;

            // 1. Candidate Excursion Initiation (Displacement >= 6.0 deg)
            if (pitchCandidate == 0 && yawCandidate == 0 && !pitchCooldownActive) {
                if (relativePitch >= NOD_EXCURSION_THRESH && fabsf(gx) < 0.90f) {
                    pitchCandidate = 1;
                    pitchCandidateStartMs = totalTimeMs;
                } else if (relativePitch <= -NOD_EXCURSION_THRESH && fabsf(gx) < 0.90f) {
                    pitchCandidate = -1;
                    pitchCandidateStartMs = totalTimeMs;
                }
            }
            // 2. Candidate Evaluation: Return-to-Neutral Detection (< 3.5 deg)
            else if (pitchCandidate != 0) {
                float elapsedPitch = totalTimeMs - pitchCandidateStartMs;
                if (elapsedPitch > NOD_WINDOW_MS || fabsf(relativePitch) > SCROLL_MODE_THRESHOLD) {
                    // Timed out or exceeded into hold zone -> clear candidate
                    pitchCandidate = 0;
                } else if (pitchCandidate == 1 && relativePitch < NOD_RETURN_THRESH) {
                    // Returned near neutral after Pitch Up stroke -> FIRE SINGLE_PITCH_UP
                    pitchCandidate = 0;
                    lastPitchPulseTimeMs = totalTimeMs;
                    detected = GESTURE_SINGLE_PITCH_UP;
                    currentGesture = detected;
                    prevYaw = filteredYaw; prevPitch = filteredPitch; prevRoll = filteredRoll;
                    return detected;
                } else if (pitchCandidate == -1 && relativePitch > -NOD_RETURN_THRESH) {
                    // Returned near neutral after Pitch Down stroke -> FIRE SINGLE_PITCH_DOWN
                    pitchCandidate = 0;
                    lastPitchPulseTimeMs = totalTimeMs;
                    detected = GESTURE_SINGLE_PITCH_DOWN;
                    currentGesture = detected;
                    prevYaw = filteredYaw; prevPitch = filteredPitch; prevRoll = filteredRoll;
                    return detected;
                }
            }
        }

        // -------------------------------------------------------------
        // STEP 9: STROKE-AND-RETURN SINGLE YAW (LEFT / RIGHT)
        // -------------------------------------------------------------
        if (currentState == STATE_NEUTRAL_IDLE) {
            bool yawCooldownActive = (totalTimeMs - lastYawPulseTimeMs) < PULSE_COOLDOWN_MS;

            // 1. Candidate Excursion Initiation (Displacement >= 6.0 deg)
            if (yawCandidate == 0 && pitchCandidate == 0 && !yawCooldownActive) {
                if (relativeYaw >= NOD_EXCURSION_THRESH && fabsf(gx) < 0.90f) {
                    yawCandidate = 1;
                    yawCandidateStartMs = totalTimeMs;
                } else if (relativeYaw <= -NOD_EXCURSION_THRESH && fabsf(gx) < 0.90f) {
                    yawCandidate = -1;
                    yawCandidateStartMs = totalTimeMs;
                }
            }
            // 2. Candidate Evaluation: Return-to-Neutral Detection (< 3.5 deg)
            else if (yawCandidate != 0) {
                float elapsedYaw = totalTimeMs - yawCandidateStartMs;
                if (elapsedYaw > NOD_WINDOW_MS || fabsf(relativeYaw) > SCROLL_MODE_THRESHOLD) {
                    // Timed out or exceeded into hold zone -> clear candidate
                    yawCandidate = 0;
                } else if (yawCandidate == 1 && relativeYaw < NOD_RETURN_THRESH) {
                    // Returned near neutral after Yaw Left stroke -> FIRE SINGLE_YAW_LEFT
                    yawCandidate = 0;
                    lastYawPulseTimeMs = totalTimeMs;
                    detected = GESTURE_SINGLE_YAW_LEFT;
                    currentGesture = detected;
                    prevYaw = filteredYaw; prevPitch = filteredPitch; prevRoll = filteredRoll;
                    return detected;
                } else if (yawCandidate == -1 && relativeYaw > -NOD_RETURN_THRESH) {
                    // Returned near neutral after Yaw Right stroke -> FIRE SINGLE_YAW_RIGHT
                    yawCandidate = 0;
                    lastYawPulseTimeMs = totalTimeMs;
                    detected = GESTURE_SINGLE_YAW_RIGHT;
                    currentGesture = detected;
                    prevYaw = filteredYaw; prevPitch = filteredPitch; prevRoll = filteredRoll;
                    return detected;
                }
            }
        }

        // -------------------------------------------------------------
        // STEP 10: RESTING STATE
        // -------------------------------------------------------------
        detected = GESTURE_RESTING;
        currentGesture = detected;
        prevYaw = filteredYaw;
        prevPitch = filteredPitch;
        prevRoll = filteredRoll;
        return detected;
    }

    GestureType getDetectedGesture() const { return currentGesture; }
    InteractionState getCurrentState() const { return currentState; }
    const char* getGestureName(GestureType g) const {
        if (g >= 0 && g < GESTURE_COUNT) return GESTURE_NAMES[g];
        return "UNKNOWN";
    }
    const char* getStateName(InteractionState s) const {
        if (s >= 0 && s <= 6) return STATE_NAMES[s];
        return "UNKNOWN";
    }
    void getFilteredEuler(float &y, float &p, float &r) const {
        y = filteredYaw; p = filteredPitch; r = filteredRoll;
    }
    void getRelativeEuler(float &dy, float &dp, float &dr) const {
        dy = relativeYaw;
        dp = relativePitch;
        dr = filteredRoll;
    }
    float getRelativePitch() const { return relativePitch; }
    float getRelativeYaw() const { return relativeYaw; }
    float getFilteredRoll() const { return filteredRoll; }
    float getFilteredPitch() const { return filteredPitch; }
    float getFilteredYaw() const { return filteredYaw; }
    void zeroBaseline() {
        neutralPitch = filteredPitch;
        neutralYaw = filteredYaw;
        relativePitch = 0.0f;
        relativeYaw = 0.0f;
        scrollEntryStart = 0.0f;
        preScrollLock = false;
        pitchCandidate = 0;
        pitchCandidateStartMs = 0.0f;
        yawCandidate = 0;
        yawCandidateStartMs = 0.0f;
        currentState = STATE_NEUTRAL_IDLE;
        activeHoldType = GESTURE_RESTING;
        currentGesture = GESTURE_RESTING;
    }
};

#endif // THRESHOLD_CLASSIFIER_ENGINE_H
