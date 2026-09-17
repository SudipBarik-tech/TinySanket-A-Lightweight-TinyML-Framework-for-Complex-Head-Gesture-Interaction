"""
imu_kinematics.py
=================
Exact BNO085 Kinematics & Adaptive Filtering Module for HAT Pure Threshold Classifier.
Converts Game Rotation Quaternions (qi, qj, qk, qw) to Euler Angles.
"""

import math

def quat_to_euler(qi, qj, qk, qr):
    """
    Exact Euler conversion:
      - yaw   = atan2(2.0 * (qi * qj + qr * qk), qr * qr + qi * qi - qj * qj - qk * qk) * 180.0 / PI
      - pitch = asin(-2.0 * (qi * qk - qr * qj)) * 180.0 / PI
      - roll  = atan2(2.0 * (qr * qi + qj * qk), qr * qr - qi * qi - qj * qj + qk * qk) * 180.0 / PI
    """
    sin_pitch = -2.0 * (qi * qk - qr * qj)
    sin_pitch = max(-1.0, min(1.0, sin_pitch))

    yaw = math.atan2(2.0 * (qi * qj + qr * qk), qr * qr + qi * qi - qj * qj - qk * qk) * 180.0 / math.pi
    pitch = math.asin(sin_pitch) * 180.0 / math.pi
    roll = math.atan2(2.0 * (qr * qi + qj * qk), qr * qr - qi * qi - qj * qj + qk * qk) * 180.0 / math.pi

    return yaw, pitch, roll

def wrap_angle_delta(delta):
    """Normalizes angle difference into [-180, +180] degrees."""
    if delta > 180.0:
        delta -= 360.0
    elif delta < -180.0:
        delta += 360.0
    return delta

class AdaptiveEMAFilter:
    """
    Adaptive Exponential Moving Average (EMA) smoothing filter:
      alpha(v) = 0.05 + 0.50 * v / (v + 2.0)
    """
    def __init__(self, min_alpha=0.05, max_alpha=0.55):
        self.min_alpha = min_alpha
        self.max_alpha = max_alpha
        self.filtered_yaw = 0.0
        self.filtered_pitch = 0.0
        self.filtered_roll = 0.0
        self.prev_yaw = 0.0
        self.prev_pitch = 0.0
        self.prev_roll = 0.0
        self.first_reading = True

    def reset(self):
        self.first_reading = True
        self.filtered_yaw = 0.0
        self.filtered_pitch = 0.0
        self.filtered_roll = 0.0
        self.prev_yaw = 0.0
        self.prev_pitch = 0.0
        self.prev_roll = 0.0

    def update(self, yaw, pitch, roll):
        if self.first_reading:
            self.filtered_yaw = yaw
            self.filtered_pitch = pitch
            self.filtered_roll = roll
            self.prev_yaw = yaw
            self.prev_pitch = pitch
            self.prev_roll = roll
            self.first_reading = False
            return self.filtered_yaw, self.filtered_pitch, self.filtered_roll, 0.0, 0.0, 0.0

        raw_dx = wrap_angle_delta(yaw - self.prev_yaw)
        raw_dy = wrap_angle_delta(pitch - self.prev_pitch)
        raw_dr = roll - self.prev_roll

        velocity = math.sqrt(raw_dx * raw_dx + raw_dy * raw_dy + raw_dr * raw_dr)

        alpha = self.min_alpha + (0.50 * velocity / (velocity + 2.0))
        alpha = max(self.min_alpha, min(self.max_alpha, alpha))

        # Circular angle-aware EMA to eliminate boundary collapse across +/-180 deg
        yaw_diff = wrap_angle_delta(yaw - self.filtered_yaw)
        self.filtered_yaw = wrap_angle_delta(self.filtered_yaw + alpha * yaw_diff)

        pitch_diff = wrap_angle_delta(pitch - self.filtered_pitch)
        self.filtered_pitch = wrap_angle_delta(self.filtered_pitch + alpha * pitch_diff)

        self.filtered_roll = alpha * roll + (1.0 - alpha) * self.filtered_roll

        delta_x = wrap_angle_delta(self.filtered_yaw - self.prev_yaw)
        delta_y = wrap_angle_delta(self.filtered_pitch - self.prev_pitch)
        delta_r = self.filtered_roll - self.prev_roll

        self.prev_yaw = self.filtered_yaw
        self.prev_pitch = self.filtered_pitch
        self.prev_roll = self.filtered_roll

        return self.filtered_yaw, self.filtered_pitch, self.filtered_roll, delta_x, delta_y, delta_r
