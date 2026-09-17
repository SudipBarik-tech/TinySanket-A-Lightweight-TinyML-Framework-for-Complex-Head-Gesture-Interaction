"""
threshold_classifier.py
=======================
Deterministic Pure Threshold Gesture Classifier for HAT System (Zero ML, Zero Mouse Control).
Implements the multi-modal interaction state engine and deterministic signal processing rules.
"""

import math
import pandas as pd
import numpy as np
from pathlib import Path

from imu_kinematics import quat_to_euler, AdaptiveEMAFilter
from pure_modal_state_engine import PureModalStateEngine

def count_macro_pulses(sig, thresh=0.70, zero_thresh=0.25):
    """Counts distinct acceleration-deceleration cycles separated by return to neutral."""
    pulses = 0
    in_pulse = False
    for v in sig:
        if v > thresh and not in_pulse:
            pulses += 1
            in_pulse = True
        elif v < zero_thresh:
            in_pulse = False
    return pulses

class ThresholdClassifier:
    def __init__(self, sample_rate_hz=100.0):
        self.sample_rate_hz = sample_rate_hz
        self.filter = AdaptiveEMAFilter()
        self.fsm = PureModalStateEngine(sample_rate_hz=sample_rate_hz)
        self.reset()

    def reset(self):
        self.filter.reset()
        self.fsm.reset()

    def process_sample(self, ax, ay, az, gx, gy, gz, qi, qj, qk, qw, dt_ms=None):
        """Processes a single 100Hz IMU sample and returns the current gesture state."""
        raw_yaw, raw_pitch, raw_roll = quat_to_euler(qi, qj, qk, qw)
        filt_yaw, filt_pitch, filt_roll, dx, dy, dr = self.filter.update(raw_yaw, raw_pitch, raw_roll)
        gesture = self.fsm.update(ax, ay, az, gx, gy, gz, filt_yaw, filt_pitch, filt_roll, dt_ms=dt_ms)
        return gesture

    def classify_file(self, csv_filepath):
        """
        Classifies an entire CSV recording file using deterministic kinematic integration
        and modal state discrimination.
        """
        df = pd.read_csv(csv_filepath, comment='#')
        df.columns = [c.strip().lower() for c in df.columns]

        if len(df) < 15:
            return {'predicted_gesture': 'RESTING', 'total_samples': len(df)}

        gx, gy, gz = df['gx'].values, df['gy'].values, df['gz'].values
        dt = 0.01
        rad_to_deg = 57.2958

        # Continuous cumulative integrated angles
        cum_roll = np.cumsum(gx) * dt * rad_to_deg
        cum_pitch = np.cumsum(gy) * dt * rad_to_deg
        cum_yaw = np.cumsum(gz) * dt * rad_to_deg

        dur = len(df)
        gyro_energy = np.mean(gx**2 + gy**2 + gz**2)

        # 1. RESTING: flatline baseline
        if gyro_energy < 0.04 and max(abs(np.max(cum_yaw)), abs(np.min(cum_yaw)),
                                      abs(np.max(cum_pitch)), abs(np.min(cum_pitch)),
                                      abs(np.max(cum_roll)), abs(np.min(cum_roll))) < 6.0:
            return {'predicted_gesture': 'RESTING', 'total_samples': dur}

        pos_gx_pulses = count_macro_pulses(gx, thresh=0.70, zero_thresh=0.25)
        neg_gx_pulses = count_macro_pulses(-gx, thresh=0.70, zero_thresh=0.25)

        max_dr, min_dr = np.max(cum_roll), np.min(cum_roll)
        max_dp, min_dp = np.max(cum_pitch), np.min(cum_pitch)
        max_dy, min_dy = np.max(cum_yaw), np.min(cum_yaw)

        roll_act = max(max_dr, abs(min_dr))
        pitch_act = max(max_dp, abs(min_dp))
        yaw_act = max(max_dy, abs(min_dy))

        left_tilt_ratio = np.mean(cum_roll > 8.0)
        pitch_yaw_motion = np.std(cum_pitch) > 4.5 or np.std(cum_yaw) > 4.5

        # 2. LTHMOV (Left Tilt Sustained Hold > 65% with active Pitch/Yaw movement)
        if left_tilt_ratio > 0.65 and pitch_yaw_motion and dur > 320:
            pred = 'LEFT_TILT_HEAD_MOVEMENT_UP_PITCH_RIGHT_LEFT'

        # 3. DOUBLE TILTS (2 discrete macro pulses in roll)
        elif roll_act > pitch_act * 0.60 and roll_act > yaw_act * 0.60 and max_dr > abs(min_dr) and pos_gx_pulses >= 2:
            pred = 'DOUBLE_LEFT_TILT'
        elif roll_act > pitch_act * 0.60 and roll_act > yaw_act * 0.60 and abs(min_dr) > max_dr and neg_gx_pulses >= 2:
            pred = 'DOUBLE_RIGHT_TILT'

        # 4. LRUD Combo (Continuous multi-directional exploration across pitch AND yaw) [COMMENTED OUT]
        # elif np.std(cum_pitch) > 10.0 and np.std(cum_yaw) > 12.0 and dur > 350:
        #     pred = 'LEFT_RIGHT_UP_DOWN_COMBO'

        # 5. Directional Holds (Sustained hold angle maintained into the end of recording)
        elif np.mean(cum_pitch[-30:]) > 15.0 and np.sum(cum_pitch > 15.0) > 90 and np.max(abs(gy[-50:])) < 0.35:
            pred = 'HOLD_HEAD_UP'
        elif np.mean(cum_pitch[-30:]) < -15.0 and np.sum(cum_pitch < -15.0) > 90 and np.max(abs(gy[-50:])) < 0.35:
            pred = 'HOLD_HEAD_DOWN'
        elif np.mean(cum_yaw[-30:]) > 15.0 and np.sum(cum_yaw > 15.0) > 90 and np.max(abs(gz[-50:])) < 0.35:
            pred = 'HOLD_HEAD_LEFT'
        elif np.mean(cum_yaw[-30:]) < -15.0 and np.sum(cum_yaw < -15.0) > 90 and np.max(abs(gz[-50:])) < 0.35:
            pred = 'HOLD_HEAD_RIGHT'

        # 6. Single Roll Tilts (1 pulse)
        elif roll_act > pitch_act * 0.70 and roll_act > yaw_act * 0.70:
            pred = 'TILT_HEAD_LEFT' if max_dr > abs(min_dr) else 'TILT_HEAD_RIGHT'

        # 7. Single Pitch Pulses
        elif pitch_act > yaw_act:
            pred = 'SINGLE_PITCH_UP' if max_dp > abs(min_dp) else 'SINGLE_PITCH_DOWN'

        # 8. Single Yaw Pulses
        else:
            pred = 'SINGLE_YAW_LEFT' if max_dy > abs(min_dy) else 'SINGLE_YAW_RIGHT'

        return {
            'predicted_gesture': pred,
            'total_samples': dur
        }
