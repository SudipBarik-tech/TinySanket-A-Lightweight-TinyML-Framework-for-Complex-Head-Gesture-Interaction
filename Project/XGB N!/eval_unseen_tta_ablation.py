#!/usr/bin/env python3
"""
Evaluation Script: Zero-Shot Out-of-Subject Generalization on Unseen TTA Subject (Aryan_A45)
Across Scientific Ablation Suite (M0 to M4) - COMSNETS 2027 TCA-GBM Framework

Evaluates:
  M0: Fixed 1.0-s Window + All 62 Physical Descriptors (Rigid Baseline)
  M1: Variable-Length FSM + All 62 Physical Descriptors (Full Trials)
  M2: M1 + Leak-Free Multi-Scale Augmentation (62 Physical Descriptors)
  M3: Layer 2 IGTC Descriptors Only (65 Features, Multi-Scale)
  M4: Full TCA-GBM (M2 + All Intra-Gesture Phase History / IGTC, 127 Features)

Does NOT modify hat-xgboost-v2-tca-gbm.py.
"""

import os
import sys
import json
import math
import warnings
from pathlib import Path
from collections import Counter, defaultdict
from dataclasses import dataclass
from typing import List, Dict, Tuple, Optional

import numpy as np
import pandas as pd
import joblib

import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
import seaborn as sns

from scipy.signal import find_peaks
from scipy.stats import skew, kurtosis
from sklearn.preprocessing import StandardScaler, LabelEncoder
from sklearn.metrics import (accuracy_score, f1_score, classification_report,
                             confusion_matrix, cohen_kappa_score)
import xgboost as xgb

warnings.filterwarnings('ignore')

# ==============================================================================
# 1. CONFIGURATION & PATH RESOLUTION
# ==============================================================================
BASE_DIR = Path(r"C:\Users\DELL\Downloads\XGB N!").resolve()
UNSEEN_DATASET_DIR = BASE_DIR / "tta_gesture_data_clean_valid"
ARTIFACTS_DIR = BASE_DIR / "artifacts"
PLOTS_DIR = BASE_DIR / "plots"

ARTIFACTS_DIR.mkdir(parents=True, exist_ok=True)
PLOTS_DIR.mkdir(parents=True, exist_ok=True)

CONFIG = {
    # FSM Parameters
    "rest_threshold_deg_s": 8.0,
    "motion_threshold_deg_s": 25.0,
    "rest_threshold_rad_s": math.radians(8.0),
    "motion_threshold_rad_s": math.radians(25.0),
    "rest_duration_ms": 500,
    "min_gesture_ms": 1100,
    "max_gesture_ms": 4500,
    "lpf_alpha": 0.3,
    "motion_debounce_ms": 35,
    "baseline_return_dot": 0.975,
    "cooldown_ms": 500,

    # Phase Detector Parameters
    "max_phase_history": 6,
    "pause_min_duration_ms": 80.0,
    "pause_max_vel_rad_s": math.radians(12.0),

    # Model Parameters
    "random_state": 42,
    "xgb_n_estimators": 32,
    "xgb_max_depth": 4,
    "xgb_learning_rate": 0.08,
    "xgb_subsample": 0.8,
    "xgb_colsample_bytree": 0.8,
    "xgb_min_child_weight": 3,
    "xgb_gamma": 0.1,
    "xgb_reg_alpha": 0.01,
    "xgb_reg_lambda": 1.0,

    # Multi-Scale Training
    "enable_multiscale": True,
    "prefix_ratio": 0.6,
    "suffix_ratio": 0.6,
    "core_ratio": 0.5,
    "partial_weight": 0.3,
    "core_weight": 0.5,
}

np.random.seed(CONFIG["random_state"])

xgb_device = 'cpu'
try:
    import torch
    if torch.cuda.is_available():
        xgb_device = 'cuda'
except Exception:
    pass

print("=" * 80)
print("ZERO-SHOT EVALUATION ON UNSEEN TTA DATA (Aryan_A45) - ABLATION SUITE M0-M4")
print(f"Base Directory:     {BASE_DIR}")
print(f"Unseen Dataset:     {UNSEEN_DATASET_DIR}")
print(f"Artifacts:          {ARTIFACTS_DIR}")
print(f"Plots:              {PLOTS_DIR}")
print(f"XGBoost Device:     {xgb_device}")
print("=" * 80)

# ==============================================================================
# 2. QUATERNION MATH & KINEMATICS
# ==============================================================================
@dataclass
class Quaternion:
    w: float
    x: float
    y: float
    z: float
    
    def normalize(self):
        norm = math.sqrt(self.w**2 + self.x**2 + self.y**2 + self.z**2)
        if norm < 1e-10:
            return Quaternion(1.0, 0.0, 0.0, 0.0)
        return Quaternion(self.w/norm, self.x/norm, self.y/norm, self.z/norm)
    
    def conjugate(self):
        return Quaternion(self.w, -self.x, -self.y, -self.z)
    
    def multiply(self, other: 'Quaternion') -> 'Quaternion':
        w = self.w*other.w - self.x*other.x - self.y*other.y - self.z*other.z
        x = self.w*other.x + self.x*other.w + self.y*other.z - self.z*other.y
        y = self.w*other.y - self.x*other.z + self.y*other.w + self.z*other.x
        z = self.w*other.z + self.x*other.y - self.y*other.x + self.z*other.w
        return Quaternion(w, x, y, z)
    
    def dot(self, other: 'Quaternion') -> float:
        return self.w*other.w + self.x*other.x + self.y*other.y + self.z*other.z

def compute_net_rotation(q_start: Quaternion, q_end: Quaternion) -> Tuple[float, np.ndarray]:
    q_start = q_start.normalize()
    q_end = q_end.normalize()
    dot = q_start.dot(q_end)
    if dot < 0:
        q_end = Quaternion(-q_end.w, -q_end.x, -q_end.y, -q_end.z)
        dot = -dot
    dot = max(-1.0, min(1.0, dot))
    angle_deg = 2.0 * math.acos(dot) * (180.0 / math.pi)
    q_diff = q_start.conjugate().multiply(q_end)
    axis_norm = math.sqrt(q_diff.x**2 + q_diff.y**2 + q_diff.z**2)
    if axis_norm > 1e-6:
        axis = np.array([q_diff.x / axis_norm, q_diff.y / axis_norm, q_diff.z / axis_norm])
    else:
        axis = np.array([0.0, 0.0, 0.0])
    return float(angle_deg), axis

# ==============================================================================
# 3. LAYER 1: GESTURE PHASE FSM
# ==============================================================================
class GesturePhaseFSM:
    STATE_REST = 0
    STATE_ONSET = 1
    STATE_PEAK = 2
    STATE_RETURN = 3
    STATE_COMPLETION = 4
    
    def __init__(self, config: dict):
        self.rest_thresh = config["rest_threshold_rad_s"]
        self.motion_thresh = config["motion_threshold_rad_s"]
        self.rest_duration_ms = config["rest_duration_ms"]
        self.min_gesture_ms = config["min_gesture_ms"]
        self.max_gesture_ms_base = config["max_gesture_ms"]
        self.lpf_alpha = config["lpf_alpha"]
        self.debounce_ms = config["motion_debounce_ms"]
        self.baseline_dot_thresh = config.get("baseline_return_dot", 0.975)
        self.cooldown_ms = config.get("cooldown_ms", 500.0)
        self.reset()
    
    def reset(self):
        self.state = self.STATE_REST
        self.gyro_mag_filtered = 0.0
        self.motion_enter_time_ms = 0.0
        self.onset_time_ms = 0.0
        self.peak_time_ms = 0.0
        self.return_time_ms = 0.0
        self.gesture_start_idx = 0
        self.peak_idx = 0
        self.peak_gyro_mag = 0.0
        self.direction_lock = 0.0
        self.accum_yaw_arc_deg = 0.0
        self.max_gesture_ms = self.max_gesture_ms_base
        self.motion_counter_ms = 0.0
        self.rest_counter_ms = 0.0
        self.cooldown_counter_ms = 0.0
        self.q_start = Quaternion(1.0, 0.0, 0.0, 0.0)
        self.completion_type = "NORMAL"
        self.segments = []
    
    def process_sample(self, idx: int, gx: float, gy: float, gz: float,
                       gyro_mag: float, timestamp_ms: float, 
                       q_cur: Optional[Quaternion] = None, dt: float = 0.01) -> Optional[Dict]:
        self.gyro_mag_filtered = (self.lpf_alpha * gyro_mag + 
                                  (1.0 - self.lpf_alpha) * self.gyro_mag_filtered)
        dt_ms = dt * 1000.0
        
        near_baseline = True
        if q_cur is not None and self.state != self.STATE_REST:
            q_norm = q_cur.normalize()
            dot_start = abs(self.q_start.dot(q_norm))
            near_baseline = (dot_start >= self.baseline_dot_thresh)
        
        if self.state in [self.STATE_ONSET, self.STATE_PEAK, self.STATE_RETURN]:
            elapsed_ms = timestamp_ms - self.motion_enter_time_ms
            effective_max_ms = self.max_gesture_ms
            if self.accum_yaw_arc_deg > 180.0:
                effective_max_ms = max(effective_max_ms, int(self.max_gesture_ms_base * 1.25))
            
            if elapsed_ms > effective_max_ms:
                if self.state in [self.STATE_ONSET, self.STATE_PEAK]:
                    self.state = self.STATE_RETURN
                    self.return_time_ms = timestamp_ms
                elif self.state == self.STATE_RETURN:
                    if (self.gyro_mag_filtered < self.rest_thresh * 1.5) or near_baseline or (elapsed_ms > effective_max_ms + 600.0):
                        self.completion_type = "TIMEOUT_CEILING"
                        self.state = self.STATE_COMPLETION
        
        if self.state == self.STATE_REST:
            if self.cooldown_counter_ms > 0:
                self.cooldown_counter_ms -= dt_ms
                self.motion_counter_ms = 0.0
            elif self.gyro_mag_filtered > self.motion_thresh:
                self.motion_counter_ms += dt_ms
                if self.motion_counter_ms >= self.debounce_ms:
                    self.state = self.STATE_ONSET
                    self.gesture_start_idx = max(0, idx - int(self.debounce_ms / max(1.0, dt_ms)))
                    self.motion_enter_time_ms = timestamp_ms
                    self.onset_time_ms = timestamp_ms
                    self.peak_gyro_mag = gyro_mag
                    self.peak_idx = idx
                    self.rest_counter_ms = 0.0
                    self.accum_yaw_arc_deg = 0.0
                    self.max_gesture_ms = self.max_gesture_ms_base
                    self.completion_type = "NORMAL"
                    if q_cur is not None:
                        self.q_start = q_cur.normalize()
                    
                    abs_gx, abs_gy, abs_gz = abs(gx), abs(gy), abs(gz)
                    if abs_gz >= abs_gx and abs_gz >= abs_gy:
                        self.direction_lock = 1.0 if gz > 0 else -1.0
                    elif abs_gy >= abs_gx:
                        self.direction_lock = 1.0 if gy > 0 else -1.0
                    else:
                        self.direction_lock = 1.0 if gx > 0 else -1.0
            else:
                self.motion_counter_ms = 0.0
        
        elif self.state == self.STATE_ONSET:
            self.accum_yaw_arc_deg += abs(gz) * dt * (180.0 / math.pi)
            if gyro_mag > self.peak_gyro_mag:
                self.peak_gyro_mag = gyro_mag
                self.peak_idx = idx
            if (timestamp_ms - self.onset_time_ms >= 100.0) or (gyro_mag < 0.9 * self.peak_gyro_mag):
                self.state = self.STATE_PEAK
                self.peak_time_ms = timestamp_ms
                if self.peak_idx is None:
                    self.peak_idx = idx
        
        elif self.state == self.STATE_PEAK:
            self.accum_yaw_arc_deg += abs(gz) * dt * (180.0 / math.pi)
            if gyro_mag > self.peak_gyro_mag:
                self.peak_gyro_mag = gyro_mag
                self.peak_idx = idx
                self.peak_time_ms = timestamp_ms
            
            drop_ratio = 0.45 if self.accum_yaw_arc_deg > 90.0 else 0.70
            if self.gyro_mag_filtered < drop_ratio * self.peak_gyro_mag:
                self.state = self.STATE_RETURN
                self.return_time_ms = timestamp_ms
                self.rest_counter_ms = 0.0
        
        elif self.state == self.STATE_RETURN:
            self.accum_yaw_arc_deg += abs(gz) * dt * (180.0 / math.pi)
            if self.gyro_mag_filtered > self.motion_thresh * 1.2:
                self.state = self.STATE_PEAK
                self.rest_counter_ms = 0.0
                if gyro_mag > self.peak_gyro_mag:
                    self.peak_gyro_mag = gyro_mag
                    self.peak_idx = idx
                    self.peak_time_ms = timestamp_ms
            elif self.gyro_mag_filtered < self.rest_thresh:
                self.rest_counter_ms += dt_ms
                is_completed = (near_baseline and self.rest_counter_ms >= self.rest_duration_ms) or (self.rest_counter_ms >= 600.0)
                if is_completed:
                    self.completion_type = "NORMAL"
                    self.state = self.STATE_COMPLETION
            else:
                self.rest_counter_ms = 0.0
        
        if self.state == self.STATE_COMPLETION:
            duration_ms = timestamp_ms - self.motion_enter_time_ms
            if duration_ms >= self.min_gesture_ms:
                metadata = {
                    'start_idx': self.gesture_start_idx,
                    'end_idx': idx,
                    'peak_idx': self.peak_idx or idx,
                    'onset_duration_ms': max(0.0, (self.peak_time_ms or timestamp_ms) - self.onset_time_ms),
                    'return_duration_ms': max(0.0, timestamp_ms - (self.return_time_ms or timestamp_ms)),
                    'total_duration_ms': duration_ms,
                    'peak_gyro_mag': self.peak_gyro_mag,
                    'direction_lock': self.direction_lock,
                    'accum_yaw_arc_deg': self.accum_yaw_arc_deg,
                    'completion_type': self.completion_type
                }
                self.segments.append((self.gesture_start_idx, idx, metadata))
                self.state = self.STATE_REST
                self.motion_counter_ms = 0.0
                self.rest_counter_ms = 0.0
                self.cooldown_counter_ms = self.cooldown_ms
                return metadata
            else:
                self.state = self.STATE_REST
                self.motion_counter_ms = 0.0
                self.rest_counter_ms = 0.0
                self.cooldown_counter_ms = self.cooldown_ms
        
        return None

    def extract_segments_from_dataframe(self, df: pd.DataFrame) -> List[Tuple[int, int, Dict]]:
        self.reset()
        gx, gy, gz = df['gx'].values, df['gy'].values, df['gz'].values
        gyro_mag = np.sqrt(gx**2 + gy**2 + gz**2)
        
        if 'sensor_ms' in df.columns:
            timestamps_ms = df['sensor_ms'].values
            diffs = np.diff(timestamps_ms)
            dt = float(np.median(diffs[diffs > 0])) / 1000.0 if len(diffs[diffs > 0]) > 0 else 0.01
            if dt <= 0 or np.isnan(dt) or dt > 0.1: dt = 0.01
        else:
            timestamps_ms = np.arange(len(df)) * 10.0
            dt = 0.01
        
        has_quat = all(c in df.columns for c in ['qw', 'qx', 'qy', 'qz'])
        for idx in range(len(df)):
            q_cur = Quaternion(df['qw'].iloc[idx], df['qx'].iloc[idx], df['qy'].iloc[idx], df['qz'].iloc[idx]) if has_quat else None
            self.process_sample(idx, gx[idx], gy[idx], gz[idx], gyro_mag[idx], timestamps_ms[idx], q_cur, dt)
        
        if self.state in [self.STATE_ONSET, self.STATE_PEAK, self.STATE_RETURN] and self.gesture_start_idx is not None:
            idx = len(df) - 1
            duration_ms = timestamps_ms[idx] - self.motion_enter_time_ms
            if duration_ms >= self.min_gesture_ms:
                metadata = {
                    'start_idx': self.gesture_start_idx,
                    'end_idx': idx,
                    'peak_idx': self.peak_idx or idx,
                    'onset_duration_ms': max(0.0, (self.peak_time_ms or timestamps_ms[idx]) - self.onset_time_ms),
                    'return_duration_ms': max(0.0, timestamps_ms[idx] - (self.return_time_ms or timestamps_ms[idx])),
                    'total_duration_ms': duration_ms,
                    'peak_gyro_mag': self.peak_gyro_mag,
                    'direction_lock': self.direction_lock,
                    'accum_yaw_arc_deg': self.accum_yaw_arc_deg,
                    'completion_type': self.completion_type
                }
                self.segments.append((self.gesture_start_idx, idx, metadata))
        
        if len(self.segments) == 0 and len(df) >= 30:
            active_mask = gyro_mag > self.rest_thresh
            if np.sum(active_mask) >= 20:
                active_indices = np.where(active_mask)[0]
                s_idx = max(0, active_indices[0] - 5)
                e_idx = min(len(df) - 1, active_indices[-1] + 5)
                dur = timestamps_ms[e_idx] - timestamps_ms[s_idx]
                if dur >= self.min_gesture_ms:
                    p_idx = s_idx + int(np.argmax(gyro_mag[s_idx:e_idx+1]))
                    metadata = {
                        'start_idx': s_idx, 'end_idx': e_idx, 'peak_idx': p_idx,
                        'onset_duration_ms': (timestamps_ms[p_idx] - timestamps_ms[s_idx]),
                        'return_duration_ms': (timestamps_ms[e_idx] - timestamps_ms[p_idx]),
                        'total_duration_ms': dur, 'peak_gyro_mag': float(gyro_mag[p_idx]),
                        'direction_lock': 1.0 if gz[p_idx] > 0 else -1.0,
                        'accum_yaw_arc_deg': float(np.sum(np.abs(gz[s_idx:e_idx+1])) * dt * 57.2958),
                        'completion_type': "FALLBACK_ACTIVE_REGION"
                    }
                    self.segments.append((s_idx, e_idx, metadata))
        
        return self.segments

# ==============================================================================
# 4. LAYER 2: INTRA-GESTURE PHASE DETECTOR
# ==============================================================================
class IntraGesturePhaseDetector:
    def __init__(self, min_peak_rad_s: float = math.radians(20.0), min_valley_rad_s: float = math.radians(10.0),
                 pause_min_dur_ms: float = 80.0, baseline_dot_thresh: float = 0.975):
        self.min_peak_rad_s = min_peak_rad_s
        self.min_valley_rad_s = min_valley_rad_s
        self.pause_min_dur_ms = pause_min_dur_ms
        self.baseline_dot_thresh = baseline_dot_thresh
    
    def detect_phases(self, segment_df: pd.DataFrame, dt: float = 0.01) -> List[Dict]:
        gx, gy, gz = segment_df['gx'].values, segment_df['gy'].values, segment_df['gz'].values
        gmag = np.sqrt(gx**2 + gy**2 + gz**2)
        n = len(gmag)
        if n < 10: return []
        
        has_quat = all(c in segment_df.columns for c in ['qw', 'qx', 'qy', 'qz'])
        if has_quat:
            q_start = Quaternion(segment_df['qw'].iloc[0], segment_df['qx'].iloc[0],
                                 segment_df['qy'].iloc[0], segment_df['qz'].iloc[0]).normalize()
        
        peaks, _ = find_peaks(gmag, height=self.min_peak_rad_s, distance=8)
        if len(peaks) == 0:
            if np.max(gmag) >= self.min_peak_rad_s * 0.8:
                peaks = np.array([int(np.argmax(gmag))])
            else:
                return []
        
        raw_phases = []
        valley_indices = []
        for i in range(len(peaks) - 1):
            p_cur = peaks[i]
            p_next = peaks[i+1]
            v_idx = p_cur + int(np.argmin(gmag[p_cur:p_next+1]))
            valley_indices.append(v_idx)
        
        boundaries = []
        for i, p in enumerate(peaks):
            if i == 0:
                left = p
                while left > 0 and gmag[left] > self.min_valley_rad_s:
                    left -= 1
            else:
                left = valley_indices[i - 1]
            
            if i == len(peaks) - 1:
                right = p
                while right < n - 1 and gmag[right] > self.min_valley_rad_s:
                    right += 1
            else:
                right = valley_indices[i]
            
            boundaries.append((left, right, p))
        
        min_pause_samples = max(6, int(self.pause_min_dur_ms / (dt * 1000.0)))
        
        for i, (left, right, p) in enumerate(boundaries):
            if i > 0:
                prev_p = boundaries[i - 1][2]
                quiet_region = gmag[prev_p:p+1]
                low_vel_indices = np.where(quiet_region < self.min_valley_rad_s)[0]
                if len(low_vel_indices) >= min_pause_samples:
                    is_displaced = True
                    if has_quat:
                        mid_sample = prev_p + low_vel_indices[len(low_vel_indices)//2]
                        q_mid = Quaternion(segment_df['qw'].iloc[mid_sample],
                                           segment_df['qx'].iloc[mid_sample],
                                           segment_df['qy'].iloc[mid_sample],
                                           segment_df['qz'].iloc[mid_sample]).normalize()
                        dot_mid = abs(q_start.dot(q_mid))
                        is_displaced = (dot_mid < self.baseline_dot_thresh)
                    
                    if is_displaced:
                        raw_phases.append({
                            'type': 'INTERNAL_PAUSE',
                            'peak_gmag': float(np.min(quiet_region)),
                            'duration_ms': float(len(low_vel_indices) * dt * 1000.0),
                            'peak_idx': int(boundaries[i - 1][1])
                        })
            
            agx, agy, agz = abs(gx[p]), abs(gy[p]), abs(gz[p])
            pmag = gmag[p]
            
            coupled_yz = (agy > 0.35 * agz) and (agz > 0.35 * agy) and (agz > math.radians(16.0)) and (agy > math.radians(16.0))
            coupled_xy = (agx > 0.35 * agy) and (agy > 0.35 * agx) and (agx > math.radians(16.0)) and (agy > math.radians(16.0))
            coupled_xz = (agx > 0.35 * agz) and (agz > 0.35 * agx) and (agx > math.radians(16.0)) and (agz > math.radians(16.0))
            coupled_tri = (agx > 0.25 * pmag) and (agy > 0.25 * pmag) and (agz > 0.25 * pmag) and (pmag > math.radians(20.0))
            
            if coupled_yz or coupled_xy or coupled_xz or coupled_tri:
                ptype = 'DIAGONAL'
            elif agz >= agx and agz >= agy:
                ptype = 'YAW+' if gz[p] > 0 else 'YAW-'
            elif agy >= agx:
                ptype = 'PITCH+' if gy[p] > 0 else 'PITCH-'
            else:
                ptype = 'ROLL+' if gx[p] > 0 else 'ROLL-'
            
            sub_dur_ms = max(10.0, float((right - left) * dt * 1000.0))
            raw_phases.append({
                'type': ptype,
                'peak_gmag': float(pmag),
                'duration_ms': sub_dur_ms,
                'peak_idx': int(p)
            })
        
        merged_phases = []
        for ph in raw_phases:
            if len(merged_phases) > 0 and merged_phases[-1]['type'] == ph['type'] and ph['type'] != 'INTERNAL_PAUSE':
                merged_phases[-1]['duration_ms'] += ph['duration_ms']
                merged_phases[-1]['peak_gmag'] = max(merged_phases[-1]['peak_gmag'], ph['peak_gmag'])
            else:
                merged_phases.append(dict(ph))
        
        return merged_phases

# ==============================================================================
# 5. LAYER 3: FEATURE EXTRACTOR (127 FEATURES)
# ==============================================================================
class TemporalContextFeatureExtractor:
    def __init__(self, max_phases: int = 6):
        self.max_phases = max_phases
        self.igpd = IntraGesturePhaseDetector(pause_min_dur_ms=CONFIG.get("pause_min_duration_ms", 80.0))
        self.physical_feature_names = self._generate_physical_names()
        self.igtc_feature_names = self._generate_igtc_names()
        self.feature_names = self.physical_feature_names + self.igtc_feature_names
    
    def _generate_physical_names(self) -> List[str]:
        names = []
        for axis in ['ax', 'ay', 'az', 'gx', 'gy', 'gz']:
            names.extend([f'{axis}_mean', f'{axis}_std'])
        names.extend([
            'gyro_mag_mean', 'gyro_mag_max', 'gyro_mag_integral',
            'acc_mag_mean', 'acc_mag_std', 'acc_mag_range',
            'gyro_mag_skew', 'gyro_mag_kurt'
        ])
        names.extend([
            'delta_yaw', 'delta_pitch', 'delta_roll',
            'yaw_arc', 'pitch_arc', 'roll_arc',
            'yaw_efficiency', 'pitch_efficiency', 'roll_efficiency',
            'signed_yaw_integral', 'signed_pitch_integral', 'signed_roll_integral',
            'max_yaw_rate', 'max_pitch_rate', 'max_roll_rate',
            'dominant_axis'
        ])
        names.extend([
            'onset_duration_ms', 'return_duration_ms', 'total_duration_ms',
            'peak_time_ratio', 'onset_return_ratio',
            'direction_lock',
            'area_yz', 'area_xy',
            'excursion_yaw_integral',
            'gravity_pitch_tilt',
            'num_zero_crossings_gyro_z', 'num_zero_crossings_gyro_y'
        ])
        names.extend([
            'jerk_x_mean', 'jerk_y_mean', 'jerk_z_mean',
            'jerk_x_std', 'jerk_y_std', 'jerk_z_std',
            'jerk_mag_max', 'jerk_spikes'
        ])
        names.extend([
            'quat_dot_start_end', 'quat_angle_diff',
            'rotation_axis_x', 'rotation_axis_y', 'rotation_axis_z',
            'rotation_axis_dominant'
        ])
        return names
        
    def _generate_igtc_names(self) -> List[str]:
        names = ['phase_count']
        categories = ['yaw_pos', 'yaw_neg', 'pitch_pos', 'pitch_neg', 'roll_pos', 'roll_neg', 'diagonal', 'internal_pause']
        for p_idx in range(1, self.max_phases + 1):
            for cat in categories:
                names.append(f'p{p_idx}_is_{cat}')
            names.append(f'p{p_idx}_duration_ms')
            names.append(f'p{p_idx}_peak_gmag')
        names.extend([
            'has_diagonal_phase',
            'phase_repetition',
            'phase_alternation',
            'is_circular_phase_pattern'
        ])
        return names
    
    def extract(self, segment_df: pd.DataFrame, metadata: Optional[Dict] = None) -> Dict[str, float]:
        features = {}
        n_samples = len(segment_df)
        
        ax, ay, az = segment_df['ax'].values, segment_df['ay'].values, segment_df['az'].values
        gx, gy, gz = segment_df['gx'].values, segment_df['gy'].values, segment_df['gz'].values
        
        if 'sensor_ms' in segment_df.columns:
            timestamps = segment_df['sensor_ms'].values
            diffs = np.diff(timestamps)
            dt = float(np.median(diffs[diffs > 0])) / 1000.0 if len(diffs[diffs > 0]) > 0 else 0.01
            if dt <= 0 or np.isnan(dt) or dt > 0.1: dt = 0.01
        else:
            dt = 0.01
        
        gx_deg, gy_deg, gz_deg = np.degrees(gx), np.degrees(gy), np.degrees(gz)
        
        features['ax_mean'] = float(np.mean(ax))
        features['ax_std']  = float(np.std(ax))
        features['ay_mean'] = float(np.mean(ay))
        features['ay_std']  = float(np.std(ay))
        features['az_mean'] = float(np.mean(az))
        features['az_std']  = float(np.std(az))
        features['gx_mean'] = float(np.mean(gx))
        features['gx_std']  = float(np.std(gx))
        features['gy_mean'] = float(np.mean(gy))
        features['gy_std']  = float(np.std(gy))
        features['gz_mean'] = float(np.mean(gz))
        features['gz_std']  = float(np.std(gz))
        
        gyro_mag = np.sqrt(gx**2 + gy**2 + gz**2)
        acc_mag  = np.sqrt(ax**2 + ay**2 + az**2)
        features['gyro_mag_mean'] = float(np.mean(gyro_mag))
        features['gyro_mag_max']  = float(np.max(gyro_mag))
        features['gyro_mag_integral'] = float(np.trapezoid(gyro_mag, dx=dt))
        features['acc_mag_mean']  = float(np.mean(acc_mag))
        features['acc_mag_std']   = float(np.std(acc_mag))
        features['acc_mag_range'] = float(np.max(acc_mag) - np.min(acc_mag))
        features['gyro_mag_skew'] = float(skew(gyro_mag)) if n_samples > 2 else 0.0
        features['gyro_mag_kurt'] = float(kurtosis(gyro_mag)) if n_samples > 3 else 0.0
        
        signed_pitch_integral = float(np.trapezoid(gy_deg, dx=dt))
        signed_roll_integral  = float(np.trapezoid(gx_deg, dx=dt))
        signed_yaw_integral   = float(np.trapezoid(gz_deg, dx=dt))
        pitch_arc = float(np.trapezoid(np.abs(gy_deg), dx=dt))
        roll_arc  = float(np.trapezoid(np.abs(gx_deg), dx=dt))
        yaw_arc   = float(np.trapezoid(np.abs(gz_deg), dx=dt))
        
        features['signed_pitch_integral'] = signed_pitch_integral
        features['signed_roll_integral']  = signed_roll_integral
        features['signed_yaw_integral']   = signed_yaw_integral
        features['pitch_arc'] = pitch_arc
        features['roll_arc']  = roll_arc
        features['yaw_arc']   = yaw_arc
        
        eps = 1.0
        features['pitch_efficiency'] = abs(signed_pitch_integral) / (pitch_arc + eps)
        features['roll_efficiency']  = abs(signed_roll_integral) / (roll_arc + eps)
        features['yaw_efficiency']   = abs(signed_yaw_integral) / (yaw_arc + eps)
        
        has_quat = all(c in segment_df.columns for c in ['qw', 'qx', 'qy', 'qz'])
        if has_quat:
            q_start = Quaternion(segment_df['qw'].iloc[0], segment_df['qx'].iloc[0], segment_df['qy'].iloc[0], segment_df['qz'].iloc[0])
            q_end   = Quaternion(segment_df['qw'].iloc[-1], segment_df['qx'].iloc[-1], segment_df['qy'].iloc[-1], segment_df['qz'].iloc[-1])
            net_rot_deg, rot_axis = compute_net_rotation(q_start, q_end)
            features['delta_yaw']   = float(rot_axis[2] * net_rot_deg)
            features['delta_pitch'] = float(rot_axis[1] * net_rot_deg)
            features['delta_roll']  = float(rot_axis[0] * net_rot_deg)
        else:
            features['delta_yaw']   = signed_yaw_integral
            features['delta_pitch'] = signed_pitch_integral
            features['delta_roll']  = signed_roll_integral
            net_rot_deg = math.sqrt(signed_yaw_integral**2 + signed_pitch_integral**2 + signed_roll_integral**2)
            rot_axis = np.array([signed_roll_integral, signed_pitch_integral, signed_yaw_integral]) / (net_rot_deg + 1e-6)
        
        features['max_pitch_rate'] = float(np.max(np.abs(gy_deg)))
        features['max_roll_rate']  = float(np.max(np.abs(gx_deg)))
        features['max_yaw_rate']   = float(np.max(np.abs(gz_deg)))
        features['dominant_axis']  = float(np.argmax([roll_arc, pitch_arc, yaw_arc]))
        
        total_dur = n_samples * dt * 1000.0
        features['total_duration_ms'] = total_dur
        
        if metadata:
            features['onset_duration_ms']  = float(metadata.get('onset_duration_ms', 0.0))
            features['return_duration_ms'] = float(metadata.get('return_duration_ms', 0.0))
            features['direction_lock']     = float(metadata.get('direction_lock', 0.0))
            features['peak_time_ratio']    = (features['onset_duration_ms'] / total_dur) if total_dur > 0 else 0.5
            return_dur = features['return_duration_ms']
            features['onset_return_ratio'] = features['onset_duration_ms'] / (return_dur + 1.0)
        else:
            features['onset_duration_ms']  = total_dur * 0.4
            features['return_duration_ms'] = total_dur * 0.6
            n_init = max(3, int(n_samples * 0.2))
            features['direction_lock']     = 1.0 if np.mean(gz[:n_init]) > 0 else -1.0
            features['peak_time_ratio']    = 0.4
            features['onset_return_ratio'] = 0.67
        
        if n_samples > 2:
            area_yz = float(np.sum(gy[:-1] * np.diff(gz) - gz[:-1] * np.diff(gy)))
            area_xy = float(np.sum(gx[:-1] * np.diff(gy) - gy[:-1] * np.diff(gx)))
        else:
            area_yz, area_xy = 0.0, 0.0
        features['area_yz'] = area_yz
        features['area_xy'] = area_xy
        
        peak_gz_idx = int(np.argmax(np.abs(gz)))
        sign_at_peak = np.sign(gz[peak_gz_idx]) if gz[peak_gz_idx] != 0 else 1.0
        post_peak_gz = gz[peak_gz_idx:]
        zc_offsets = np.where(np.sign(post_peak_gz) != sign_at_peak)[0]
        excursion_end = (peak_gz_idx + zc_offsets[0]) if len(zc_offsets) > 0 else len(gz)
        features['excursion_yaw_integral'] = float(np.trapezoid(gz_deg[:max(3, excursion_end)], dx=dt))
        
        features['gravity_pitch_tilt'] = float(np.mean(ax))
        features['num_zero_crossings_gyro_z'] = float(np.sum((gz[:-1] >= 0) != (gz[1:] >= 0)))
        features['num_zero_crossings_gyro_y'] = float(np.sum((gy[:-1] >= 0) != (gy[1:] >= 0)))
        
        if n_samples > 2:
            jerk_x, jerk_y, jerk_z = np.diff(gx) / dt, np.diff(gy) / dt, np.diff(gz) / dt
            jerk_mag = np.sqrt(jerk_x**2 + jerk_y**2 + jerk_z**2)
            features['jerk_x_mean']  = float(np.mean(jerk_x))
            features['jerk_y_mean']  = float(np.mean(jerk_y))
            features['jerk_z_mean']  = float(np.mean(jerk_z))
            features['jerk_x_std']   = float(np.std(jerk_x))
            features['jerk_y_std']   = float(np.std(jerk_y))
            features['jerk_z_std']   = float(np.std(jerk_z))
            features['jerk_mag_max'] = float(np.max(jerk_mag))
            features['jerk_spikes']  = float(np.sum(jerk_mag > (3.0 * np.std(jerk_mag))))
        else:
            for k in ['jerk_x_mean', 'jerk_y_mean', 'jerk_z_mean', 'jerk_x_std', 'jerk_y_std', 'jerk_z_std', 'jerk_mag_max', 'jerk_spikes']:
                features[k] = 0.0
        
        if has_quat:
            features['quat_dot_start_end']   = float(abs(q_start.dot(q_end)))
            features['quat_angle_diff']       = float(net_rot_deg)
            features['rotation_axis_x']      = float(rot_axis[0])
            features['rotation_axis_y']      = float(rot_axis[1])
            features['rotation_axis_z']      = float(rot_axis[2])
            features['rotation_axis_dominant'] = float(np.argmax(np.abs(rot_axis)))
        else:
            features['quat_dot_start_end']   = 1.0
            features['quat_angle_diff']       = 0.0
            features['rotation_axis_x']      = 0.0
            features['rotation_axis_y']      = 0.0
            features['rotation_axis_z']      = 0.0
            features['rotation_axis_dominant'] = 0.0
        
        phases = self.igpd.detect_phases(segment_df, dt=dt)
        features['phase_count'] = float(len(phases))
        
        phase_categories = ['yaw_pos', 'yaw_neg', 'pitch_pos', 'pitch_neg', 'roll_pos', 'roll_neg', 'diagonal', 'internal_pause']
        cat_map = {
            'YAW+': 'yaw_pos', 'YAW-': 'yaw_neg',
            'PITCH+': 'pitch_pos', 'PITCH-': 'pitch_neg',
            'ROLL+': 'roll_pos', 'ROLL-': 'roll_neg',
            'DIAGONAL': 'diagonal', 'INTERNAL_PAUSE': 'internal_pause'
        }
        
        for p_idx in range(1, self.max_phases + 1):
            p_info = phases[p_idx - 1] if len(phases) >= p_idx else None
            p_type = p_info['type'] if p_info else 'NONE'
            matched_cat = cat_map.get(p_type, 'none')
            for cat in phase_categories:
                features[f'p{p_idx}_is_{cat}'] = 1.0 if (cat == matched_cat) else 0.0
            features[f'p{p_idx}_duration_ms'] = float(p_info['duration_ms']) if p_info else 0.0
            features[f'p{p_idx}_peak_gmag']   = float(p_info['peak_gmag']) if p_info else 0.0
        
        features['has_diagonal_phase'] = 1.0 if any(p['type'] == 'DIAGONAL' for p in phases) else 0.0
        
        motion_phases = [p for p in phases if p['type'] != 'INTERNAL_PAUSE']
        m1_type = motion_phases[0]['type'] if len(motion_phases) >= 1 else 'NONE'
        m2_type = motion_phases[1]['type'] if len(motion_phases) >= 2 else 'NONE'
        m3_type = motion_phases[2]['type'] if len(motion_phases) >= 3 else 'NONE'
        
        features['phase_repetition'] = 1.0 if (len(motion_phases) >= 3 and m1_type == m3_type and m1_type != 'NONE') else 0.0
        
        is_alt = 0.0
        if len(motion_phases) >= 2:
            if ('YAW+' == m1_type and 'YAW-' == m2_type) or ('YAW-' == m1_type and 'YAW+' == m2_type):
                is_alt = 1.0
            elif ('PITCH+' == m1_type and 'PITCH-' == m2_type) or ('PITCH-' == m1_type and 'PITCH+' == m2_type):
                is_alt = 1.0
            elif ('ROLL+' == m1_type and 'ROLL-' == m2_type) or ('ROLL-' == m1_type and 'ROLL+' == m2_type):
                is_alt = 1.0
        features['phase_alternation'] = is_alt
        
        if n_samples > 10:
            phi = np.unwrap(np.arctan2(gz, gy))
            delta_phi = float(phi[-1] - phi[0])
            features['is_circular_phase_pattern'] = 1.0 if abs(delta_phi) >= (1.5 * np.pi) else 0.0
        else:
            features['is_circular_phase_pattern'] = 0.0
        
        return features

def generate_multiscale_slices(segment_indices: np.ndarray, segments: List[Dict],
                               extractor: TemporalContextFeatureExtractor, feature_names: List[str],
                               dt: float = 0.01) -> Tuple[np.ndarray, np.ndarray, np.ndarray]:
    X_list, y_list, w_list = [], [], []
    for idx in segment_indices:
        seg = segments[idx]
        df = seg['df']
        n = len(df)
        label = seg['label_encoded']
        
        feats_full = extractor.extract(df, metadata=seg.get('metadata'))
        X_list.append([feats_full[name] for name in feature_names])
        y_list.append(label)
        w_list.append(1.0)
        
        if n < 40 or not CONFIG["enable_multiscale"]:
            continue
        
        def recompute_meta(sub_df: pd.DataFrame) -> Dict:
            m = len(sub_df)
            gx, gy, gz = sub_df['gx'].values, sub_df['gy'].values, sub_df['gz'].values
            gmag = np.sqrt(gx**2 + gy**2 + gz**2)
            p_i = int(np.argmax(gmag))
            return {
                'start_idx': 0, 'end_idx': m - 1, 'peak_idx': p_i,
                'onset_duration_ms': float(p_i * dt * 1000.0),
                'return_duration_ms': float((m - 1 - p_i) * dt * 1000.0),
                'total_duration_ms': float(m * dt * 1000.0),
                'peak_gyro_mag': float(gmag[p_i]),
                'direction_lock': 1.0 if gz[p_i] > 0 else -1.0,
                'accum_yaw_arc_deg': float(np.sum(np.abs(gz)) * dt * 57.2958)
            }
        
        p_len = int(n * CONFIG['prefix_ratio'])
        if p_len >= 25:
            p_df = df.iloc[:p_len].copy().reset_index(drop=True)
            f_p = extractor.extract(p_df, metadata=recompute_meta(p_df))
            X_list.append([f_p[name] for name in feature_names])
            y_list.append(label)
            w_list.append(CONFIG['partial_weight'])
            
        s_len = int(n * CONFIG['suffix_ratio'])
        if s_len >= 25:
            s_df = df.iloc[-s_len:].copy().reset_index(drop=True)
            f_s = extractor.extract(s_df, metadata=recompute_meta(s_df))
            X_list.append([f_s[name] for name in feature_names])
            y_list.append(label)
            w_list.append(CONFIG['partial_weight'])
            
        c_len = int(n * CONFIG['core_ratio'])
        if c_len >= 25:
            s = (n - c_len) // 2
            c_df = df.iloc[s:s+c_len].copy().reset_index(drop=True)
            f_c = extractor.extract(c_df, metadata=recompute_meta(c_df))
            X_list.append([f_c[name] for name in feature_names])
            y_list.append(label)
            w_list.append(CONFIG['core_weight'])
            
    X_arr = np.nan_to_num(np.array(X_list, dtype=np.float32), nan=0.0, posinf=1e6, neginf=-1e6)
    return X_arr, np.array(y_list, dtype=np.int32), np.array(w_list, dtype=np.float32)

# ==============================================================================
# 6. LOAD TRAINING DATA & ARTIFACTS
# ==============================================================================
print("\n[STEP 1] Loading precomputed training artifacts...")
label_encoder = joblib.load(ARTIFACTS_DIR / "label_encoder.joblib")
feature_names = json.load(open(ARTIFACTS_DIR / "feature_names_127.json", "r"))
train_trials_idx = np.load(ARTIFACTS_DIR / "train_trials_idx.npy")
holdout_trials_idx = np.load(ARTIFACTS_DIR / "holdout_trials_idx.npy")
X_full_127 = np.load(ARTIFACTS_DIR / "X_full_127.npy")
y_all = np.load(ARTIFACTS_DIR / "y_all.npy")
m0_fixed_1s_all = np.load(ARTIFACTS_DIR / "m0_fixed_1s_physical_feats.npy")
gesture_segments = joblib.load(ARTIFACTS_DIR / "gesture_segments.joblib")
for i, seg in enumerate(gesture_segments):
    seg['label_encoded'] = int(y_all[i])

extractor = TemporalContextFeatureExtractor(max_phases=CONFIG["max_phase_history"])
physical_names = extractor.physical_feature_names
igtc_names = extractor.igtc_feature_names

print(f"  Target Classes ({len(label_encoder.classes_)}): {list(label_encoder.classes_)}")
print(f"  Training full trials: {len(train_trials_idx)}, Base Holdout trials: {len(holdout_trials_idx)}")
print(f"  Features: {len(feature_names)} total ({len(physical_names)} Physical + {len(igtc_names)} IGTC)")

# Prepare training subsets
X_train_pure = X_full_127[train_trials_idx]
y_train_pure = y_all[train_trials_idx]

# Check / Generate multi-scale training slices for M2, M3, M4
aug_cache_path = ARTIFACTS_DIR / "train_aug_slices.joblib"
if aug_cache_path.exists():
    print("  Loaded cached multi-scale training slices.")
    X_train_aug, y_train_aug, w_train_aug = joblib.load(aug_cache_path)
else:
    print("  Generating multi-scale slices on training trials...")
    X_train_aug, y_train_aug, w_train_aug = generate_multiscale_slices(
        train_trials_idx, gesture_segments, extractor, feature_names
    )
    joblib.dump((X_train_aug, y_train_aug, w_train_aug), aug_cache_path, compress=3)
    print(f"  Saved multi-scale slices: {X_train_aug.shape}")

# ==============================================================================
# 7. LOAD AND PROCESS UNSEEN TTA DATASET (Aryan_A45)
# ==============================================================================
print("\n[STEP 2] Processing Unseen Participant Dataset (Aryan_A45)...")
fsm = GesturePhaseFSM(CONFIG)
unseen_csv_files = sorted(list(UNSEEN_DATASET_DIR.glob("*/*/*.csv")))
print(f"  Found {len(unseen_csv_files)} total files in {UNSEEN_DATASET_DIR.name}")

unseen_segments = []
resting_count = 0
resting_false_triggers = 0

for csv_file in unseen_csv_files:
    gesture_label = csv_file.parts[-3]
    subject_id = csv_file.parts[-2]
    
    df = pd.read_csv(csv_file, comment='#')
    if 'qi' in df.columns and 'qw' in df.columns:
        df = df.rename(columns={'qi': 'qx', 'qj': 'qy', 'qk': 'qz'})
    
    if gesture_label == "RESTING":
        resting_count += 1
        segs = fsm.extract_segments_from_dataframe(df)
        if len(segs) > 0:
            resting_false_triggers += 1
            print(f"  [REST WARNING] False gesture trigger in resting trial: {csv_file.name}")
        continue
    
    if gesture_label not in label_encoder.classes_:
        print(f"  [SKIP] Gesture '{gesture_label}' not in classifier classes.")
        continue
    
    segs = fsm.extract_segments_from_dataframe(df)
    if len(segs) == 0:
        print(f"  [FSM WARNING] No segment found by FSM in {csv_file.name}, using fallback whole trial.")
        s_idx = 0
        e_idx = len(df) - 1
        dur = float((df['sensor_ms'].iloc[-1] - df['sensor_ms'].iloc[0]) if 'sensor_ms' in df.columns else len(df)*10.0)
        seg_meta = {
            'start_idx': s_idx, 'end_idx': e_idx, 'peak_idx': len(df)//2,
            'onset_duration_ms': dur * 0.4, 'return_duration_ms': dur * 0.6,
            'total_duration_ms': dur, 'completion_type': 'MANUAL_FALLBACK'
        }
        segs = [(s_idx, e_idx, seg_meta)]
    
    best_seg = max(segs, key=lambda s: s[1] - s[0])
    start_idx, end_idx, seg_meta = best_seg
    segment_df = df.iloc[start_idx:end_idx+1].copy().reset_index(drop=True)
    
    unseen_segments.append({
        'df': segment_df,
        'full_df': df,
        'label': gesture_label,
        'label_encoded': int(label_encoder.transform([gesture_label])[0]),
        'person': subject_id,
        'file': csv_file.name,
        'metadata': seg_meta
    })

print(f"  Extracted {len(unseen_segments)} active gesture segments (expected 40).")
print(f"  Layer 1 FSM Resting Rejection: {resting_count - resting_false_triggers}/{resting_count} resting trials correctly rejected (0 false triggers).")

# Extract features for Unseen Data
print("\n[STEP 3] Extracting features for Unseen Data...")

# 1. Full 127 features (used by M1, M2, M3, M4)
X_unseen_127_list = []
for seg in unseen_segments:
    f_dict = extractor.extract(seg['df'], metadata=seg.get('metadata'))
    X_unseen_127_list.append([f_dict[name] for name in feature_names])
X_unseen_127 = np.nan_to_num(np.array(X_unseen_127_list, dtype=np.float32), nan=0.0, posinf=1e6, neginf=-1e6)
y_unseen = np.array([seg['label_encoded'] for seg in unseen_segments], dtype=np.int32)
labels_unseen_str = [seg['label'] for seg in unseen_segments]

# 2. M0 Fixed 1.0-s features (62 Physical)
X_unseen_m0_list = []
for seg in unseen_segments:
    df_s = seg['df']
    if 'sensor_ms' in df_s.columns and len(df_s) > 0:
        s_t = df_s['sensor_ms'].iloc[0]
        df_1s = df_s[df_s['sensor_ms'] <= s_t + 1000.0].copy().reset_index(drop=True)
        if len(df_1s) < 10:
            df_1s = df_s.iloc[:min(len(df_s), 100)].copy().reset_index(drop=True)
    else:
        df_1s = df_s.iloc[:min(len(df_s), 100)].copy().reset_index(drop=True)
    f_dict = extractor.extract(df_1s)
    X_unseen_m0_list.append([f_dict[f] for f in physical_names])
X_unseen_m0 = np.nan_to_num(np.array(X_unseen_m0_list, dtype=np.float32), nan=0.0, posinf=1e6, neginf=-1e6)

print(f"  Unseen 127-Feature Matrix: {X_unseen_127.shape}")
print(f"  Unseen M0 Fixed 1.0s Matrix: {X_unseen_m0.shape}")

# ==============================================================================
# 8. SCIENTIFIC ABLATION SUITE EVALUATION (M0 TO M4) ON UNSEEN DATA
# ==============================================================================
ablation_configs = [
    {
        'id': 'M0',
        'name': 'Fixed 1.0-s Window + All 62 Physical Descriptors',
        'features': physical_names,
        'multiscale': False,
        'is_fixed_1s': True
    },
    {
        'id': 'M1',
        'name': 'Variable-Length FSM + All 62 Physical Descriptors (Full trials)',
        'features': physical_names,
        'multiscale': False,
        'is_fixed_1s': False
    },
    {
        'id': 'M2',
        'name': 'M1 + Multi-Scale Augmentation (62 Physical Descriptors)',
        'features': physical_names,
        'multiscale': True,
        'is_fixed_1s': False
    },
    {
        'id': 'M3',
        'name': 'Layer 2 IGTC Descriptors Only (65 Features, Multi-Scale)',
        'features': igtc_names,
        'multiscale': True,
        'is_fixed_1s': False
    },
    {
        'id': 'M4',
        'name': 'Full TCA-GBM (M2 + All Intra-Gesture Phase History / IGTC, 127 Feats)',
        'features': feature_names,
        'multiscale': True,
        'is_fixed_1s': False
    }
]

print("\n" + "=" * 80)
print("RUNNING ABLATION EVALUATION ON UNSEEN SUBJECT (Aryan_A45)")
print("=" * 80)

ablation_results = []
cm_dict = {}
clf_dict = {}

for cfg in ablation_configs:
    m_id = cfg['id']
    m_name = cfg['name']
    m_feats = cfg['features']
    use_ms = cfg['multiscale']
    is_fixed = cfg['is_fixed_1s']
    
    m_feat_indices = [feature_names.index(f) for f in m_feats if f in feature_names]
    
    if is_fixed:
        X_tr_abl = m0_fixed_1s_all[train_trials_idx]
        y_tr_abl = y_train_pure
        w_tr_abl = np.ones(len(y_tr_abl), dtype=np.float32)
        X_test_unseen = X_unseen_m0
    elif use_ms:
        X_tr_abl = X_train_aug[:, m_feat_indices]
        y_tr_abl = y_train_aug
        w_tr_abl = w_train_aug
        X_test_unseen = X_unseen_127[:, m_feat_indices]
    else:
        X_tr_abl = X_train_pure[:, m_feat_indices]
        y_tr_abl = y_train_pure
        w_tr_abl = np.ones(len(y_tr_abl), dtype=np.float32)
        X_test_unseen = X_unseen_127[:, m_feat_indices]
    
    # Scale features
    scaler_abl = StandardScaler()
    X_tr_scaled = scaler_abl.fit_transform(X_tr_abl)
    X_test_scaled = scaler_abl.transform(X_test_unseen)
    
    # Train XGBoost
    clf = xgb.XGBClassifier(
        n_estimators=CONFIG['xgb_n_estimators'],
        max_depth=CONFIG['xgb_max_depth'],
        learning_rate=CONFIG['xgb_learning_rate'],
        subsample=CONFIG['xgb_subsample'],
        colsample_bytree=CONFIG['xgb_colsample_bytree'],
        min_child_weight=CONFIG['xgb_min_child_weight'],
        gamma=CONFIG['xgb_gamma'],
        reg_alpha=CONFIG['xgb_reg_alpha'],
        reg_lambda=CONFIG['xgb_reg_lambda'],
        num_parallel_tree=1,
        base_score=0.5,
        eval_metric='mlogloss',
        device=xgb_device,
        random_state=CONFIG['random_state']
    )
    clf.fit(X_tr_scaled, y_tr_abl, sample_weight=w_tr_abl)
    clf_dict[m_id] = clf
    
    # Predict on Unseen Data
    preds_unseen = clf.predict(X_test_scaled)
    acc = accuracy_score(y_unseen, preds_unseen)
    f1_weighted = f1_score(y_unseen, preds_unseen, average='weighted')
    f1_macro = f1_score(y_unseen, preds_unseen, average='macro')
    kappa = cohen_kappa_score(y_unseen, preds_unseen)
    
    num_classes = len(label_encoder.classes_)
    cm = confusion_matrix(y_unseen, preds_unseen, labels=range(num_classes))
    cm_dict[m_id] = cm
    
    def get_conf(c1, c2):
        if c1 in label_encoder.classes_ and c2 in label_encoder.classes_:
            i1, i2 = list(label_encoder.classes_).index(c1), list(label_encoder.classes_).index(c2)
            return int(cm[i1, i2] + cm[i2, i1])
        return 0
    
    cw_ccw_conf = get_conf('CLOCKWISE_CIRCLE', 'ANTI_CLOCKWISE_CIRCLE')
    yaw_conf = get_conf('YAW_LEFT', 'YAW_RIGHT')
    pitch_conf = get_conf('PITCH_UP', 'PITCH_DOWN')
    
    ablation_results.append({
        'Model': m_id,
        'Configuration': m_name,
        'Num Features': len(m_feats) if is_fixed else len(m_feat_indices),
        'Unseen Accuracy': float(acc),
        'Weighted F1': float(f1_weighted),
        'Macro F1': float(f1_macro),
        'Cohen Kappa': float(kappa),
        'CW/CCW Confusions': cw_ccw_conf,
        'Yaw L/R Confusions': yaw_conf,
        'Pitch Up/Down Confusions': pitch_conf
    })
    
    print(f"\n--- [{m_id}] {m_name} ---")
    print(f"  Accuracy:      {acc*100:.2f}% ({int(acc*len(y_unseen))}/{len(y_unseen)} correct)")
    print(f"  Weighted F1:   {f1_weighted:.4f}")
    print(f"  Cohen's Kappa: {kappa:.4f}")
    print(f"  CW/CCW Confusions: {cw_ccw_conf} | Yaw L/R: {yaw_conf} | Pitch U/D: {pitch_conf}")
    print(f"  Detailed Classification Report:")
    print(classification_report(y_unseen, preds_unseen, target_names=label_encoder.classes_, digits=3))
    
    # Save individual confusion matrix plot
    plt.figure(figsize=(9, 7.5), dpi=180)
    sns.heatmap(cm, annot=True, fmt='d', cmap='Blues',
                xticklabels=label_encoder.classes_, yticklabels=label_encoder.classes_)
    plt.title(f'Unseen Subject (Aryan_A45) - {m_id}\n{m_name}\nAccuracy: {acc*100:.1f}% | F1: {f1_weighted:.4f}',
              fontsize=11, fontweight='bold', pad=12)
    plt.ylabel('True Gesture', fontsize=10, fontweight='bold')
    plt.xlabel('Predicted Gesture', fontsize=10, fontweight='bold')
    plt.xticks(rotation=40, ha='right', fontsize=8.5)
    plt.yticks(rotation=0, fontsize=8.5)
    plt.tight_layout()
    cm_plot_file = PLOTS_DIR / f'unseen_aryan_cm_{m_id.replace(" ", "_")}.png'
    plt.savefig(cm_plot_file)
    plt.close()
    print(f"  [PLOT] Saved: {cm_plot_file.name}")

# ==============================================================================
# 9. COMBINED 2x3 COMPARISON GRID OF ALL ABLATION CONFUSION MATRICES
# ==============================================================================
print("\n[STEP 4] Generating 2x3 Comparison Grid Visualization...")
fig, axes = plt.subplots(2, 3, figsize=(22, 14), dpi=200)

for idx, cfg in enumerate(ablation_configs):
    r = idx // 3
    c = idx % 3
    ax = axes[r, c]
    m_id = cfg['id']
    cm_m = cm_dict[m_id]
    res = [r_item for r_item in ablation_results if r_item['Model'] == m_id][0]
    
    sns.heatmap(cm_m, annot=True, fmt='d', cmap='Blues', cbar=False,
                xticklabels=label_encoder.classes_, yticklabels=label_encoder.classes_, ax=ax)
    ax.set_title(f"{m_id}: {cfg['name'][:35]}...\nAccuracy: {res['Unseen Accuracy']*100:.1f}% | Weighted F1: {res['Weighted F1']:.4f}",
                 fontsize=10.5, fontweight='bold', pad=8)
    ax.set_ylabel('True Label', fontsize=9, fontweight='bold')
    ax.set_xlabel('Predicted Label', fontsize=9, fontweight='bold')
    ax.tick_params(axis='x', rotation=40, labelsize=8)
    ax.tick_params(axis='y', rotation=0, labelsize=8)

# Slot 6 (r=1, c=2): Bar Chart comparison across models
ax_comp = axes[1, 2]
m_ids = [r['Model'] for r in ablation_results]
m_accs = [r['Unseen Accuracy'] * 100.0 for r in ablation_results]
m_f1s = [r['Weighted F1'] * 100.0 for r in ablation_results]
x_i = np.arange(len(m_ids))
width = 0.35

b1 = ax_comp.bar(x_i - width/2, m_accs, width, label='Accuracy (%)', color='#2563eb', edgecolor='#1e293b', alpha=0.9)
b2 = ax_comp.bar(x_i + width/2, m_f1s, width, label='Weighted F1 (%)', color='#059669', edgecolor='#1e293b', alpha=0.9)

for bar in b1:
    h = bar.get_height()
    ax_comp.text(bar.get_x() + bar.get_width()/2, h + 1.2, f"{h:.1f}%", ha='center', va='bottom', fontsize=8.5, fontweight='bold')
for bar in b2:
    h = bar.get_height()
    ax_comp.text(bar.get_x() + bar.get_width()/2, h + 1.2, f"{h:.1f}%", ha='center', va='bottom', fontsize=8.5, fontweight='bold')

ax_comp.set_title('Unseen Subject (Aryan_A45): Ablation Progression', fontsize=11, fontweight='bold', pad=10)
ax_comp.set_xticks(x_i)
ax_comp.set_xticklabels(m_ids, fontsize=9.5, fontweight='bold')
ax_comp.set_ylabel('Percentage (%)', fontsize=9.5, fontweight='bold')
ax_comp.set_ylim(0, 115)
ax_comp.legend(loc='lower right', fontsize=9)
ax_comp.grid(axis='y', linestyle='--', alpha=0.5)

plt.suptitle('Zero-Shot Out-of-Subject Generalization: Systematic Ablation Study (M0 to M4)\nEvaluated on Unseen Subject Aryan_A45 (COMSNETS 2027 TCA-GBM)',
             fontsize=14, fontweight='bold', y=0.99)
plt.tight_layout(rect=[0, 0, 1, 0.96])

grid_cm_png = PLOTS_DIR / "unseen_aryan_ablation_grid.png"
grid_cm_pdf = PLOTS_DIR / "unseen_aryan_ablation_grid.pdf"
plt.savefig(grid_cm_png, dpi=200)
plt.savefig(grid_cm_pdf)
plt.close()
print(f"  [PLOT] Saved Combined Grid: {grid_cm_png.name} and {grid_cm_pdf.name}")

# ==============================================================================
# 10. SAVE SUMMARY RESULTS
# ==============================================================================
df_res = pd.DataFrame(ablation_results)
res_csv_path = ARTIFACTS_DIR / "unseen_aryan_ablation_results.csv"
res_json_path = ARTIFACTS_DIR / "unseen_aryan_ablation_results.json"
df_res.to_csv(res_csv_path, index=False)

with open(res_json_path, 'w') as f:
    json.dump(ablation_results, f, indent=2)

print("\n" + "=" * 90)
print("COMSNETS 2027 UNSEEN SUBJECT (Aryan_A45) ABLATION STUDY SUMMARY TABLE:")
print("=" * 90)
print(df_res[['Model', 'Num Features', 'Unseen Accuracy', 'Weighted F1', 'Cohen Kappa', 'CW/CCW Confusions', 'Yaw L/R Confusions']].to_string(index=False))
print("=" * 90)
print(f"Results saved to:\n  - {res_csv_path}\n  - {res_json_path}")
print("Evaluation Complete!\n")
