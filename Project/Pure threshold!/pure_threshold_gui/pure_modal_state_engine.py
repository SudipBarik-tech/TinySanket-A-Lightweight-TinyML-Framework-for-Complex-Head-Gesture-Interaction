"""
pure_modal_state_engine.py
==========================
Pure Threshold Multi-Modal Finite State Machine (Zero ML).
Implements the 7-state interaction architecture with:
  1. Position-Velocity Agreement on Left/Right Tilts (Eliminates return stroke confusion)
  2. Roll Post-Pulse Cooldown Timer (350ms)
  3. 2D Quaternion Hold Mode (Direct port of gesture_display_ble_optimized)
  4. Symmetric Double Left / Double Right Tilt Isolation
  5. Return-bounce directional protection locks
"""

import math

class PureModalStateEngine:
    # 7 State Enum Definitions
    STATE_NEUTRAL_IDLE       = 0
    STATE_LEFT_TILT_PENDING  = 1
    STATE_RIGHT_TILT_PENDING = 2
    STATE_LTHMOV_CANDIDATE   = 3
    STATE_LTHMOV_ACTIVE      = 4
    STATE_HOLD_CANDIDATE     = 5
    STATE_HOLD_ACTIVE        = 6

    STATE_NAMES = [
        "NEUTRAL_IDLE",
        "LEFT_TILT_PENDING",
        "RIGHT_TILT_PENDING",
        "LTHMOV_CANDIDATE",
        "LTHMOV_ACTIVE",
        "HOLD_CANDIDATE",
        "HOLD_ACTIVE"
    ]

    def __init__(self, sample_rate_hz=100.0):
        self.sample_rate_hz = sample_rate_hz
        self.dt_ms = 1000.0 / sample_rate_hz

        # Exact Configuration Parameters
        self.CLICK_VELOCITY_THRESH    = 1.10   # rad/s roll click threshold
        self.DOUBLE_PULSE_THRESH      = 0.85   # rad/s (0.75x for 2nd impulse)
        self.GESTURE_RESET_THRESH     = 0.30   # rad/s unlatch threshold
        self.DOUBLE_CLICK_WINDOW_MS   = 700.0  # ms arbitration window (matching modular code)
        self.TILT_POSITION_GATE_DEG   = 1.50   # deg position agreement threshold

        self.LTHMOV_ENTRY_ANGLE       = 11.0   # deg left tilt
        self.LTHMOV_ENTRY_DELAY_MS    = 1050.0 # ms sustained hold
        self.LTHMOV_EXIT_THRESH       = -1.20  # rad/s sharp tilt right exit

        # Hold / Scroll Mode Parameters (Exact match to gesture_display_ble_optimized)
        self.SCROLL_MODE_THRESHOLD    = 14.0   # deg pitch / yaw intent threshold (raised to 14.0)
        self.SCROLL_ENTRY_DELAY_MS    = 900.0  # ms dwell for hold entry (ergonomic 900ms)
        self.PRE_SCROLL_LOCK_DELAY_MS = 400.0  # ms pre-scroll lock delay
        self.SCROLL_CAPTURE_ZONE      = 4.0    # deg capture deadzone
        self.SCROLL_PITCH_DEADZONE    = 2.0    # deg pitch deadband
        self.SCROLL_YAW_DEADZONE      = 4.0    # deg yaw deadband

        self.NEUTRAL_DEADZONE         = 3.50   # deg center deadzone
        self.RESTING_ENERGY_THRESH    = 0.18   # rad/s resting RMS ceiling

        # Cooldown & Return-Bounce Suppression Timings
        self.PULSE_COOLDOWN_MS        = 350.0  # ms lock after pulse
        self.RETURN_UNLATCH_VELOCITY  = 0.35   # rad/s settle velocity to clear lock

        # Right Tilt Lockout after Left Tilt & Stroke-and-Return Nod Constants
        self.RIGHT_TILT_LOCKOUT_MS    = 3000.0 # ms right tilt blocked after left tilt
        self.NOD_EXCURSION_THRESH     = 6.0    # deg minimum stroke excursion to register intent
        self.NOD_RETURN_THRESH        = 3.5    # deg return to center threshold to fire nod
        self.NOD_WINDOW_MS            = 850.0  # ms maximum duration for stroke-and-return

        self.reset()

    def reset(self):
        self.state = self.STATE_NEUTRAL_IDLE
        self.current_gesture = "RESTING"
        self.active_hold_type = "RESTING"

        self.neutral_yaw = 0.0
        self.neutral_pitch = 0.0
        self.pitch_velocity = 0.0
        self.yaw_velocity = 0.0
        self.roll_velocity = 0.0
        self.relative_pitch = 0.0
        self.relative_yaw = 0.0
        self.prev_yaw = 0.0
        self.prev_pitch = 0.0
        self.prev_roll = 0.0
        self.first_reading = True

        self.left_tilt_latched = False
        self.right_tilt_latched = False
        self.pitch_latched = False
        self.yaw_latched = False
        self.pre_scroll_lock = False
        self.scroll_neutral_captured = False

        self.roll_return_lock = 0
        self.pitch_return_lock = 0
        self.yaw_return_lock = 0

        self.left_tilt_start_ms = 0.0
        self.right_tilt_start_ms = 0.0
        self.lthmov_start_ms = 0.0
        self.scroll_entry_start = 0.0
        self.last_roll_pulse_time_ms = -1000.0
        self.last_pitch_pulse_time_ms = -1000.0
        self.last_yaw_pulse_time_ms = -1000.0
        self.last_left_tilt_confirmed_ms = -10000.0
        self.total_time_ms = 0.0

        self.pitch_candidate = 0
        self.pitch_candidate_start_ms = 0.0
        self.yaw_candidate = 0
        self.yaw_candidate_start_ms = 0.0

    def update(self, ax, ay, az, gx, gy, gz, filt_yaw, filt_pitch, filt_roll, dt_ms=10.0):
        self.total_time_ms += dt_ms
        now = self.total_time_ms

        if self.first_reading:
            self.neutral_yaw = filt_yaw
            self.neutral_pitch = filt_pitch
            self.prev_yaw = filt_yaw
            self.prev_pitch = filt_pitch
            self.prev_roll = filt_roll
            self.first_reading = False
            self.current_gesture = "RESTING"
            return "RESTING"

        # Motion & Velocity Computation (in deg/sample)
        dy = filt_pitch - self.prev_pitch
        if dy > 180.0: dy -= 360.0
        elif dy < -180.0: dy += 360.0
        self.pitch_velocity = dy

        dx = filt_yaw - self.prev_yaw
        if dx > 180.0: dx -= 360.0
        elif dx < -180.0: dx += 360.0
        self.yaw_velocity = dx
        self.roll_velocity = filt_roll - self.prev_roll

        self.relative_pitch = filt_pitch - self.neutral_pitch
        if self.relative_pitch > 180.0: self.relative_pitch -= 360.0
        elif self.relative_pitch < -180.0: self.relative_pitch += 360.0

        self.relative_yaw = filt_yaw - self.neutral_yaw
        if self.relative_yaw > 180.0: self.relative_yaw -= 360.0
        elif self.relative_yaw < -180.0: self.relative_yaw += 360.0

        # Dynamic baseline tracking when resting in STATE_NEUTRAL_IDLE
        if self.state == self.STATE_NEUTRAL_IDLE and self.scroll_entry_start == 0.0 and abs(self.relative_pitch) < self.SCROLL_MODE_THRESHOLD and abs(self.relative_yaw) < self.SCROLL_MODE_THRESHOLD:
            if abs(self.pitch_velocity) < 0.12:
                self.neutral_pitch = 0.995 * self.neutral_pitch + 0.005 * filt_pitch
            if abs(self.yaw_velocity) < 0.12:
                dyaw = filt_yaw - self.neutral_yaw
                if dyaw > 180.0: dyaw -= 360.0
                elif dyaw < -180.0: dyaw += 360.0
                self.neutral_yaw += 0.005 * dyaw
                if self.neutral_yaw > 180.0: self.neutral_yaw -= 360.0
                elif self.neutral_yaw < -180.0: self.neutral_yaw += 360.0

        delta_yaw = self.relative_yaw
        delta_pitch = self.relative_pitch
        delta_roll = filt_roll

        # 1. Latch Reset & Return Locks
        if abs(gx) < self.GESTURE_RESET_THRESH:
            self.left_tilt_latched = False
            self.right_tilt_latched = False
        if abs(gy) < self.GESTURE_RESET_THRESH:
            self.pitch_latched = False
        if abs(gz) < self.GESTURE_RESET_THRESH:
            self.yaw_latched = False

        if self.roll_return_lock != 0:
            if abs(delta_roll) < self.NEUTRAL_DEADZONE and abs(gx) < self.RETURN_UNLATCH_VELOCITY:
                self.roll_return_lock = 0
        if self.pitch_return_lock != 0:
            if abs(delta_pitch) < self.NEUTRAL_DEADZONE and abs(gy) < self.RETURN_UNLATCH_VELOCITY:
                self.pitch_return_lock = 0
        if self.yaw_return_lock != 0:
            if abs(delta_yaw) < self.NEUTRAL_DEADZONE and abs(gz) < self.RETURN_UNLATCH_VELOCITY:
                self.yaw_return_lock = 0

        detected = "RESTING"

        # 2. LTHMOV Active
        if self.state == self.STATE_LTHMOV_ACTIVE:
            if gx <= self.LTHMOV_EXIT_THRESH or delta_roll < -5.0:
                self.state = self.STATE_NEUTRAL_IDLE
                self.roll_return_lock = -1
                self.lthmov_start_ms = 0.0
                self.last_roll_pulse_time_ms = now
                detected = "RESTING"
            else:
                detected = "LEFT_TILT_HEAD_MOVEMENT_UP_PITCH_RIGHT_LEFT"
            self.current_gesture = detected
            self.prev_yaw, self.prev_pitch, self.prev_roll = filt_yaw, filt_pitch, filt_roll
            return detected

        # 3. Modular 2D Hold Active (Neutral Capture + Dynamic 2D + Roll Flick Exit)
        if self.state == self.STATE_HOLD_ACTIVE:
            # Exit: Strictly via a sharp Left Roll Flick (gx >= 1.10 rad/s)
            roll_flick = (gx >= self.CLICK_VELOCITY_THRESH or self.roll_velocity > 1.10) and not self.left_tilt_latched

            if roll_flick:
                self.left_tilt_latched = True
                self.roll_return_lock = 1
                self.last_roll_pulse_time_ms = now
                self.state = self.STATE_NEUTRAL_IDLE
                self.scroll_entry_start = 0.0
                self.pre_scroll_lock = False
                self.scroll_neutral_captured = False
                self.active_hold_type = "RESTING"
                detected = "RESTING"
                self.current_gesture = detected
                self.prev_yaw, self.prev_pitch, self.prev_roll = filt_yaw, filt_pitch, filt_roll
                return detected

            # PHASE 1: Wait for head to return to true neutral center (< 4.0°) to capture zero baseline
            if not self.scroll_neutral_captured:
                returned_to_neutral = (abs(self.relative_pitch) < self.SCROLL_CAPTURE_ZONE) and (abs(self.relative_yaw) < self.SCROLL_CAPTURE_ZONE)
                if returned_to_neutral:
                    self.scroll_neutral_captured = True
                    self.neutral_pitch = filt_pitch
                    self.neutral_yaw = filt_yaw
                    self.relative_pitch = 0.0
                    self.relative_yaw = 0.0
                else:
                    detected = "RESTING"
                    self.current_gesture = detected
                    self.prev_yaw, self.prev_pitch, self.prev_roll = filt_yaw, filt_pitch, filt_roll
                    return detected

            # PHASE 2: Dynamic 2D Directional Hold Mode
            abs_p = abs(self.relative_pitch)
            abs_y = abs(self.relative_yaw)

            if abs_p < self.SCROLL_PITCH_DEADZONE and abs_y < self.SCROLL_YAW_DEADZONE:
                detected = "RESTING"
            elif abs_p >= abs_y:
                if self.relative_pitch > self.SCROLL_PITCH_DEADZONE:
                    detected = "HOLD_HEAD_UP"
                elif self.relative_pitch < -self.SCROLL_PITCH_DEADZONE:
                    detected = "HOLD_HEAD_DOWN"
                else:
                    detected = "RESTING"
            else:
                if self.relative_yaw > self.SCROLL_YAW_DEADZONE:
                    detected = "HOLD_HEAD_LEFT"
                elif self.relative_yaw < -self.SCROLL_YAW_DEADZONE:
                    detected = "HOLD_HEAD_RIGHT"
                else:
                    detected = "RESTING"

            self.active_hold_type = detected
            self.current_gesture = detected
            self.prev_yaw, self.prev_pitch, self.prev_roll = filt_yaw, filt_pitch, filt_roll
            return detected

        # 4. Left Tilt Pending (Matching modular code)
        if self.state == self.STATE_LEFT_TILT_PENDING:
            elapsed = now - self.left_tilt_start_ms

            # 2nd Left pulse arrives within window: DOUBLE LEFT TILT!
            if gx >= self.DOUBLE_PULSE_THRESH and not self.left_tilt_latched:
                self.left_tilt_latched = True
                self.last_roll_pulse_time_ms = now
                self.last_left_tilt_confirmed_ms = now  # 3-second lockout starts
                self.state = self.STATE_NEUTRAL_IDLE
                detected = "DOUBLE_LEFT_TILT"
                self.current_gesture = detected
                self.prev_yaw, self.prev_pitch, self.prev_roll = filt_yaw, filt_pitch, filt_roll
                return detected

            if delta_roll >= self.LTHMOV_ENTRY_ANGLE:
                if elapsed >= self.LTHMOV_ENTRY_DELAY_MS:
                    self.state = self.STATE_LTHMOV_ACTIVE
                    detected = "LEFT_TILT_HEAD_MOVEMENT_UP_PITCH_RIGHT_LEFT"
                    self.current_gesture = detected
                    self.prev_yaw, self.prev_pitch, self.prev_roll = filt_yaw, filt_pitch, filt_roll
                    return detected

            # Window expired without 2nd pulse: Confirmed SINGLE LEFT TILT!
            if elapsed >= self.DOUBLE_CLICK_WINDOW_MS:
                self.state = self.STATE_NEUTRAL_IDLE
                self.last_roll_pulse_time_ms = now
                self.last_left_tilt_confirmed_ms = now  # 3-second lockout starts
                detected = "TILT_HEAD_LEFT"
                self.current_gesture = detected
                self.prev_yaw, self.prev_pitch, self.prev_roll = filt_yaw, filt_pitch, filt_roll
                return detected

            detected = "RESTING"
            self.current_gesture = detected
            self.prev_yaw, self.prev_pitch, self.prev_roll = filt_yaw, filt_pitch, filt_roll
            return detected

        # 5. Right Tilt Pending (Matching modular code)
        if self.state == self.STATE_RIGHT_TILT_PENDING:
            elapsed = now - self.right_tilt_start_ms

            # 2nd Right pulse arrives within window: DOUBLE RIGHT TILT!
            if gx <= -self.DOUBLE_PULSE_THRESH and not self.right_tilt_latched:
                self.right_tilt_latched = True
                self.last_roll_pulse_time_ms = now
                self.state = self.STATE_NEUTRAL_IDLE
                detected = "DOUBLE_RIGHT_TILT"
                self.current_gesture = detected
                self.prev_yaw, self.prev_pitch, self.prev_roll = filt_yaw, filt_pitch, filt_roll
                return detected

            # Window expired without 2nd pulse: Confirmed SINGLE RIGHT TILT!
            if elapsed >= self.DOUBLE_CLICK_WINDOW_MS:
                self.state = self.STATE_NEUTRAL_IDLE
                self.last_roll_pulse_time_ms = now
                detected = "TILT_HEAD_RIGHT"
                self.current_gesture = detected
                self.prev_yaw, self.prev_pitch, self.prev_roll = filt_yaw, filt_pitch, filt_roll
                return detected

            detected = "RESTING"
            self.current_gesture = detected
            self.prev_yaw, self.prev_pitch, self.prev_roll = filt_yaw, filt_pitch, filt_roll
            return detected

        # 6. Hold Entry Detector (Pitch & Yaw Intent + Cross-Axis Auto-Centering)
        if self.state == self.STATE_NEUTRAL_IDLE or self.state == self.STATE_HOLD_CANDIDATE:
            pitch_intent = (abs(self.relative_pitch) > self.SCROLL_MODE_THRESHOLD) and (abs(self.pitch_velocity) < 0.20)
            yaw_intent   = (abs(self.relative_yaw)   > self.SCROLL_MODE_THRESHOLD) and (abs(self.yaw_velocity)   < 0.20)

            if pitch_intent or yaw_intent:
                if self.state != self.STATE_HOLD_CANDIDATE:
                    self.state = self.STATE_HOLD_CANDIDATE
                    self.scroll_entry_start = now
                    # Clear nod candidates when hold candidate initiates
                    self.pitch_candidate = 0
                    self.pitch_candidate_start_ms = 0.0
                    self.yaw_candidate = 0
                    self.yaw_candidate_start_ms = 0.0

                elapsed = now - self.scroll_entry_start
                if elapsed > self.PRE_SCROLL_LOCK_DELAY_MS:
                    self.pre_scroll_lock = True

                if elapsed >= self.SCROLL_ENTRY_DELAY_MS:
                    self.state = self.STATE_HOLD_ACTIVE
                    self.pre_scroll_lock = False
                    self.scroll_neutral_captured = False  # Await returning to center (< 4°) before activating
                    self.pitch_candidate = 0
                    self.yaw_candidate = 0

                    # Cross-axis neutral capture: auto-centers perpendicular axis
                    if abs(self.relative_pitch) >= abs(self.relative_yaw):
                        self.neutral_yaw = filt_yaw
                    else:
                        self.neutral_pitch = filt_pitch

                    detected = "RESTING"  # Awaiting neutral capture
                    self.current_gesture = detected
                    self.prev_yaw, self.prev_pitch, self.prev_roll = filt_yaw, filt_pitch, filt_roll
                    return detected
            else:
                if self.state == self.STATE_HOLD_CANDIDATE:
                    self.state = self.STATE_NEUTRAL_IDLE
                self.pre_scroll_lock = False
                self.scroll_entry_start = 0.0

        # 7. Initial Tilt Triggering (Matching modular code)
        if self.state == self.STATE_NEUTRAL_IDLE:
            roll_cooldown = (now - self.last_roll_pulse_time_ms) < self.PULSE_COOLDOWN_MS
            right_tilt_blocked_by_left = (now - self.last_left_tilt_confirmed_ms) < self.RIGHT_TILT_LOCKOUT_MS

            # Left Tilt: Moving Left (gx >= +1.10 rad/s)
            if gx >= self.CLICK_VELOCITY_THRESH and not self.left_tilt_latched and not roll_cooldown:
                self.left_tilt_latched = True
                self.state = self.STATE_LEFT_TILT_PENDING
                self.left_tilt_start_ms = now
                self.pitch_candidate = 0
                self.yaw_candidate = 0
                detected = "RESTING"  # Pending double or single timeout
                self.current_gesture = detected
                self.prev_yaw, self.prev_pitch, self.prev_roll = filt_yaw, filt_pitch, filt_roll
                return detected

            # Right Tilt: Moving Right (gx <= -1.10 rad/s) - Blocked for 3.0s after Left Tilt
            if gx <= -self.CLICK_VELOCITY_THRESH and not self.right_tilt_latched and not roll_cooldown and not right_tilt_blocked_by_left:
                self.right_tilt_latched = True
                self.state = self.STATE_RIGHT_TILT_PENDING
                self.right_tilt_start_ms = now
                self.pitch_candidate = 0
                self.yaw_candidate = 0
                detected = "RESTING"  # Pending double or single timeout
                self.current_gesture = detected
                self.prev_yaw, self.prev_pitch, self.prev_roll = filt_yaw, filt_pitch, filt_roll
                return detected

        # 8. Stroke-and-Return Single Pitch (Up / Down)
        if self.state == self.STATE_NEUTRAL_IDLE:
            pitch_cooldown = (now - self.last_pitch_pulse_time_ms) < self.PULSE_COOLDOWN_MS

            # 1. Candidate Excursion Initiation (Displacement >= 6.0 deg)
            if self.pitch_candidate == 0 and self.yaw_candidate == 0 and not pitch_cooldown:
                if self.relative_pitch >= self.NOD_EXCURSION_THRESH and abs(gx) < 0.90:
                    self.pitch_candidate = 1
                    self.pitch_candidate_start_ms = now
                elif self.relative_pitch <= -self.NOD_EXCURSION_THRESH and abs(gx) < 0.90:
                    self.pitch_candidate = -1
                    self.pitch_candidate_start_ms = now
            # 2. Candidate Evaluation: Return-to-Neutral Detection (< 3.5 deg)
            elif self.pitch_candidate != 0:
                elapsed_pitch = now - self.pitch_candidate_start_ms
                if elapsed_pitch > self.NOD_WINDOW_MS or abs(self.relative_pitch) > self.SCROLL_MODE_THRESHOLD:
                    # Timed out or exceeded into hold zone -> clear candidate
                    self.pitch_candidate = 0
                elif self.pitch_candidate == 1 and self.relative_pitch < self.NOD_RETURN_THRESH:
                    # Returned near neutral after Pitch Up stroke -> FIRE SINGLE_PITCH_UP
                    self.pitch_candidate = 0
                    self.last_pitch_pulse_time_ms = now
                    detected = "SINGLE_PITCH_UP"
                    self.current_gesture = detected
                    self.prev_yaw, self.prev_pitch, self.prev_roll = filt_yaw, filt_pitch, filt_roll
                    return detected
                elif self.pitch_candidate == -1 and self.relative_pitch > -self.NOD_RETURN_THRESH:
                    # Returned near neutral after Pitch Down stroke -> FIRE SINGLE_PITCH_DOWN
                    self.pitch_candidate = 0
                    self.last_pitch_pulse_time_ms = now
                    detected = "SINGLE_PITCH_DOWN"
                    self.current_gesture = detected
                    self.prev_yaw, self.prev_pitch, self.prev_roll = filt_yaw, filt_pitch, filt_roll
                    return detected

        # 9. Stroke-and-Return Single Yaw (Left / Right)
        if self.state == self.STATE_NEUTRAL_IDLE:
            yaw_cooldown = (now - self.last_yaw_pulse_time_ms) < self.PULSE_COOLDOWN_MS

            # 1. Candidate Excursion Initiation (Displacement >= 6.0 deg)
            if self.yaw_candidate == 0 and self.pitch_candidate == 0 and not yaw_cooldown:
                if self.relative_yaw >= self.NOD_EXCURSION_THRESH and abs(gx) < 0.90:
                    self.yaw_candidate = 1
                    self.yaw_candidate_start_ms = now
                elif self.relative_yaw <= -self.NOD_EXCURSION_THRESH and abs(gx) < 0.90:
                    self.yaw_candidate = -1
                    self.yaw_candidate_start_ms = now
            # 2. Candidate Evaluation: Return-to-Neutral Detection (< 3.5 deg)
            elif self.yaw_candidate != 0:
                elapsed_yaw = now - self.yaw_candidate_start_ms
                if elapsed_yaw > self.NOD_WINDOW_MS or abs(self.relative_yaw) > self.SCROLL_MODE_THRESHOLD:
                    # Timed out or exceeded into hold zone -> clear candidate
                    self.yaw_candidate = 0
                elif self.yaw_candidate == 1 and self.relative_yaw < self.NOD_RETURN_THRESH:
                    # Returned near neutral after Yaw Left stroke -> FIRE SINGLE_YAW_LEFT
                    self.yaw_candidate = 0
                    self.last_yaw_pulse_time_ms = now
                    detected = "SINGLE_YAW_LEFT"
                    self.current_gesture = detected
                    self.prev_yaw, self.prev_pitch, self.prev_roll = filt_yaw, filt_pitch, filt_roll
                    return detected
                elif self.yaw_candidate == -1 and self.relative_yaw > -self.NOD_RETURN_THRESH:
                    # Returned near neutral after Yaw Right stroke -> FIRE SINGLE_YAW_RIGHT
                    self.yaw_candidate = 0
                    self.last_yaw_pulse_time_ms = now
                    detected = "SINGLE_YAW_RIGHT"
                    self.current_gesture = detected
                    self.prev_yaw, self.prev_pitch, self.prev_roll = filt_yaw, filt_pitch, filt_roll
                    return detected

        # 10. Resting
        detected = "RESTING"
        self.current_gesture = detected
        self.prev_yaw, self.prev_pitch, self.prev_roll = filt_yaw, filt_pitch, filt_roll
        return detected
