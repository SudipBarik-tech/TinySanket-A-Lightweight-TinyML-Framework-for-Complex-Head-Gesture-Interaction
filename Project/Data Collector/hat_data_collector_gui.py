"""
ML GESTURE DATA COLLECTOR GUI  —  v2
======================================
Changes from v1:
  - Subject profile panel: name, age, gender, occupation, disability
  - Gesture catalog: dropdown to pick which gesture to record
  - Recording Mode toggle (top-right): OFF = fill details freely; ON = A/S keys active
  - A/S keys only work when Recording Mode is ON
  - Subject ID embedded in every CSV filename and header row
  - Stale data counter: tracks packets where fresh_flags < 15
  - Packet drop counter: tracks packets silently dropped from queue
  - Post-session validation summary: Hz achieved, stale%, drop count
  - Stats characteristic subscriber: shows firmware quality feed live
  - Idle/Rest baseline recording: special gesture slot in catalog

Keyboard (only when Recording Mode is ON):
  A     — Start recording
  S     — Stop recording
  ESC   — Disconnect

BLE Data Format (firmware v2):
  ax,ay,az,gx,gy,gz,qi,qj,qk,qw,timestamp_ms,fresh_flags
  fresh_flags: 15 = all channels fresh; <15 = at least one channel stale
"""

import tkinter as tk
from tkinter import ttk, messagebox
import asyncio
import threading
import csv
import sys
import time
import re
import webbrowser
import subprocess
from datetime import datetime
from bleak import BleakScanner, BleakClient
import queue
import os

def disconnect_windows_bluetooth():
    """Forces Windows PnP device reset to clear background OS socket locks."""
    if sys.platform.startswith("win"):
        try:
            ps_cmd = 'Get-PnpDevice -FriendlyName "*HAT*" | Disable-PnpDevice -Confirm:$false; Get-PnpDevice -FriendlyName "*HAT*" | Enable-PnpDevice -Confirm:$false'
            subprocess.run(["powershell", "-Command", ps_cmd], capture_output=True, timeout=3)
            time.sleep(0.5)
        except Exception:
            pass

# ============================================================
# BLE UUIDs  (must match firmware exactly)
# ============================================================
SERVICE_UUID  = "12345678-1234-1234-1234-123456789012"
DATA_CHAR_UUID  = "0000181A-0000-1000-8000-00805F9B34FB"
CMD_CHAR_UUID   = "0000181B-0000-1000-8000-00805F9B34FB"
STATS_CHAR_UUID = "0000181C-0000-1000-8000-00805F9B34FB"

# ============================================================
# GESTURE CATALOG
# Add or remove entries freely — the dropdown is built from this list.
# "IDLE_REST" is the mandatory baseline; keep it first.
# ============================================================
GESTURE_CATALOG = [
    "IDLE_REST",           # Mandatory resting/neutral baseline
    "CLOCKWISE_CIRCLE",
    "ANTI_CLOCKWISE_CIRCLE",
    "PITCH_UP",
    "PITCH_DOWN",
    "YAW_LEFT",
    "YAW_RIGHT",
    "RIGHT_TICK",
    "Z_GESTURE",
    "HOLD_HEAD_UP",
    "HOLD_HEAD_DOWN",
    "HOLD_HEAD_RIGHT",
    "HOLD_HEAD_LEFT",
    "TILT_HEAD_LEFT",
    "TILT_HEAD_RIGHT",
    "DOUBLE_LEFT_TILT",
    "DOUBLE_RIGHT_TILT",
    "LEFT_TILT_HEAD_MOVEMENT_UP_PITCH_RIGHT_LEFT",
    "LEFT_RIGHT_UP_DOWN_COMBO",
    "SINGLE_PITCH_UP",
    "SINGLE_PITCH_DOWN",
    "SINGLE_YAW_LEFT",
    "SINGLE_YAW_RIGHT",
]

GENDER_OPTIONS      = ["Male", "Female", "Non-binary", "Prefer not to say"]
DISABILITY_OPTIONS  = [
    "None",
    "Upper limb impairment",
    "Spinal cord injury",
    "Cerebral palsy",
    "Traumatic brain injury",
    "Visual impairment",
    "Hearing impairment",
    "Other",
]


# ============================================================
# COLOUR PALETTE  (HAT project — technical / dark-panel aesthetic)
# ============================================================
C_BG       = "#1a1f2e"   # deep navy — main background
C_PANEL    = "#242b3d"   # panel surface
C_BORDER   = "#2e3a52"   # subtle border
C_ACCENT   = "#00b4d8"   # cyan accent — headers, badges
C_OK       = "#22c55e"   # green — connected / recording OK
C_WARN     = "#f59e0b"   # amber — warnings / stale data
C_ERR      = "#ef4444"   # red — errors / disconnected
C_TEXT     = "#e2e8f0"   # primary text
C_MUTED    = "#7c8db5"   # secondary / label text
C_TOGGLE_ON  = "#22c55e"
C_TOGGLE_OFF = "#475569"


class MLDataCollectorGUI:
    def __init__(self, root):
        self.root = root
        self.root.title("HAT — ML Gesture Data Collector  v2")
        self.root.geometry("1280x860")
        self.root.configure(bg=C_BG)
        self.root.resizable(True, True)

        # ── BLE state ──────────────────────────────────────────
        self.client          = None
        self.ble_thread      = None
        self.ble_loop        = None
        self.connected       = False
        self.selected_device = None

        # ── Recording state ────────────────────────────────────
        self.recording_mode = False   # Master toggle: OFF = form editable; ON = A/S active
        self.recording      = False   # Currently writing to CSV
        self.csv_file       = None
        self.csv_writer     = None
        self.sample_count   = 0
        self.start_time     = None

        # ── Data queue (thread-safe, 2000 packet buffer) ───────
        self.data_queue = queue.Queue(maxsize=2000)

        # ── Performance & quality counters ─────────────────────
        self.last_hz_time    = time.time()
        self.packet_count    = 0
        self.hz              = 0

        # Per-session quality counters (reset at each Start)
        self.session_total    = 0   # Packets received and parsed
        self.session_stale    = 0   # Packets where fresh_flags < 15
        self.session_dropped  = 0   # Packets lost (queue full)

        # ── Save directory ─────────────────────────────────────
        self.save_dir = os.path.join(os.getcwd(), "ml_gesture_data")
        os.makedirs(self.save_dir, exist_ok=True)

        # ── Bind keyboard shortcuts (gated by recording_mode) ──
        self.root.bind("<KeyPress-a>", self._key_start)
        self.root.bind("<KeyPress-A>", self._key_start)
        self.root.bind("<KeyPress-s>", self._key_stop)
        self.root.bind("<KeyPress-S>", self._key_stop)
        self.root.bind("<Escape>",      lambda e: self.disconnect())

        self._build_ui()
        self._process_data_queue()

    # ==========================================================
    # KEY GATE  — only act when recording_mode is ON
    # ==========================================================
    def _key_start(self, event):
        if self.recording_mode:
            self.start_recording()

    def _key_stop(self, event):
        if self.recording_mode:
            self.stop_recording()

    # ==========================================================
    # UI BUILD
    # ==========================================================
    def _build_ui(self):
        # ── Title bar row ──────────────────────────────────────
        title_row = tk.Frame(self.root, bg=C_BG)
        title_row.pack(fill=tk.X, padx=14, pady=(10, 0))

        tk.Label(title_row, text="HAT  ML Gesture Data Collector",
                 font=("Consolas", 15, "bold"), bg=C_BG, fg=C_ACCENT).pack(side=tk.LEFT)

        # Recording Mode toggle — top right
        toggle_frame = tk.Frame(title_row, bg=C_BG)
        toggle_frame.pack(side=tk.RIGHT)
        tk.Label(toggle_frame, text="Recording Mode:", font=("Consolas", 9),
                 bg=C_BG, fg=C_MUTED).pack(side=tk.LEFT, padx=(0, 6))
        self.toggle_btn = tk.Button(
            toggle_frame, text="OFF",
            font=("Consolas", 9, "bold"),
            bg=C_TOGGLE_OFF, fg=C_TEXT, activebackground=C_TOGGLE_ON,
            relief=tk.FLAT, bd=0, padx=12, pady=4, cursor="hand2",
            command=self._toggle_recording_mode
        )
        self.toggle_btn.pack(side=tk.LEFT)

        sep = tk.Frame(self.root, bg=C_BORDER, height=1)
        sep.pack(fill=tk.X, padx=14, pady=8)

        # ── Main body: two columns ─────────────────────────────
        body = tk.Frame(self.root, bg=C_BG)
        body.pack(fill=tk.BOTH, expand=True, padx=14, pady=0)
        body.columnconfigure(0, weight=3)
        body.columnconfigure(1, weight=2)
        body.rowconfigure(0, weight=1)

        left_col  = tk.Frame(body, bg=C_BG)
        right_col = tk.Frame(body, bg=C_BG)
        left_col.grid( row=0, column=0, sticky="nsew", padx=(0, 8))
        right_col.grid(row=0, column=1, sticky="nsew")

        # ── LEFT column sections ───────────────────────────────
        self._build_connection_panel(left_col)
        self._build_subject_panel(left_col)
        self._build_recording_panel(left_col)

        # ── RIGHT column sections ──────────────────────────────
        self._build_quality_panel(right_col)
        self._build_log_panel(right_col)

        # ── Bottom status bar ──────────────────────────────────
        self._build_statusbar()

        # Initial state: lock recording controls
        self._apply_mode_state()

    # ----------------------------------------------------------
    # PANEL: Connection
    # ----------------------------------------------------------
    def _build_connection_panel(self, parent):
        f = self._panel(parent, "CONNECTION")

        row0 = tk.Frame(f, bg=C_PANEL)
        row0.pack(fill=tk.X, pady=(0, 6))

        tk.Label(row0, text="BLE Device:", font=("Consolas", 9),
                 bg=C_PANEL, fg=C_MUTED).pack(side=tk.LEFT)

        self.device_combo = ttk.Combobox(row0, width=36, state="readonly",
                                          font=("Consolas", 9))
        self.device_combo.pack(side=tk.LEFT, padx=6)

        self.scan_btn = self._btn(row0, "Scan", self.scan_devices, side=tk.LEFT)
        self.connect_btn = self._btn(row0, "Connect", self.connect,
                                      side=tk.LEFT, state=tk.DISABLED)
        self.disconnect_btn = self._btn(row0, "Disconnect", self.disconnect,
                                         side=tk.LEFT, state=tk.DISABLED)
        self.gform_btn = self._btn(row0, "📋 Google Form", self.open_google_form,
                                    side=tk.LEFT)

        row1 = tk.Frame(f, bg=C_PANEL)
        row1.pack(fill=tk.X)

        tk.Label(row1, text="Status:", font=("Consolas", 9),
                 bg=C_PANEL, fg=C_MUTED).pack(side=tk.LEFT)
        self.status_label = tk.Label(row1, text="Disconnected",
                                      font=("Consolas", 9, "bold"),
                                      bg=C_PANEL, fg=C_ERR)
        self.status_label.pack(side=tk.LEFT, padx=6)

        self.hz_label = tk.Label(row1, text="0 Hz",
                                  font=("Consolas", 9, "bold"),
                                  bg=C_PANEL, fg=C_MUTED)
        self.hz_label.pack(side=tk.RIGHT)

    # ----------------------------------------------------------
    # PANEL: Subject Profile
    # ----------------------------------------------------------
    def _build_subject_panel(self, parent):
        f = self._panel(parent, "SUBJECT PROFILE  (fill before turning Recording Mode ON)")

        # Grid layout inside panel
        grid = tk.Frame(f, bg=C_PANEL)
        grid.pack(fill=tk.X)
        grid.columnconfigure(1, weight=1)
        grid.columnconfigure(3, weight=1)

        def lbl(text, row, col):
            tk.Label(grid, text=text, font=("Consolas", 9),
                     bg=C_PANEL, fg=C_MUTED).grid(
                row=row, column=col, sticky=tk.W, padx=(0, 6), pady=3)

        def entry(row, col, width=22, default=""):
            e = tk.Entry(grid, width=width, font=("Consolas", 9),
                         bg=C_BORDER, fg=C_TEXT, insertbackground=C_TEXT,
                         relief=tk.FLAT, highlightthickness=1,
                         highlightcolor=C_ACCENT, highlightbackground=C_BORDER)
            e.grid(row=row, column=col, sticky=tk.EW, pady=3, padx=(0, 12))
            if default:
                e.insert(0, default)
            return e

        def combo(row, col, values, width=22):
            c = ttk.Combobox(grid, values=values, state="readonly", width=width,
                              font=("Consolas", 9))
            c.grid(row=row, column=col, sticky=tk.EW, pady=3, padx=(0, 12))
            c.current(0)
            return c

        # Row 0: Name | Age
        lbl("Name:", 0, 0)
        self.e_name = entry(0, 1, default="Subject_01")
        lbl("Age:", 0, 2)
        self.e_age  = entry(0, 3, width=8, default="")

        # Row 1: Gender | Occupation
        lbl("Gender:", 1, 0)
        self.cb_gender     = combo(1, 1, GENDER_OPTIONS)
        lbl("Occupation:", 1, 2)
        self.e_occupation  = entry(1, 3, default="")

        # Row 2: Disability | Remarks
        lbl("Disability:", 2, 0)
        self.cb_disability = combo(2, 1, DISABILITY_OPTIONS, width=22)
        lbl("Remarks:", 2, 2)
        self.e_remarks     = entry(2, 3, default="")

        # Store all subject widgets for enable/disable toggling
        self._subject_widgets = [
            self.e_name, self.e_age, self.e_occupation,
            self.cb_gender, self.cb_disability, self.e_remarks
        ]

    # ----------------------------------------------------------
    # PANEL: Recording Control
    # ----------------------------------------------------------
    def _build_recording_panel(self, parent):
        f = self._panel(parent, "RECORDING CONTROL  (active when Recording Mode is ON)")

        top = tk.Frame(f, bg=C_PANEL)
        top.pack(fill=tk.X, pady=(0, 8))

        tk.Label(top, text="Gesture:", font=("Consolas", 9),
                 bg=C_PANEL, fg=C_MUTED).pack(side=tk.LEFT)
        self.gesture_combo = ttk.Combobox(top, values=GESTURE_CATALOG,
                                           state="readonly", width=28,
                                           font=("Consolas", 9))
        self.gesture_combo.current(0)
        self.gesture_combo.pack(side=tk.LEFT, padx=8)

        self.record_btn = tk.Button(
            top, text="⬤  START  (A)", font=("Consolas", 9, "bold"),
            bg=C_OK, fg="#000", activebackground="#16a34a",
            relief=tk.FLAT, padx=12, pady=4, cursor="hand2",
            command=self.start_recording, state=tk.DISABLED
        )
        self.record_btn.pack(side=tk.LEFT, padx=6)

        self.stop_btn = tk.Button(
            top, text="■  STOP  (S)", font=("Consolas", 9, "bold"),
            bg=C_ERR, fg="#fff", activebackground="#b91c1c",
            relief=tk.FLAT, padx=12, pady=4, cursor="hand2",
            command=self.stop_recording, state=tk.DISABLED
        )
        self.stop_btn.pack(side=tk.LEFT, padx=4)

        mid = tk.Frame(f, bg=C_PANEL)
        mid.pack(fill=tk.X)

        tk.Label(mid, text="File:", font=("Consolas", 9),
                 bg=C_PANEL, fg=C_MUTED).pack(side=tk.LEFT)
        self.filename_label = tk.Label(mid, text="—",
                                        font=("Consolas", 9),
                                        bg=C_PANEL, fg=C_MUTED)
        self.filename_label.pack(side=tk.LEFT, padx=6)

        self.sample_label = tk.Label(mid, text="Samples: 0",
                                      font=("Consolas", 9, "bold"),
                                      bg=C_PANEL, fg=C_TEXT)
        self.sample_label.pack(side=tk.RIGHT, padx=10)

        self.time_label = tk.Label(mid, text="00:00",
                                    font=("Consolas", 12, "bold"),
                                    bg=C_PANEL, fg=C_ACCENT)
        self.time_label.pack(side=tk.RIGHT)

        # Save dir
        bot = tk.Frame(f, bg=C_PANEL)
        bot.pack(fill=tk.X, pady=(8, 0))
        tk.Label(bot, text="Save to:", font=("Consolas", 9),
                 bg=C_PANEL, fg=C_MUTED).pack(side=tk.LEFT)
        self.dir_label = tk.Label(bot, text=self.save_dir,
                                   font=("Consolas", 8), bg=C_PANEL, fg=C_ACCENT)
        self.dir_label.pack(side=tk.LEFT, padx=6)
        self._btn(bot, "Change…", self.change_directory, side=tk.RIGHT)

        self._recording_widgets = [self.gesture_combo]

    # ----------------------------------------------------------
    # PANEL: Quality Monitor (right column)
    # ----------------------------------------------------------
    def _build_quality_panel(self, parent):
        f = self._panel(parent, "LIVE QUALITY MONITOR")

        def row(label):
            r = tk.Frame(f, bg=C_PANEL)
            r.pack(fill=tk.X, pady=2)
            tk.Label(r, text=label, font=("Consolas", 9),
                     bg=C_PANEL, fg=C_MUTED, width=16, anchor=tk.W).pack(side=tk.LEFT)
            val = tk.Label(r, text="—", font=("Consolas", 9, "bold"),
                            bg=C_PANEL, fg=C_TEXT)
            val.pack(side=tk.LEFT)
            return val

        self.qlbl_total   = row("Packets recv:")
        self.qlbl_fresh   = row("Fully fresh:")
        self.qlbl_stale   = row("Stale:")
        self.qlbl_dropped = row("Dropped:")
        self.qlbl_quality = row("Quality %:")
        self.qlbl_fw_feed = row("FW stats:")  # Live from firmware STATS char

    # ----------------------------------------------------------
    # PANEL: Status Log (right column)
    # ----------------------------------------------------------
    def _build_log_panel(self, parent):
        f = self._panel(parent, "LOG", expand=True)
        self.status_text = tk.Text(
            f, wrap=tk.WORD, font=("Consolas", 8),
            bg=C_BG, fg=C_TEXT, insertbackground=C_TEXT,
            relief=tk.FLAT, state=tk.DISABLED
        )
        sb = ttk.Scrollbar(f, command=self.status_text.yview)
        self.status_text.configure(yscrollcommand=sb.set)
        sb.pack(side=tk.RIGHT, fill=tk.Y)
        self.status_text.pack(fill=tk.BOTH, expand=True)
        self._log("HAT ML Gesture Data Collector  v2")
        self._log("=" * 42)
        self._log("Fill subject profile, then toggle Recording Mode ON.")
        self._log("IDLE_REST must be collected for threshold calibration.")

    # ----------------------------------------------------------
    # STATUS BAR
    # ----------------------------------------------------------
    def _build_statusbar(self):
        bar = tk.Frame(self.root, bg=C_BORDER, height=24)
        bar.pack(fill=tk.X, side=tk.BOTTOM)
        self.mode_badge = tk.Label(
            bar, text="  MODE: OFF  ",
            font=("Consolas", 8, "bold"),
            bg=C_TOGGLE_OFF, fg=C_TEXT
        )
        self.mode_badge.pack(side=tk.LEFT)
        tk.Label(bar, text="  ESC = Disconnect   |   A = Start   |   S = Stop  (only when Mode is ON)",
                 font=("Consolas", 8), bg=C_BORDER, fg=C_MUTED).pack(side=tk.LEFT, padx=8)

    # ==========================================================
    # HELPERS
    # ==========================================================
    def _panel(self, parent, title, expand=False):
        outer = tk.LabelFrame(
            parent, text=f"  {title}  ",
            font=("Consolas", 8, "bold"),
            bg=C_PANEL, fg=C_ACCENT,
            bd=1, relief=tk.GROOVE, padx=10, pady=8
        )
        outer.pack(fill=tk.BOTH, expand=expand, pady=(0, 8))
        return outer

    def _btn(self, parent, text, cmd, side=tk.LEFT, state=tk.NORMAL):
        b = tk.Button(
            parent, text=text, command=cmd, state=state,
            font=("Consolas", 8), bg=C_BORDER, fg=C_TEXT,
            activebackground=C_ACCENT, activeforeground="#000",
            relief=tk.FLAT, padx=8, pady=3, cursor="hand2"
        )
        b.pack(side=side, padx=3)
        return b

    def _log(self, message):
        self.status_text.configure(state=tk.NORMAL)
        ts = datetime.now().strftime("%H:%M:%S")
        self.status_text.insert(tk.END, f"[{ts}] {message}\n")
        self.status_text.see(tk.END)
        # Keep log bounded
        lines = int(self.status_text.index("end-1c").split(".")[0])
        if lines > 120:
            self.status_text.delete("1.0", "20.0")
        self.status_text.configure(state=tk.DISABLED)

    # ==========================================================
    # RECORDING MODE TOGGLE
    # ==========================================================
    def _toggle_recording_mode(self):
        if self.recording:
            # Safety: stop active recording before toggling off
            self.stop_recording()

        self.recording_mode = not self.recording_mode
        self._apply_mode_state()
        state = "ON" if self.recording_mode else "OFF"
        self._log(f"Recording Mode set to {state}")

    def _apply_mode_state(self):
        if self.recording_mode:
            # Toggle button
            self.toggle_btn.configure(text=" ON ", bg=C_TOGGLE_ON, fg="#000")
            self.mode_badge.configure(text="  MODE: ON  ", bg=C_TOGGLE_ON, fg="#000")
            # Lock subject form
            for w in self._subject_widgets:
                w.configure(state=tk.DISABLED)
            # Enable gesture picker and record button (if connected)
            self.gesture_combo.configure(state="readonly")
            if self.connected:
                self.record_btn.configure(state=tk.NORMAL)
        else:
            # Toggle button
            self.toggle_btn.configure(text=" OFF ", bg=C_TOGGLE_OFF, fg=C_TEXT)
            self.mode_badge.configure(text="  MODE: OFF  ", bg=C_TOGGLE_OFF, fg=C_TEXT)
            # Unlock subject form
            for w in self._subject_widgets:
                if isinstance(w, ttk.Combobox):
                    w.configure(state="readonly")
                else:
                    w.configure(state=tk.NORMAL)
            # Disable A/S-sensitive buttons
            self.record_btn.configure(state=tk.DISABLED)
            self.stop_btn.configure(state=tk.DISABLED)

    # ==========================================================
    # SUBJECT VALIDATION
    # ==========================================================
    def _validate_subject(self):
        """Return (True, subject_id_string) or (False, error_message)."""
        name = self.e_name.get().strip()
        age  = self.e_age.get().strip()

        if not name:
            return False, "Subject name cannot be empty."
        if not age.isdigit() or not (1 <= int(age) <= 120):
            return False, "Age must be a number between 1 and 120."

        gender     = self.cb_gender.get()
        occupation = self.e_occupation.get().strip() or "Unknown"
        disability = self.cb_disability.get()
        remarks    = self.e_remarks.get().strip() or "None"

        # Build a filesystem-safe subject ID tag embedded in filenames
        safe_name = name.replace(" ", "_")
        subject_id = f"{safe_name}_A{age}"
        subject_meta = {
            "name": name, "age": age, "gender": gender,
            "occupation": occupation, "disability": disability,
            "remarks": remarks, "subject_id": subject_id
        }
        return True, subject_meta

    def open_google_form(self):
        """Open external Google Form in web browser."""
        webbrowser.open("https://forms.gle/8AAJQxsvVfL8abGY9")

    # ==========================================================
    # BLE — Scan
    # ==========================================================
    def scan_devices(self):
        self.scan_btn.configure(state=tk.DISABLED, text="Scanning…")
        self.device_combo.set("")
        self.device_combo["values"] = []

        def run():
            loop = asyncio.new_event_loop()
            asyncio.set_event_loop(loop)
            loop.run_until_complete(self._scan_async())
            loop.close()

        threading.Thread(target=run, daemon=True).start()

    async def _scan_async(self):
        devices = await BleakScanner.discover(timeout=5.0)
        device_list = []
        for d in devices:
            name = d.name if d.name else "Unknown"
            device_list.append(f"{name} ({d.address})")
            if "HAT" in name:
                self.selected_device = d
        self.root.after(0, self._update_device_list, device_list)

    def _update_device_list(self, device_list):
        self.device_combo["values"] = device_list
        if device_list:
            if self.selected_device:
                for idx, item in enumerate(device_list):
                    if self.selected_device.address in item:
                        self.device_combo.current(idx)
                        break
            else:
                self.device_combo.current(0)
            self.connect_btn.configure(state=tk.NORMAL)
        self.scan_btn.configure(state=tk.NORMAL, text="Scan")
        self._log(f"Scan complete. Found {len(device_list)} device(s).")

    # ==========================================================
    # BLE — Connect / Disconnect
    # ==========================================================
    def connect(self):
        selection = self.device_combo.get()
        if not selection:
            messagebox.showwarning("No Device", "Select a device first.")
            return
        address = selection.split("(")[1].rstrip(")")
        self.connect_btn.configure(state=tk.DISABLED, text="Connecting…")
        self._log(f"Connecting to {address}…")

        def run():
            self.ble_loop = asyncio.new_event_loop()
            asyncio.set_event_loop(self.ble_loop)
            self.ble_loop.run_until_complete(self._connect_async(address))

        self.ble_thread = threading.Thread(target=run, daemon=True)
        self.ble_thread.start()

    async def _connect_async(self, address):
        try:
            disconnect_windows_bluetooth()
            self.client = BleakClient(address)
            await self.client.connect()
            self.connected = True
            self.root.after(0, self._on_connected)

            # Subscribe to data stream
            await self.client.start_notify(DATA_CHAR_UUID, self._data_callback)

            # Subscribe to firmware stats (if available — catch silently if not)
            try:
                await self.client.start_notify(STATS_CHAR_UUID, self._stats_callback)
                self.root.after(0, self._log, "Firmware stats feed: subscribed.")
            except Exception:
                self.root.after(0, self._log,
                                "Firmware stats char not found (old firmware). Upgrade .ino.")

            self.root.after(0, self._log, "Connected successfully!")

            while self.connected and self.client.is_connected:
                await asyncio.sleep(0.1)
        except Exception as e:
            self.root.after(0, self._log, f"Connection error: {e}")
            self.root.after(0, self._on_disconnected)

    def _on_connected(self):
        self.status_label.configure(text="Connected", fg=C_OK)
        self.connect_btn.configure(state=tk.DISABLED, text="Connect")
        self.disconnect_btn.configure(state=tk.NORMAL)
        self.scan_btn.configure(state=tk.DISABLED)
        self.device_combo.configure(state=tk.DISABLED)
        # Only enable record button if recording mode is already ON
        if self.recording_mode:
            self.record_btn.configure(state=tk.NORMAL)

    def _on_disconnected(self):
        self.status_label.configure(text="Disconnected", fg=C_ERR)
        self.connect_btn.configure(state=tk.NORMAL, text="Connect")
        self.disconnect_btn.configure(state=tk.DISABLED)
        self.record_btn.configure(state=tk.DISABLED)
        self.stop_btn.configure(state=tk.DISABLED)
        self.scan_btn.configure(state=tk.NORMAL)
        self.device_combo.configure(state="readonly")
        self._log("Disconnected.")

    def disconnect(self):
        if self.recording:
            self.stop_recording()
        self.connected = False
        if self.client and self.ble_loop:
            asyncio.run_coroutine_threadsafe(self.client.disconnect(), self.ble_loop)
        self.root.after(100, self._on_disconnected)

    # ==========================================================
    # BLE — Data callbacks
    # ==========================================================
    def _data_callback(self, sender, data):
        try:
            line = data.decode("utf-8").strip()
            if line:
                try:
                    self.data_queue.put_nowait(line)
                except queue.Full:
                    # Count the drop — even if not recording, track it
                    self.session_dropped += 1
        except Exception:
            pass

    def _stats_callback(self, sender, data):
        """Receive periodic quality stats from firmware STATS characteristic."""
        try:
            msg = data.decode("utf-8").strip()
            # Format: STATS:total,fully_fresh,stale,quality_pct
            if msg.startswith("STATS:"):
                payload = msg[6:]
                parts = payload.split(",")
                if len(parts) == 4:
                    fw_total  = parts[0]
                    fw_fresh  = parts[1]
                    fw_stale  = parts[2]
                    fw_pct    = parts[3]
                    display   = f"T:{fw_total} F:{fw_fresh} S:{fw_stale} Q:{fw_pct}%"
                    self.root.after(0, self.qlbl_fw_feed.configure,
                                    {"text": display, "fg": C_OK if float(fw_pct) >= 95 else C_WARN})
        except Exception:
            pass

    # ==========================================================
    # RECORDING — Start
    # ==========================================================
    def start_recording(self):
        if not self.connected:
            messagebox.showwarning("Not Connected", "Connect to device first.")
            return
        if not self.recording_mode:
            return   # Guard: should not happen due to button state, but be safe
        if self.recording:
            return

        # Validate subject profile (locked but values are readable)
        ok, result = self._validate_subject()
        if not ok:
            messagebox.showwarning("Subject Error", result)
            return

        subject_meta = result
        gesture      = self.gesture_combo.get()

        if not gesture:
            messagebox.showwarning("No Gesture", "Select a gesture from the catalog.")
            return

        # Build filename: GESTURE__SubjectID__count.csv
        subject_id  = subject_meta["subject_id"]
        safe_gesture = gesture.replace(" ", "_")
        count = 1
        while True:
            filename = f"{safe_gesture}__{subject_id}__{count}.csv"
            filepath = os.path.join(self.save_dir, filename)
            if not os.path.exists(filepath):
                break
            count += 1

        try:
            self.csv_file   = open(filepath, "w", newline="")
            self.csv_writer = csv.writer(self.csv_file)

            # Header block: subject metadata as comments, then column names
            self.csv_writer.writerow(["# subject_name", subject_meta["name"]])
            self.csv_writer.writerow(["# subject_age",  subject_meta["age"]])
            self.csv_writer.writerow(["# gender",       subject_meta["gender"]])
            self.csv_writer.writerow(["# occupation",   subject_meta["occupation"]])
            self.csv_writer.writerow(["# disability",   subject_meta["disability"]])
            self.csv_writer.writerow(["# remarks",      subject_meta["remarks"]])
            self.csv_writer.writerow(["# gesture",      gesture])
            self.csv_writer.writerow(["# subject_id",   subject_id])
            self.csv_writer.writerow(["# recorded_at",  datetime.now().isoformat()])
            # Column headers
            self.csv_writer.writerow([
                "timestamp_sys",
                "ax", "ay", "az",
                "gx", "gy", "gz",
                "qi", "qj", "qk", "qw",
                "sensor_ms",
                "fresh_flags"   # 7=all motion fresh (Accel+Gyro+Quat); <7=stale
            ])

            self.recording     = True
            self.sample_count  = 0
            self.start_time    = time.time()

            # Reset per-session quality counters
            self.session_total   = 0
            self.session_stale   = 0
            self.session_dropped = 0

            # UI update
            self.filename_label.configure(text=filename, fg=C_OK)
            self.record_btn.configure(state=tk.DISABLED)
            self.stop_btn.configure(state=tk.NORMAL)
            self._log(f"Recording started → {filename}")
            self._log(f"  Subject: {subject_meta['name']} | Gesture: {gesture}")

        except Exception as e:
            messagebox.showerror("Error", f"Failed to start recording: {e}")
            self._log(f"Recording error: {e}")

    # ==========================================================
    # RECORDING — Stop + Post-session validation summary
    # ==========================================================
    def stop_recording(self):
        if not self.recording:
            return

        self.recording = False

        if self.csv_file:
            self.csv_file.close()
            self.csv_file   = None
            self.csv_writer = None

        elapsed = time.time() - self.start_time if self.start_time else 0

        # Post-session validation summary
        achieved_hz = self.sample_count / elapsed if elapsed > 0 else 0
        stale_pct   = (self.session_stale / self.session_total * 100
                       if self.session_total > 0 else 0)

        self._log("─" * 42)
        self._log(f"Session ended. Results:")
        self._log(f"  Samples saved   : {self.sample_count}")
        self._log(f"  Duration        : {elapsed:.1f}s")
        self._log(f"  Achieved rate   : {achieved_hz:.1f} Hz  (target 100)")
        self._log(f"  Stale packets   : {self.session_stale} / {self.session_total}"
                  f"  ({stale_pct:.1f}%)")
        self._log(f"  Dropped (queue) : {self.session_dropped}")

        # Quality judgement
        if achieved_hz >= 98 and stale_pct <= 5 and self.session_dropped == 0:
            self._log("  ✓ GOOD — data quality acceptable.")
        elif achieved_hz < 90:
            self._log("  ✗ WARN — Hz too low. Check BLE connection.")
        elif stale_pct > 10:
            self._log("  ✗ WARN — high stale rate. Sensor may be lagging.")
        elif self.session_dropped > 10:
            self._log("  ✗ WARN — packets dropped. GUI overloaded?")
        self._log("─" * 42)

        # Reset UI
        self.filename_label.configure(text="—", fg=C_MUTED)
        self.record_btn.configure(state=tk.NORMAL if self.connected else tk.DISABLED)
        self.stop_btn.configure(state=tk.DISABLED)
        self.sample_label.configure(text="Samples: 0")
        self.time_label.configure(text="00:00")

    # ==========================================================
    # DATA PROCESSING LOOP
    # ==========================================================
    def _process_data_queue(self):
        processed = 0
        while processed < 50:
            try:
                line = self.data_queue.get_nowait()
                self._process_data_line(line)
                processed += 1
            except queue.Empty:
                break

        # Update Hz counter (once per second)
        self.packet_count += processed
        now = time.time()
        if now - self.last_hz_time >= 1.0:
            self.hz          = self.packet_count
            self.packet_count = 0
            self.last_hz_time = now
            hz_color = C_OK if self.hz >= 98 else (C_WARN if self.hz >= 90 else C_ERR)
            self.hz_label.configure(text=f"{self.hz} Hz", fg=hz_color)

            # Update quality panel
            if self.recording and self.session_total > 0:
                stale_pct = self.session_stale / self.session_total * 100
                q_pct     = 100 - stale_pct
                self.qlbl_total.configure(text=str(self.session_total))
                self.qlbl_fresh.configure(text=str(self.session_total - self.session_stale))
                self.qlbl_stale.configure(
                    text=f"{self.session_stale}  ({stale_pct:.1f}%)",
                    fg=C_OK if stale_pct <= 5 else C_WARN)
                self.qlbl_dropped.configure(
                    text=str(self.session_dropped),
                    fg=C_OK if self.session_dropped == 0 else C_WARN)
                self.qlbl_quality.configure(
                    text=f"{q_pct:.1f}%",
                    fg=C_OK if q_pct >= 95 else C_WARN)

        self.root.after(10, self._process_data_queue)

    def _process_data_line(self, line):
        try:
            parts = line.split(",")

            # Optimized No-Magnetometer packet: 12 fields (10 motion + sensor_ms + fresh_flags)
            # Legacy packet with mag: 15 fields
            if len(parts) == 12:
                values = [float(x) for x in parts[:10]]
                ax, ay, az = values[0:3]
                gx, gy, gz = values[3:6]
                qi, qj, qk, qw = values[6:10]
                sensor_ms   = float(parts[10])
                fresh_flags = int(float(parts[11]))
            elif len(parts) == 15:
                values = [float(x) for x in parts[:14]]
                ax, ay, az = values[0:3]
                gx, gy, gz = values[3:6]
                qi, qj, qk, qw = values[9:13]
                sensor_ms   = values[13]
                fresh_flags = int(float(parts[14])) & 0x07
            else:
                return  # Malformed

            if self.recording and self.csv_writer:
                timestamp_sys = datetime.now().strftime("%H:%M:%S.%f")[:-3]
                self.csv_writer.writerow([
                    timestamp_sys,
                    ax, ay, az,
                    gx, gy, gz,
                    qi, qj, qk, qw,
                    sensor_ms,
                    fresh_flags
                ])
                self.sample_count  += 1
                self.session_total += 1
                # Motion freshness check: bit2 Accel, bit1 Gyro, bit0 Quat (7 = all motion channels fresh)
                if (fresh_flags & 0x07) != 0x07:
                    self.session_stale += 1

                # Update UI every 10 samples
                if self.sample_count % 10 == 0:
                    self.sample_label.configure(text=f"Samples: {self.sample_count}")
                    elapsed  = int(time.time() - self.start_time)
                    minutes  = elapsed // 60
                    seconds  = elapsed % 60
                    self.time_label.configure(text=f"{minutes:02d}:{seconds:02d}")

        except Exception:
            pass   # Silently ignore malformed packets

    # ==========================================================
    # DIRECTORY CHANGE
    # ==========================================================
    def change_directory(self):
        from tkinter import filedialog
        new_dir = filedialog.askdirectory(initialdir=self.save_dir,
                                           title="Select Save Directory")
        if new_dir:
            self.save_dir = new_dir
            self.dir_label.configure(text=new_dir)
            self._log(f"Save directory: {new_dir}")


# ============================================================
# ENTRY POINT
# ============================================================
def main():
    root = tk.Tk()
    app  = MLDataCollectorGUI(root)
    try:
        root.mainloop()
    except KeyboardInterrupt:
        print("\nExiting…")
    finally:
        if app.recording:
            app.stop_recording()
        if app.connected:
            app.disconnect()


if __name__ == "__main__":
    main()