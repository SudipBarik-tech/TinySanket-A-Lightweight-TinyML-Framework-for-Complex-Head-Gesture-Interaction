"""
================================================================================
HAT PURE THRESHOLD GESTURE CLASSIFIER - REAL-TIME DASHBOARD GUI
================================================================================
Features:
  1. Live USB Serial CDC Stream (Full Waveform Oscilloscope: Euler & Gyro)
  2. Wireless Bluetooth BLE Connection (Bleak Async Scanner & Event Subscriber)
  3. CSV Dataset Playback & Batch Classifier (Instantly classifies loaded files)
  4. Real-time 15-Gesture Dynamic Glowing Banner (with Symmetric Double Right Tilt)
  5. 7-State Finite State Machine Indicator (Neutral, Left/Right Pending, LTHMOV, Hold)
  6. Live Event History Table & Session CSV Recording
================================================================================
"""

import os
import sys
import time
import math
import glob
import threading
import queue
import asyncio
import tkinter as tk
from tkinter import ttk, filedialog, messagebox
from collections import deque
from pathlib import Path

# Serial support
try:
    import serial
    import serial.tools.list_ports
    SERIAL_AVAILABLE = True
except ImportError:
    SERIAL_AVAILABLE = False

# BLE support via Bleak
try:
    import bleak
    from bleak import BleakScanner, BleakClient
    BLE_AVAILABLE = True
except ImportError:
    BLE_AVAILABLE = False

# Local Self-Contained Imports
CURRENT_DIR = Path(__file__).resolve().parent
if str(CURRENT_DIR) not in sys.path:
    sys.path.insert(0, str(CURRENT_DIR))

from imu_kinematics import quat_to_euler, AdaptiveEMAFilter
from pure_modal_state_engine import PureModalStateEngine
from threshold_classifier import ThresholdClassifier

# BLE UUIDs
BLE_SERVICE_UUID        = "12345678-1234-1234-1234-123456789012"
BLE_CHARACTERISTIC_UUID = "12345678-1234-1234-1234-123456789013"

# Theme Colors
BG_DARK      = "#0f172a"
CARD_BG      = "#1e293b"
CARD_BORDER  = "#334155"
TEXT_WHITE   = "#f8fafc"
TEXT_MUTED   = "#94a3b8"
ACCENT_CYAN  = "#06b6d4"
ACCENT_AMBER = "#f59e0b"
ACCENT_GREEN = "#10b981"
ACCENT_ROSE  = "#f43f5e"
ACCENT_PURP  = "#a855f7"
ACCENT_BLUE  = "#3b82f6"

GESTURE_COLORS = {
    "RESTING": ("#065f46", "#34d399"),
    "SINGLE_PITCH_UP": ("#78350f", "#fbbf24"),
    "SINGLE_PITCH_DOWN": ("#78350f", "#fbbf24"),
    "SINGLE_YAW_LEFT": ("#1e3a8a", "#60a5fa"),
    "SINGLE_YAW_RIGHT": ("#1e3a8a", "#60a5fa"),
    "TILT_HEAD_LEFT": ("#831843", "#f472b6"),
    "TILT_HEAD_RIGHT": ("#831843", "#f472b6"),
    "DOUBLE_LEFT_TILT": ("#881337", "#fb7185"),
    "DOUBLE_RIGHT_TILT": ("#9a3412", "#fdba74"),
    "HOLD_HEAD_UP": ("#0c4a6e", "#38bdf8"),
    "HOLD_HEAD_DOWN": ("#0c4a6e", "#38bdf8"),
    "HOLD_HEAD_LEFT": ("#0c4a6e", "#38bdf8"),
    "HOLD_HEAD_RIGHT": ("#0c4a6e", "#38bdf8"),
    # "LEFT_RIGHT_UP_DOWN_COMBO": ("#134e4a", "#2dd4bf"),
    "LEFT_TILT_HEAD_MOVEMENT_UP_PITCH_RIGHT_LEFT": ("#581c87", "#c084fc")
}

class TelemetryPacket:
    def __init__(self, timestamp=0, ax=0, ay=0, az=9.8, gx=0, gy=0, gz=0, yaw=0, pitch=0, roll=0, state="NEUTRAL_IDLE", gesture="RESTING"):
        self.timestamp = timestamp
        self.ax, self.ay, self.az = ax, ay, az
        self.gx, self.gy, self.gz = gx, gy, gz
        self.yaw, self.pitch, self.roll = yaw, pitch, roll
        self.state = state
        self.gesture = gesture

class PureClassifierGUI(tk.Tk):
    def __init__(self):
        super().__init__()
        self.title("HAT Pure Threshold Gesture Classifier - Real-Time Dashboard")
        self.geometry("1300x840")
        self.minsize(1050, 720)
        self.configure(bg=BG_DARK)

        # Connection Mode
        self.conn_mode = tk.StringVar(value="SERIAL")

        # Serial Communication
        self.ser = None
        self.serial_thread = None
        self.serial_running = False
        self.data_queue = queue.Queue(maxsize=2000)

        # BLE Communication
        self.ble_client = None
        self.ble_loop = None
        self.ble_thread = None
        self.ble_running = False
        self.ble_devices_dict = {}

        # Simulation / File Playback
        self.sim_thread = None
        self.simulating = False
        self.batch_classifier = ThresholdClassifier()

        # Session Recording
        self.recording = False
        self.record_file = None
        self.record_samples = 0

        # Ring Buffers for Live Waveforms (200 samples = 2.0s at 100Hz)
        self.buffer_len = 200
        self.buf_roll  = deque([0.0]*self.buffer_len, maxlen=self.buffer_len)
        self.buf_pitch = deque([0.0]*self.buffer_len, maxlen=self.buffer_len)
        self.buf_yaw   = deque([0.0]*self.buffer_len, maxlen=self.buffer_len)
        self.buf_gx    = deque([0.0]*self.buffer_len, maxlen=self.buffer_len)
        self.buf_gy    = deque([0.0]*self.buffer_len, maxlen=self.buffer_len)
        self.buf_gz    = deque([0.0]*self.buffer_len, maxlen=self.buffer_len)

        # Local Engine for Simulation
        self.fsm = PureModalStateEngine(sample_rate_hz=100.0)
        self.filter = AdaptiveEMAFilter()

        self.last_gesture = "RESTING"
        self.last_logged_gesture = "RESTING"
        self.held_gesture = "RESTING"
        self.gesture_hold_until = 0.0
        self.total_packets_received = 0

        self._build_ui()
        self._refresh_com_ports()

        # Force initial waveform background rendering
        self.after(50, self._draw_waveforms)

        # Start GUI Update Loop (50 Hz / 20ms)
        self.after(20, self._update_gui)

    def _build_ui(self):
        # 1. Top Header & Connection Bar
        top_bar = tk.Frame(self, bg=CARD_BG, height=65, relief="flat", bd=0)
        top_bar.pack(side="top", fill="x", padx=12, pady=(10, 6))

        title_frame = tk.Frame(top_bar, bg=CARD_BG)
        title_frame.pack(side="left", padx=(15, 10), pady=8)
        tk.Label(title_frame, text="HAT PURE CLASSIFIER", font=("Segoe UI", 15, "bold"), fg=TEXT_WHITE, bg=CARD_BG).pack(anchor="w")
        self.lbl_conn_status = tk.Label(title_frame, text="● Disconnected", font=("Segoe UI", 9, "bold"), fg="#94a3b8", bg=CARD_BG)
        self.lbl_conn_status.pack(anchor="w")

        # Connection Mode Radio Buttons
        mode_frame = tk.Frame(top_bar, bg=CARD_BG)
        mode_frame.pack(side="left", padx=10)
        tk.Radiobutton(mode_frame, text="🔌 USB Serial", variable=self.conn_mode, value="SERIAL",
                       font=("Segoe UI", 9, "bold"), fg=TEXT_WHITE, bg=CARD_BG, selectcolor=BG_DARK,
                       activebackground=CARD_BG, activeforeground=TEXT_WHITE,
                       command=self._on_mode_change).pack(anchor="w")
        tk.Radiobutton(mode_frame, text="📶 Bluetooth BLE", variable=self.conn_mode, value="BLE",
                       font=("Segoe UI", 9, "bold"), fg=TEXT_WHITE, bg=CARD_BG, selectcolor=BG_DARK,
                       activebackground=CARD_BG, activeforeground=TEXT_WHITE,
                       command=self._on_mode_change).pack(anchor="w")

        # Serial Frame Controls
        self.frame_serial = tk.Frame(top_bar, bg=CARD_BG)
        self.frame_serial.pack(side="left", padx=5)

        tk.Label(self.frame_serial, text="Port:", font=("Segoe UI", 9, "bold"), fg=TEXT_MUTED, bg=CARD_BG).pack(side="left", padx=(5, 2))
        self.port_combo = ttk.Combobox(self.frame_serial, width=10, state="readonly", font=("Segoe UI", 9))
        self.port_combo.pack(side="left", padx=2)

        tk.Label(self.frame_serial, text="Baud:", font=("Segoe UI", 9, "bold"), fg=TEXT_MUTED, bg=CARD_BG).pack(side="left", padx=(5, 2))
        self.baud_combo = ttk.Combobox(self.frame_serial, width=8, state="readonly", font=("Segoe UI", 9), values=["115200", "921600"])
        self.baud_combo.set("115200")
        self.baud_combo.pack(side="left", padx=2)

        self.btn_serial_connect = tk.Button(self.frame_serial, text="Connect USB", font=("Segoe UI", 9, "bold"), bg="#059669", fg=TEXT_WHITE,
                                            activebackground="#10b981", activeforeground=TEXT_WHITE, relief="flat", padx=10, pady=3,
                                            command=self._toggle_serial_connection)
        self.btn_serial_connect.pack(side="left", padx=5)

        btn_refresh = tk.Button(self.frame_serial, text="⟳", font=("Segoe UI", 9, "bold"), bg=CARD_BORDER, fg=TEXT_WHITE, relief="flat", padx=6, pady=3,
                                command=self._refresh_com_ports)
        btn_refresh.pack(side="left", padx=2)

        # BLE Frame Controls
        self.frame_ble = tk.Frame(top_bar, bg=CARD_BG)

        tk.Label(self.frame_ble, text="BLE Device:", font=("Segoe UI", 9, "bold"), fg=TEXT_MUTED, bg=CARD_BG).pack(side="left", padx=(5, 2))
        self.ble_combo = ttk.Combobox(self.frame_ble, width=22, state="readonly", font=("Segoe UI", 9))
        self.ble_combo.pack(side="left", padx=2)

        self.btn_ble_scan = tk.Button(self.frame_ble, text="🔍 Scan BLE", font=("Segoe UI", 9), bg=CARD_BORDER, fg=TEXT_WHITE, relief="flat", padx=8, pady=3,
                                      command=self._scan_ble_devices)
        self.btn_ble_scan.pack(side="left", padx=4)

        self.btn_ble_connect = tk.Button(self.frame_ble, text="Connect BLE", font=("Segoe UI", 9, "bold"), bg="#2563eb", fg=TEXT_WHITE,
                                         activebackground="#3b82f6", activeforeground=TEXT_WHITE, relief="flat", padx=10, pady=3,
                                         command=self._toggle_ble_connection)
        self.btn_ble_connect.pack(side="left", padx=5)

        # CSV Playback & Zero Baseline Controls
        self.btn_sim = tk.Button(top_bar, text="📂 Load CSV", font=("Segoe UI", 9, "bold"), bg="#0284c7", fg=TEXT_WHITE, relief="flat", padx=10, pady=3,
                                 command=self._load_sim_csv)
        self.btn_sim.pack(side="left", padx=8)

        btn_reset = tk.Button(top_bar, text="⌂ Zero Baseline", font=("Segoe UI", 9), bg=CARD_BORDER, fg=TEXT_WHITE, relief="flat", padx=8, pady=3,
                              command=self._send_reset_cmd)
        btn_reset.pack(side="left", padx=4)

        # Record Session Button
        self.btn_record = tk.Button(top_bar, text="● Start Recording", font=("Segoe UI", 9, "bold"), bg="#be123c", fg=TEXT_WHITE, relief="flat", padx=10, pady=3,
                                    command=self._toggle_recording)
        self.btn_record.pack(side="right", padx=15)

        # File Playback Info Banner
        self.lbl_file_info = tk.Label(top_bar, text="", font=("Segoe UI", 9, "bold"), fg="#38bdf8", bg=CARD_BG)
        self.lbl_file_info.pack(side="right", padx=10)

        # 2. Main Content Grid
        content = tk.Frame(self, bg=BG_DARK)
        content.pack(fill="both", expand=True, padx=12, pady=6)

        # Left Column: Gesture Banner, Modal Card, Event Log
        left_panel = tk.Frame(content, bg=BG_DARK, width=460)
        left_panel.pack(side="left", fill="both", padx=(0, 6), expand=False)

        # --- Active Gesture Glow Card ---
        self.card_gesture = tk.Frame(left_panel, bg="#065f46", bd=2, relief="solid")
        self.card_gesture.pack(fill="x", pady=(0, 8))

        tk.Label(self.card_gesture, text="DETECTED GESTURE EVENT", font=("Segoe UI", 9, "bold"), fg="#a7f3d0", bg="#065f46").pack(anchor="w", padx=15, pady=(10, 0))
        self.lbl_gesture = tk.Label(self.card_gesture, text="RESTING", font=("Segoe UI", 18, "bold"), fg="#34d399", bg="#065f46")
        self.lbl_gesture.pack(anchor="w", padx=15, pady=(2, 8))

        # --- Active Interaction State Card ---
        card_state = tk.Frame(left_panel, bg=CARD_BG, bd=1, relief="solid", highlightbackground=CARD_BORDER)
        card_state.pack(fill="x", pady=(0, 8))

        tk.Label(card_state, text="INTERACTION STATE MACHINE", font=("Segoe UI", 9, "bold"), fg=TEXT_MUTED, bg=CARD_BG).pack(anchor="w", padx=15, pady=(10, 0))
        self.lbl_state = tk.Label(card_state, text="● NEUTRAL IDLE", font=("Segoe UI", 13, "bold"), fg=ACCENT_CYAN, bg=CARD_BG)
        self.lbl_state.pack(anchor="w", padx=15, pady=(2, 4))

        self.lbl_state_hint = tk.Label(card_state, text="Standard operation. All gestures active.", font=("Segoe UI", 8), fg=TEXT_MUTED, bg=CARD_BG)
        self.lbl_state_hint.pack(anchor="w", padx=15, pady=(0, 10))

        # --- Numerical Telemetry Bar ---
        card_telemetry = tk.Frame(left_panel, bg=CARD_BG, bd=1, relief="solid", highlightbackground=CARD_BORDER)
        card_telemetry.pack(fill="x", pady=(0, 8))

        tk.Label(card_telemetry, text="LIVE KINEMATIC ANGLES & RATES", font=("Segoe UI", 9, "bold"), fg=TEXT_MUTED, bg=CARD_BG).pack(anchor="w", padx=15, pady=(8, 4))

        grid_telem = tk.Frame(card_telemetry, bg=CARD_BG)
        grid_telem.pack(fill="x", padx=15, pady=(0, 8))

        self.lbl_num_roll  = tk.Label(grid_telem, text="Roll: +0.0°", font=("Consolas", 10, "bold"), fg=ACCENT_CYAN, bg=CARD_BG)
        self.lbl_num_roll.grid(row=0, column=0, sticky="w", padx=(0, 15))
        self.lbl_num_pitch = tk.Label(grid_telem, text="Pitch: +0.0°", font=("Consolas", 10, "bold"), fg=ACCENT_AMBER, bg=CARD_BG)
        self.lbl_num_pitch.grid(row=0, column=1, sticky="w", padx=(0, 15))
        self.lbl_num_yaw   = tk.Label(grid_telem, text="Yaw: +0.0°", font=("Consolas", 10, "bold"), fg=ACCENT_GREEN, bg=CARD_BG)
        self.lbl_num_yaw.grid(row=0, column=2, sticky="w")

        self.lbl_num_gx = tk.Label(grid_telem, text="gx: +0.00", font=("Consolas", 9), fg=TEXT_MUTED, bg=CARD_BG)
        self.lbl_num_gx.grid(row=1, column=0, sticky="w", pady=(4, 0))
        self.lbl_num_gy = tk.Label(grid_telem, text="gy: +0.00", font=("Consolas", 9), fg=TEXT_MUTED, bg=CARD_BG)
        self.lbl_num_gy.grid(row=1, column=1, sticky="w", pady=(4, 0))
        self.lbl_num_gz = tk.Label(grid_telem, text="gz: +0.00", font=("Consolas", 9), fg=TEXT_MUTED, bg=CARD_BG)
        self.lbl_num_gz.grid(row=1, column=2, sticky="w", pady=(4, 0))

        # --- Event Log Table ---
        card_log = tk.Frame(left_panel, bg=CARD_BG, bd=1, relief="solid", highlightbackground=CARD_BORDER)
        card_log.pack(fill="both", expand=True)

        tk.Label(card_log, text="GESTURE TRIGGER EVENT HISTORY", font=("Segoe UI", 9, "bold"), fg=TEXT_MUTED, bg=CARD_BG).pack(anchor="w", padx=15, pady=(8, 4))

        log_scroll = ttk.Scrollbar(card_log)
        log_scroll.pack(side="right", fill="y", padx=(0, 8), pady=(0, 8))

        self.tree_log = ttk.Treeview(card_log, columns=("Time", "Gesture", "State"), show="headings", height=10, yscrollcommand=log_scroll.set)
        self.tree_log.heading("Time", text="Time")
        self.tree_log.heading("Gesture", text="Detected Gesture")
        self.tree_log.heading("State", text="FSM State")
        self.tree_log.column("Time", width=65, anchor="center")
        self.tree_log.column("Gesture", width=240, anchor="w")
        self.tree_log.column("State", width=120, anchor="center")
        self.tree_log.pack(fill="both", expand=True, padx=(8, 0), pady=(0, 8))
        log_scroll.config(command=self.tree_log.yview)

        # Right Column: Live Oscilloscope Waveforms
        right_panel = tk.Frame(content, bg=BG_DARK)
        right_panel.pack(side="right", fill="both", expand=True, padx=(6, 0))

        # --- Active File & Source Status Banner Card ---
        self.card_source_info = tk.Frame(right_panel, bg=CARD_BG, bd=1, relief="solid", highlightbackground=CARD_BORDER)
        self.card_source_info.pack(fill="x", pady=(0, 6))

        h_info = tk.Frame(self.card_source_info, bg=CARD_BG)
        h_info.pack(fill="x", padx=12, pady=6)

        self.lbl_file_title = tk.Label(h_info, text="STREAM SOURCE: LIVE SENSORS", font=("Segoe UI", 9, "bold"), fg=ACCENT_CYAN, bg=CARD_BG)
        self.lbl_file_title.pack(side="left")

        self.lbl_file_details = tk.Label(h_info, text="Ready for USB/BLE Live Telemetry or CSV File Playback", font=("Segoe UI", 9), fg=TEXT_MUTED, bg=CARD_BG)
        self.lbl_file_details.pack(side="right")

        # --- Canvas 1: Euler Displacements ---
        card_wave1 = tk.Frame(right_panel, bg=CARD_BG, bd=1, relief="solid", highlightbackground=CARD_BORDER)
        card_wave1.pack(fill="both", expand=True, pady=(0, 6))

        h1 = tk.Frame(card_wave1, bg=CARD_BG)
        h1.pack(fill="x", padx=12, pady=(6, 2))
        tk.Label(h1, text="EULER ANGLE DISPLACEMENTS (°)", font=("Segoe UI", 9, "bold"), fg=TEXT_WHITE, bg=CARD_BG).pack(side="left")
        tk.Label(h1, text="■ Roll (X)", font=("Segoe UI", 8, "bold"), fg=ACCENT_CYAN, bg=CARD_BG).pack(side="right", padx=6)
        tk.Label(h1, text="■ Pitch (Y)", font=("Segoe UI", 8, "bold"), fg=ACCENT_AMBER, bg=CARD_BG).pack(side="right", padx=6)
        tk.Label(h1, text="■ Yaw (Z)", font=("Segoe UI", 8, "bold"), fg=ACCENT_GREEN, bg=CARD_BG).pack(side="right", padx=6)

        self.canvas_euler = tk.Canvas(card_wave1, bg="#0b1120", highlightthickness=0)
        self.canvas_euler.pack(fill="both", expand=True, padx=8, pady=(0, 8))

        # --- Canvas 2: Gyroscope Angular Velocities ---
        card_wave2 = tk.Frame(right_panel, bg=CARD_BG, bd=1, relief="solid", highlightbackground=CARD_BORDER)
        card_wave2.pack(fill="both", expand=True, pady=(6, 0))

        h2 = tk.Frame(card_wave2, bg=CARD_BG)
        h2.pack(fill="x", padx=12, pady=(6, 2))
        tk.Label(h2, text="ANGULAR VELOCITIES (rad/s)", font=("Segoe UI", 9, "bold"), fg=TEXT_WHITE, bg=CARD_BG).pack(side="left")
        tk.Label(h2, text="Trigger Thresh: ±1.10 rad/s", font=("Segoe UI", 8), fg=TEXT_MUTED, bg=CARD_BG).pack(side="left", padx=12)
        tk.Label(h2, text="■ gx (Roll Rate)", font=("Segoe UI", 8, "bold"), fg="#f43f5e", bg=CARD_BG).pack(side="right", padx=6)
        tk.Label(h2, text="■ gy (Pitch Rate)", font=("Segoe UI", 8, "bold"), fg="#fbbf24", bg=CARD_BG).pack(side="right", padx=6)
        tk.Label(h2, text="■ gz (Yaw Rate)", font=("Segoe UI", 8, "bold"), fg="#c084fc", bg=CARD_BG).pack(side="right", padx=6)

        self.canvas_gyro = tk.Canvas(card_wave2, bg="#0b1120", highlightthickness=0)
        self.canvas_gyro.pack(fill="both", expand=True, padx=8, pady=(0, 8))

    def _on_mode_change(self):
        mode = self.conn_mode.get()
        if mode == "SERIAL":
            self.frame_ble.pack_forget()
            self.frame_serial.pack(side="left", padx=5)
        else:
            self.frame_serial.pack_forget()
            self.frame_ble.pack(side="left", padx=5)
            self._scan_ble_devices()

    def _refresh_com_ports(self):
        if not SERIAL_AVAILABLE:
            self.port_combo['values'] = ["No pyserial"]
            return
        ports = [p.device for p in serial.tools.list_ports.comports()]
        if not ports:
            ports = ["No Ports Found"]
        self.port_combo['values'] = ports
        self.port_combo.current(0)

    def _toggle_serial_connection(self):
        if not self.serial_running:
            port = self.port_combo.get()
            if not port or port == "No Ports Found" or port == "No pyserial":
                messagebox.showwarning("Port Error", "Please select a valid COM port!")
                return
            baud = int(self.baud_combo.get())
            try:
                self.ser = serial.Serial(port, baud, timeout=0.1)
                self.ser.dtr = True
                self.ser.rts = True
                self.serial_running = True
                self.btn_serial_connect.config(text="Disconnect USB", bg="#be123c", activebackground="#e11d48")
                self.lbl_conn_status.config(text=f"● USB Connected ({port})", fg="#10b981")
                self.serial_thread = threading.Thread(target=self._serial_reader_loop, daemon=True)
                self.serial_thread.start()
            except Exception as e:
                messagebox.showerror("Serial Error", f"Failed to open {port}:\n{str(e)}")
        else:
            self.serial_running = False
            if self.ser and self.ser.is_open:
                try: self.ser.close()
                except: pass
            self.btn_serial_connect.config(text="Connect USB", bg="#059669", activebackground="#10b981")
            self.lbl_conn_status.config(text="● Disconnected", fg="#94a3b8")

    def _serial_reader_loop(self):
        while self.serial_running and self.ser and self.ser.is_open:
            try:
                raw_line = self.ser.readline()
                if not raw_line: continue
                line = raw_line.decode('utf-8', errors='ignore').strip()
                if not line: continue
                if line.startswith("$DATA,"):
                    parts = line.split(",")
                    if len(parts) >= 12:
                        pkt = TelemetryPacket(
                            timestamp=int(parts[1]),
                            ax=float(parts[2]), ay=float(parts[3]), az=float(parts[4]),
                            gx=float(parts[5]), gy=float(parts[6]), gz=float(parts[7]),
                            yaw=float(parts[8]), pitch=float(parts[9]), roll=float(parts[10]),
                            state=parts[11],
                            gesture=parts[12] if len(parts) > 12 else "RESTING"
                        )
                        if not self.data_queue.full():
                            self.data_queue.put(pkt)
            except Exception:
                break

    def _scan_ble_devices(self):
        if not BLE_AVAILABLE:
            messagebox.showwarning("BLE Error", "Bleak library not available.")
            return

        def scanner_task():
            self.btn_ble_scan.config(text="Scanning...", state="disabled")
            try:
                loop = asyncio.new_event_loop()
                asyncio.set_event_loop(loop)
                devices = loop.run_until_complete(BleakScanner.discover(timeout=4.0))
                loop.close()

                dev_list = []
                self.ble_devices_dict = {}
                for d in devices:
                    name = d.name if d.name else "Unknown Device"
                    label = f"{name} ({d.address})"
                    dev_list.append(label)
                    self.ble_devices_dict[label] = d.address

                if dev_list:
                    self.ble_combo['values'] = dev_list
                    hat_matches = [l for l in dev_list if "HAT" in l or "Classifier" in l]
                    if hat_matches:
                        self.ble_combo.set(hat_matches[0])
                    else:
                        self.ble_combo.current(0)
                else:
                    self.ble_combo['values'] = ["No BLE Devices Found"]
                    self.ble_combo.current(0)
            except Exception:
                pass
            finally:
                self.btn_ble_scan.config(text="🔍 Scan BLE", state="normal")

        threading.Thread(target=scanner_task, daemon=True).start()

    def _toggle_ble_connection(self):
        if not self.ble_running:
            selected_label = self.ble_combo.get()
            if not selected_label or selected_label not in self.ble_devices_dict:
                messagebox.showwarning("BLE Selection", "Please scan and select a valid BLE device first.")
                return

            ble_address = self.ble_devices_dict[selected_label]
            self.ble_running = True
            self.btn_ble_connect.config(text="Connecting...", bg="#eab308")
            self.lbl_conn_status.config(text="● Connecting BLE...", fg="#eab308")

            self.ble_thread = threading.Thread(target=self._ble_worker_loop, args=(ble_address,), daemon=True)
            self.ble_thread.start()
        else:
            self.ble_running = False
            self.btn_ble_connect.config(text="Connect BLE", bg="#2563eb")
            self.lbl_conn_status.config(text="● Disconnected", fg="#94a3b8")

    def _ble_worker_loop(self, ble_address):
        loop = asyncio.new_event_loop()
        asyncio.set_event_loop(loop)
        self.ble_loop = loop

        def ble_notification_handler(sender, data):
            try:
                msg = data.decode('utf-8', errors='ignore').strip()
                if msg.startswith("GESTURE:"):
                    msg = msg[8:]
                parts = msg.split(",")
                if len(parts) >= 2:
                    state = parts[0]
                    gest = parts[1]
                else:
                    state = "NEUTRAL_IDLE"
                    gest = msg
                if gest.startswith("GESTURE:"):
                    gest = gest[8:]

                pkt = TelemetryPacket(timestamp=int(time.time()*1000), state=state, gesture=gest)
                self.data_queue.put(pkt)
            except Exception:
                pass

        async def run_client():
            try:
                async with BleakClient(ble_address, timeout=10.0) as client:
                    if client.is_connected:
                        self.ble_client = client
                        self.lbl_conn_status.config(text="● BLE Connected (Wireless)", fg="#3b82f6")
                        self.btn_ble_connect.config(text="Disconnect BLE", bg="#be123c")

                        await client.start_notify(BLE_CHARACTERISTIC_UUID, ble_notification_handler)

                        while self.ble_running and client.is_connected:
                            await asyncio.sleep(0.1)

                        await client.stop_notify(BLE_CHARACTERISTIC_UUID)
            except Exception:
                self.lbl_conn_status.config(text="● BLE Connection Failed", fg="#f43f5e")
            finally:
                self.ble_client = None
                self.ble_running = False
                self.btn_ble_connect.config(text="Connect BLE", bg="#2563eb")
                self.lbl_conn_status.config(text="● Disconnected", fg="#94a3b8")

        loop.run_until_complete(run_client())
        loop.close()
        self.ble_loop = None

    def _load_sim_csv(self):
        if self.simulating:
            self.simulating = False
            self.btn_sim.config(text="📂 Load CSV", bg="#0284c7")
            self.lbl_file_details.config(text="Simulation stopped.", fg=TEXT_MUTED)
            return

        file_path = filedialog.askopenfilename(title="Select Recording CSV to Simulate",
                                               filetypes=[("CSV Files", "*.csv"), ("All Files", "*.*")])
        if not file_path: return

        fname = Path(file_path).name

        # 1. Run Whole-File Batch Classification
        pred_label = "PROCESSING..."
        total_samples = 0
        if self.batch_classifier:
            try:
                res = self.batch_classifier.classify_file(file_path)
                pred_label = res.get('predicted_gesture', 'UNKNOWN')
                total_samples = res.get('total_samples', 0)
            except Exception:
                pred_label = "RECOGNIZED"

        # 2. Update File Banners Prominently
        self.lbl_file_title.config(text=f"📂 FILE: {fname}", fg="#38bdf8")
        self.lbl_file_details.config(text=f"Batch Result: {pred_label}  |  Samples: {total_samples}  |  Playing 100Hz...", fg="#34d399")
        self.lbl_file_info.config(text=f"📂 {fname} → {pred_label}", fg="#38bdf8")

        # 3. Immediately Light Up Gesture Glow Card with Recognized Result
        bg_c, fg_c = GESTURE_COLORS.get(pred_label, ("#1e293b", "#f8fafc"))
        self.card_gesture.config(bg=bg_c)
        self.lbl_gesture.config(text=pred_label, fg=fg_c, bg=bg_c)
        for child in self.card_gesture.winfo_children():
            if isinstance(child, tk.Label) and child != self.lbl_gesture:
                child.config(bg=bg_c)

        # 4. Insert Batch Recognition Event into Event History Treeview
        t_now = time.strftime("%H:%M:%S")
        self.tree_log.insert("", 0, values=(t_now, f"📂 {fname} → {pred_label}", "BATCH_RECOGNIZED"))

        # 5. Start Live 100Hz Step-by-Step Playback Simulation
        self.simulating = True
        self.btn_sim.config(text="■ Stop Sim", bg="#e11d48")
        self.sim_thread = threading.Thread(target=self._sim_runner, args=(file_path, pred_label, fname), daemon=True)
        self.sim_thread.start()

    def _sim_runner(self, file_path, pred_label, fname):
        import pandas as pd
        try:
            df = pd.read_csv(file_path, comment='#')
            df.columns = [c.strip().lower() for c in df.columns]
        except Exception as e:
            self.simulating = False
            self.btn_sim.config(text="📂 Load CSV", bg="#0284c7")
            self.lbl_file_details.config(text=f"Failed to read CSV: {str(e)}", fg="#f43f5e")
            return

        self.fsm.reset()
        self.filter.reset()

        baseline_y, baseline_p, baseline_r = 0.0, 0.0, 0.0
        first_pt = True
        total_rows = len(df)

        for i, row in df.iterrows():
            if not self.simulating: break
            ax = float(row.get('ax', 0.0))
            ay = float(row.get('ay', 0.0))
            az = float(row.get('az', 9.8))
            gx = float(row.get('gx', 0.0))
            gy = float(row.get('gy', 0.0))
            gz = float(row.get('gz', 0.0))

            # Extract Euler from quaternions or direct columns
            if 'qi' in row and 'qw' in row and not pd.isna(row.get('qi')) and not pd.isna(row.get('qw')):
                qi = float(row.get('qi', 0.0))
                qj = float(row.get('qj', 0.0))
                qk = float(row.get('qk', 0.0))
                qw = float(row.get('qw', 1.0))
                if abs(qi) > 1e-5 or abs(qj) > 1e-5 or abs(qk) > 1e-5 or abs(qw) > 1e-5:
                    yaw, pitch, roll = quat_to_euler(qi, qj, qk, qw)
                elif 'roll' in row and 'pitch' in row and 'yaw' in row:
                    yaw, pitch, roll = float(row.get('yaw', 0.0)), float(row.get('pitch', 0.0)), float(row.get('roll', 0.0))
                else:
                    yaw, pitch, roll = 0.0, 0.0, 0.0
            elif 'roll' in row and 'pitch' in row and 'yaw' in row:
                yaw, pitch, roll = float(row.get('yaw', 0.0)), float(row.get('pitch', 0.0)), float(row.get('roll', 0.0))
            else:
                yaw, pitch, roll = 0.0, 0.0, 0.0

            fy, fp, fr, dx, dy, dr = self.filter.update(yaw, pitch, roll)

            if first_pt:
                baseline_y, baseline_p, baseline_r = fy, fp, fr
                first_pt = False

            # Compute relative Euler angles for waveform display
            rel_yaw = fy - baseline_y
            if rel_yaw > 180: rel_yaw -= 360
            elif rel_yaw < -180: rel_yaw += 360

            rel_pitch = fp - baseline_p
            if rel_pitch > 180: rel_pitch -= 360
            elif rel_pitch < -180: rel_pitch += 360

            rel_roll = fr - baseline_r

            gest = self.fsm.update(ax, ay, az, gx, gy, gz, fy, fp, fr, dt_ms=10.0)
            state = self.fsm.get_state_name()

            pkt = TelemetryPacket(timestamp=i*10, ax=ax, ay=ay, az=az, gx=gx, gy=gy, gz=gz,
                                  yaw=rel_yaw, pitch=rel_pitch, roll=rel_roll, state=state, gesture=gest)
            self.data_queue.put(pkt)
            time.sleep(0.01) # 100Hz real-time simulation

        self.simulating = False
        self.btn_sim.config(text="📂 Load CSV", bg="#0284c7")
        self.lbl_file_details.config(text=f"Batch Result: {pred_label}  |  Playback Completed ({total_rows}/{total_rows} samples)", fg="#38bdf8")

    def _send_reset_cmd(self):
        if self.ser and self.ser.is_open:
            self.ser.write(b'r\n')
        if hasattr(self, 'ble_client') and self.ble_client and self.ble_client.is_connected:
            try:
                if hasattr(self, 'ble_loop') and self.ble_loop and self.ble_loop.is_running():
                    asyncio.run_coroutine_threadsafe(
                        self.ble_client.write_gatt_char(BLE_CHARACTERISTIC_UUID, b'r'),
                        self.ble_loop
                    )
            except Exception as e:
                print(f"[BLE] Reset error: {e}")
        self.fsm.reset()
        self.filter.reset()
        messagebox.showinfo("Reset", "Calibration baseline zeroed.")

    def _toggle_recording(self):
        if not self.recording:
            t_str = time.strftime("%Y%m%d_%H%M%S")
            fname = f"pure_hat_session_{t_str}.csv"
            out_path = Path.home() / "Downloads" / fname
            try:
                self.record_file = open(out_path, "w")
                self.record_file.write("timestamp_ms,ax,ay,az,gx,gy,gz,yaw,pitch,roll,state,gesture\n")
                self.recording = True
                self.record_samples = 0
                self.btn_record.config(text="■ Stop (0s)", bg="#be123c")
            except Exception as e:
                messagebox.showerror("File Error", f"Could not create file:\n{str(e)}")
        else:
            self.recording = False
            if self.record_file:
                self.record_file.close()
                self.record_file = None
            self.btn_record.config(text="● Start Recording", bg="#be123c")
            messagebox.showinfo("Recording Saved", f"Saved {self.record_samples} samples to Downloads.")

    def _update_gui(self):
        latest_pkt = None
        has_new_data = False
        new_gesture_event = None
        now_time = time.time()

        while not self.data_queue.empty():
            pkt = self.data_queue.get_nowait()
            latest_pkt = pkt
            has_new_data = True
            self.buf_roll.append(pkt.roll)
            self.buf_pitch.append(pkt.pitch)
            self.buf_yaw.append(pkt.yaw)
            self.buf_gx.append(pkt.gx)
            self.buf_gy.append(pkt.gy)
            self.buf_gz.append(pkt.gz)
            self.total_packets_received += 1

            # Check EVERY packet so 10ms transient gestures are NEVER dropped or overwritten
            if pkt.gesture != "RESTING":
                if pkt.gesture != self.last_logged_gesture:
                    t_now = time.strftime("%H:%M:%S")
                    self.tree_log.insert("", 0, values=(t_now, pkt.gesture, pkt.state))
                    if len(self.tree_log.get_children()) > 50:
                        self.tree_log.delete(self.tree_log.get_children()[-1])
                    self.last_logged_gesture = pkt.gesture
                new_gesture_event = pkt.gesture
            else:
                self.last_logged_gesture = "RESTING"

            if self.recording and self.record_file:
                self.record_file.write(f"{pkt.timestamp},{pkt.ax:.2f},{pkt.ay:.2f},{pkt.az:.2f},"
                                       f"{pkt.gx:.3f},{pkt.gy:.3f},{pkt.gz:.3f},"
                                       f"{pkt.yaw:.1f},{pkt.pitch:.1f},{pkt.roll:.1f},"
                                       f"{pkt.state},{pkt.gesture}\n")
                self.record_samples += 1
                if self.record_samples % 100 == 0:
                    self.btn_record.config(text=f"■ Stop ({self.record_samples//100}s)")

        # Update visual gesture hold timer if a new gesture event occurred
        if new_gesture_event:
            self.held_gesture = new_gesture_event
            self.gesture_hold_until = now_time + 0.35  # Hold visual banner for 350ms

        # Determine gesture to display on card (held for at least 350ms)
        if now_time < self.gesture_hold_until:
            display_gest = self.held_gesture
        elif latest_pkt:
            display_gest = latest_pkt.gesture
        else:
            display_gest = "RESTING"

        if display_gest != self.last_gesture:
            bg_c, fg_c = GESTURE_COLORS.get(display_gest, ("#1e293b", "#f8fafc"))
            self.card_gesture.config(bg=bg_c)
            self.lbl_gesture.config(text=display_gest, fg=fg_c, bg=bg_c)
            for child in self.card_gesture.winfo_children():
                if isinstance(child, tk.Label) and child != self.lbl_gesture:
                    child.config(bg=bg_c)

            self.last_gesture = display_gest

        if latest_pkt:
            # Update Telemetry Numbers
            self.lbl_num_roll.config(text=f"Roll: {latest_pkt.roll:+.1f}°")
            self.lbl_num_pitch.config(text=f"Pitch: {latest_pkt.pitch:+.1f}°")
            self.lbl_num_yaw.config(text=f"Yaw: {latest_pkt.yaw:+.1f}°")
            self.lbl_num_gx.config(text=f"gx: {latest_pkt.gx:+.2f}")
            self.lbl_num_gy.config(text=f"gy: {latest_pkt.gy:+.2f}")
            self.lbl_num_gz.config(text=f"gz: {latest_pkt.gz:+.2f}")

            # Update State Machine Badge & Hints
            state = latest_pkt.state
            if state in ("HOLD_ACTIVE", "SCROLL"):
                self.lbl_state.config(text="● HOLD MODE ACTIVE", fg="#06b6d4")
                self.lbl_state_hint.config(text="Hold gesture active. EXIT: Return to Center Neutral Zone.")
            elif state in ("HOLD_CANDIDATE", "SCROLL_PREENTRY"):
                self.lbl_state.config(text="● HOLD CANDIDATE DWELL", fg="#38bdf8")
                self.lbl_state_hint.config(text="Hold posture detected. Dwell to enter Hold Mode...")
            elif state in ("LTHMOV_ACTIVE", "DRAG"):
                self.lbl_state.config(text="● LTHMOV ACTIVE", fg="#c084fc")
                self.lbl_state_hint.config(text="LTHMOV engaged. EXIT: Sharp Tilt Right.")
            elif state in ("LTHMOV_CANDIDATE", "DRAG_CANDIDATE"):
                self.lbl_state.config(text="● LTHMOV CANDIDATE DWELL", fg="#a855f7")
                self.lbl_state_hint.config(text="Sustained left tilt detected. Dwell to enter LTHMOV...")
            elif state in ("LEFT_TILT_PENDING", "CLICK_PENDING"):
                self.lbl_state.config(text="● LEFT TILT PENDING", fg="#fbbf24")
                self.lbl_state_hint.config(text="Left tilt pending. Seeking 2nd left tilt for DOUBLE_LEFT_TILT...")
            elif state in ("RIGHT_TILT_PENDING", "RIGHT_CLICK_PENDING"):
                self.lbl_state.config(text="● RIGHT TILT PENDING", fg="#fdba74")
                self.lbl_state_hint.config(text="Right tilt pending. Seeking 2nd right tilt for DOUBLE_RIGHT_TILT...")
            else:
                self.lbl_state.config(text="● NEUTRAL IDLE", fg="#34d399")
                self.lbl_state_hint.config(text="Neutral resting position. Ready for gestures.")

        if has_new_data or self.total_packets_received == 0:
            self._draw_waveforms()

        self.after(20, self._update_gui)

    def _draw_waveforms(self):
        # Draw Euler Canvas
        cw = self.canvas_euler.winfo_width()
        ch = self.canvas_euler.winfo_height()
        if cw > 20 and ch > 20:
            self.canvas_euler.delete("all")
            mid_y = ch / 2.0
            scale_y = ch / 180.0 # ±90 degrees full scale

            # Gridlines
            self.canvas_euler.create_line(0, mid_y, cw, mid_y, fill="#1e293b", dash=(4, 4))
            self.canvas_euler.create_line(0, mid_y - 45*scale_y, cw, mid_y - 45*scale_y, fill="#1e293b", dash=(2, 6))
            self.canvas_euler.create_line(0, mid_y + 45*scale_y, cw, mid_y + 45*scale_y, fill="#1e293b", dash=(2, 6))
            self.canvas_euler.create_text(30, mid_y - 45*scale_y + 8, text="+45°", fill="#475569", font=("Segoe UI", 7))
            self.canvas_euler.create_text(30, mid_y + 45*scale_y - 8, text="-45°", fill="#475569", font=("Segoe UI", 7))

            dx = cw / (self.buffer_len - 1)
            pts_roll = [(i*dx, mid_y - self.buf_roll[i]*scale_y) for i in range(self.buffer_len)]
            pts_pitch = [(i*dx, mid_y - self.buf_pitch[i]*scale_y) for i in range(self.buffer_len)]
            pts_yaw = [(i*dx, mid_y - self.buf_yaw[i]*scale_y) for i in range(self.buffer_len)]

            if len(pts_roll) > 1:
                self.canvas_euler.create_line(pts_yaw, fill=ACCENT_GREEN, width=1)
                self.canvas_euler.create_line(pts_pitch, fill=ACCENT_AMBER, width=2)
                self.canvas_euler.create_line(pts_roll, fill=ACCENT_CYAN, width=2)

        # Draw Gyro Canvas
        gw = self.canvas_gyro.winfo_width()
        gh = self.canvas_gyro.winfo_height()
        if gw > 20 and gh > 20:
            self.canvas_gyro.delete("all")
            mid_gy = gh / 2.0
            scale_gy = gh / 6.0 # ±3.0 rad/s full scale

            # Threshold Guides (±1.10 rad/s)
            self.canvas_gyro.create_line(0, mid_gy - 1.10*scale_gy, gw, mid_gy - 1.10*scale_gy, fill="#334155", dash=(3, 3))
            self.canvas_gyro.create_line(0, mid_gy + 1.10*scale_gy, gw, mid_gy + 1.10*scale_gy, fill="#334155", dash=(3, 3))
            self.canvas_gyro.create_line(0, mid_gy, gw, mid_gy, fill="#1e293b")
            self.canvas_gyro.create_text(40, mid_gy - 1.10*scale_gy - 6, text="+1.10 rad/s", fill="#64748b", font=("Segoe UI", 7))
            self.canvas_gyro.create_text(40, mid_gy + 1.10*scale_gy + 6, text="-1.10 rad/s", fill="#64748b", font=("Segoe UI", 7))

            dx = gw / (self.buffer_len - 1)
            pts_gx = [(i*dx, mid_gy - self.buf_gx[i]*scale_gy) for i in range(self.buffer_len)]
            pts_gy = [(i*dx, mid_gy - self.buf_gy[i]*scale_gy) for i in range(self.buffer_len)]
            pts_gz = [(i*dx, mid_gy - self.buf_gz[i]*scale_gy) for i in range(self.buffer_len)]

            if len(pts_gx) > 1:
                self.canvas_gyro.create_line(pts_gz, fill="#c084fc", width=1)
                self.canvas_gyro.create_line(pts_gy, fill="#fbbf24", width=1)
                self.canvas_gyro.create_line(pts_gx, fill="#f43f5e", width=2)

if __name__ == "__main__":
    app = PureClassifierGUI()
    app.mainloop()
