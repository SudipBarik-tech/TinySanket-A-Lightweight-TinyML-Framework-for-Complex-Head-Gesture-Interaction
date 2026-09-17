#!/usr/bin/env python3
"""
serial_streamer.py
==================
Realistic 100Hz IMU Serial Streaming Engine for ESP32-S3 Emulation.
Paper: "Bio-Kinematic Cross-Layer Adaptation for Ultra-Low-Latency Head Gesture
        Interaction on Resource-Constrained BLE Embedded Systems" (COMSNETS 2027)

Streams recorded test-set CSV trajectories to ESP32-S3 over USB-CDC Serial
at exactly 100.0 Hz (10.0 ms per frame) using high-precision Windows timers.

Packet Format (44 bytes little-endian):
  [0xAA, 0xBB] + [ax, ay, az, gx, gy, gz, qw, qx, qy, qz (10x float32)] + [label (uint8)] + [XOR checksum (uint8)]
"""

import os
import sys
import time
import glob
import ctypes
import struct
import argparse
from pathlib import Path
from typing import List, Dict, Tuple, Optional

import numpy as np
import pandas as pd
import serial
import serial.tools.list_ports

# ------------------------------------------------------------------------------
# 8 CANONICAL GESTURE CLASSES (Matching class_names.h)
# ------------------------------------------------------------------------------
CLASS_NAMES = [
    "ANTI_CLOCKWISE_CIRCLE",
    "CLOCKWISE_CIRCLE",
    "PITCH_DOWN",
    "PITCH_UP",
    "RIGHT_TICK",
    "YAW_LEFT",
    "YAW_RIGHT",
    "Z"
]
CLASS_MAP = {name: idx for idx, name in enumerate(CLASS_NAMES)}

# Frame Protocol Constants
SOF_1 = 0xAA
SOF_2 = 0xBB
FRAME_LEN = 44
SAMPLE_INTERVAL_SEC = 0.010  # 10.0 ms (100 Hz)
REST_BETWEEN_GESTURES_SEC = 1.50  # 1.5s quiescent rest between trials

# Setup 1ms timer resolution on Windows to eliminate 15.6ms sleep quantization
def enable_windows_high_resolution_timer():
    if sys.platform.startswith("win"):
        try:
            winmm = ctypes.windll.winmm
            winmm.timeBeginPeriod(1)
            return winmm
        except Exception as e:
            print(f"[WARN] Could not set Windows timer resolution: {e}")
    return None

def disable_windows_high_resolution_timer(winmm):
    if winmm is not None:
        try:
            winmm.timeEndPeriod(1)
        except Exception:
            pass

def auto_detect_esp32_port() -> Optional[str]:
    """Finds attached ESP32-S3 or CH340/CP210x serial port, ignoring Bluetooth COM ports."""
    ports = serial.tools.list_ports.comports()
    for p in ports:
        desc = (p.description or "").lower()
        hwid = (p.hwid or "").lower()
        if "bluetooth" in desc:
            continue
        if "303a" in hwid or "esp32" in desc or "usb-enhanced-serial" in desc or "ch340" in desc or "cp210" in desc or "usb serial" in desc:
            return p.device
    for p in ports:
        desc = (p.description or "").lower()
        if "bluetooth" not in desc:
            return p.device
    return ports[0].device if ports else None

def compute_checksum(payload_bytes: bytes) -> int:
    """Computes single-byte XOR checksum over payload."""
    c = 0
    for b in payload_bytes:
        c ^= b
    return c & 0xFF

def load_trajectory_csv(csv_path: Path) -> Tuple[np.ndarray, str]:
    """
    Loads and normalizes CSV data.
    Expected columns: timestamp_sys,ax,ay,az,gx,gy,gz,qi,qj,qk,qw,sensor_ms
    Maps qi -> qx, qj -> qy, qk -> qz.
    """
    df = pd.read_csv(csv_path)

    # Handle column variations
    rename_dict = {}
    if 'qi' in df.columns: rename_dict['qi'] = 'qx'
    if 'qj' in df.columns: rename_dict['qj'] = 'qy'
    if 'qk' in df.columns: rename_dict['qk'] = 'qz'
    if rename_dict:
        df = df.rename(columns=rename_dict)

    req_cols = ['ax', 'ay', 'az', 'gx', 'gy', 'gz', 'qw', 'qx', 'qy', 'qz']
    for col in req_cols:
        if col not in df.columns:
            raise ValueError(f"Missing required column '{col}' in {csv_path.name}")

    samples = df[req_cols].to_numpy(dtype=np.float32)
    return samples

def build_packet(sample: np.ndarray, label_id: int) -> bytes:
    """
    Constructs a 44-byte binary packet.
    sample: [ax, ay, az, gx, gy, gz, qw, qx, qy, qz]
    """
    # Pack 10 floats (40 bytes) + 1 uint8 label (1 byte) = 41 bytes payload
    payload = struct.pack(
        "<10fB",
        float(sample[0]), float(sample[1]), float(sample[2]),
        float(sample[3]), float(sample[4]), float(sample[5]),
        float(sample[6]), float(sample[7]), float(sample[8]), float(sample[9]),
        label_id
    )
    chk = compute_checksum(payload)
    packet = bytes([SOF_1, SOF_2]) + payload + bytes([chk])
    return packet

def stream_gesture_trial(
    ser: serial.Serial,
    samples: np.ndarray,
    label_id: int,
    gesture_name: str,
    trial_num: int
) -> Dict:
    """
    Streams one complete gesture trajectory row by row at exact 100 Hz.
    """
    n_samples = len(samples)
    t_start = time.perf_counter()
    next_deadline = t_start

    print(f"  -> Streaming [{trial_num:3d}] {gesture_name:22s} ({n_samples} frames, {n_samples*10} ms)...", end="", flush=True)

    jitter_ms_list = []

    for i in range(n_samples):
        # Precise hybrid sleep until next deadline
        now = time.perf_counter()
        sleep_dur = next_deadline - now
        if sleep_dur > 0.0015:
            time.sleep(sleep_dur - 0.001)

        # Busy-wait for sub-millisecond precision
        while time.perf_counter() < next_deadline:
            pass

        actual_t = time.perf_counter()
        jitter_ms = (actual_t - next_deadline) * 1000.0
        jitter_ms_list.append(jitter_ms)

        pkt = build_packet(samples[i], label_id)
        try:
            ser.write(pkt)
        except serial.SerialTimeoutException:
            print(f"\n[WARN] Write timeout on frame {i+1}! ESP32 buffer full.", end="")
            break

        # Read any incoming serial feedback from ESP32
        if ser.in_waiting > 0:
            resp = ser.read(ser.in_waiting).decode("utf-8", errors="ignore")
            if any(k in resp for k in ["-HIT]", "[TCA-GBM", "[M0-", "[M1-", "[M2-", "[M3-", "GATED"]):
                print(f"\n    {resp.strip()}", end="")

        next_deadline += SAMPLE_INTERVAL_SEC

    try:
        ser.flush()
    except Exception:
        pass
    elapsed_ms = (time.perf_counter() - t_start) * 1000.0
    avg_jitter = np.mean(np.abs(jitter_ms_list)) if jitter_ms_list else 0.0
    print(f" Done in {elapsed_ms:.1f}ms (Avg Jitter: {avg_jitter:.2f}ms)")

    return {
        "gesture": gesture_name,
        "label_id": label_id,
        "n_samples": n_samples,
        "duration_ms": elapsed_ms,
        "avg_jitter_ms": avg_jitter,
        "stream_end_perf": time.perf_counter()
    }

def collect_test_trials(
    dataset_root: Path,
    subject_filter: Optional[List[str]] = None,
    samples_per_class: Optional[int] = 3
) -> List[Tuple[Path, str, str]]:
    """
    Collects list of (csv_path, gesture_name, subject_name) from dataset directories.
    Optionally limits to `samples_per_class` (default 3) from each user per gesture class.
    """
    trials = []

    for g_name in CLASS_NAMES:
        g_dir = dataset_root / g_name
        if not g_dir.exists():
            continue

        # Look for subject subdirectories
        for s_dir in sorted(g_dir.iterdir()):
            if not s_dir.is_dir():
                continue
            s_name = s_dir.name
            s_norm = s_name.upper()
            if not s_norm.startswith("P") and s_norm.isdigit():
                s_norm = "P" + s_norm

            if subject_filter:
                norm_filters = [f.upper() if f.upper().startswith("P") or not f.isdigit() else f"P{f}" for f in subject_filter]
                if s_norm not in norm_filters and s_name not in subject_filter:
                    continue

            csv_files = sorted(s_dir.glob("*.csv"))
            if samples_per_class is not None and samples_per_class > 0:
                csv_files = csv_files[:samples_per_class]

            for f in csv_files:
                trials.append((f, g_name, s_name))

    return trials

DEFAULT_HOLDOUT_SUBJECTS = ["P7", "P17", "P18", "P23", "P25", "P30"]

def main():
    parser = argparse.ArgumentParser(description="HAT 100Hz Serial Replay Streamer for ESP32-S3")
    parser.add_argument("--port", type=str, default=None, help="Serial COM port (e.g. COM3 or /dev/ttyACM0)")
    parser.add_argument("--baud", type=int, default=921600, help="Serial baud rate (default: 921600)")
    parser.add_argument("--rate", type=int, default=100, help="Streaming rate in Hz (default: 100)")
    parser.add_argument("--dataset", type=str, default=None, help="Path to clean dataset folder")
    parser.add_argument("--subjects", nargs="+", default=DEFAULT_HOLDOUT_SUBJECTS, help="Filter by subjects (default: P7 P17 P18 P23 P25 P30)")
    parser.add_argument("--users_limit", "--max_users", dest="max_users", type=int, default=None, help="Max users to stream (e.g. 4)")
    parser.add_argument("--samples_per_class", type=int, default=3, help="Max samples per gesture from each user (default: 3, 0=all)")
    parser.add_argument("--gesture", type=str, default=None, help="Stream only one gesture type (e.g. CLOCKWISE_CIRCLE)")
    parser.add_argument("--max_trials", type=int, default=None, help="Limit total number of trials to stream")
    parser.add_argument("--interval_rest", type=float, default=REST_BETWEEN_GESTURES_SEC, help="Rest delay between gestures in seconds")
    args = parser.parse_args()

    # Find port
    port = args.port or auto_detect_esp32_port()
    if not port:
        print("[ERROR] No serial port detected! Please plug in ESP32-S3 or specify --port COMx")
        sys.exit(1)

    # Locate dataset
    base_script_dir = Path(__file__).resolve().parent
    candidates = [
        Path(args.dataset) if args.dataset else None,
        base_script_dir / "Combined_HAT_Data_P1_P30",
        Path("C:/Users/DELL/Downloads/dhhucygf/Combined_HAT_Data_P1_P30"),
        base_script_dir / "XGB N!" / "ml_gesture_data_clean_valid",
        base_script_dir / "ml_gesture_data_clean_valid",
        base_script_dir / "XGB N!" / "tta_gesture_data_clean_valid",
        Path("C:/Users/DELL/Downloads/dhhucygf/XGB N!/ml_gesture_data_clean_valid"),
        Path("C:/Users/DELL/Downloads/adeep hat (2)/adeep hat/XGB N!/ml_gesture_data_clean_valid")
    ]
    dataset_path = None
    for c in candidates:
        if c and c.exists():
            dataset_path = c
            break

    if not dataset_path:
        print("[ERROR] Dataset folder not found. Please provide --dataset <path>")
        sys.exit(1)

    # Normalize subject filters
    normalized_subjects = []
    if args.subjects:
        for s in args.subjects:
            s_clean = s.strip().upper()
            if not s_clean.startswith("P") and s_clean.isdigit():
                s_clean = f"P{s_clean}"
            normalized_subjects.append(s_clean)

    if args.max_users and args.max_users > 0:
        normalized_subjects = normalized_subjects[:args.max_users]

    print("=" * 80)
    print("   COMSNETS 2027: REALISTIC 100Hz SERIAL REPLAY EMULATOR (PC -> ESP32-S3)")
    print("=" * 80)
    print(f"Serial Port:        {port} @ {args.baud} baud (Rate: {args.rate} Hz)")
    print(f"Dataset Root:       {dataset_path}")
    print(f"Subject Filter:     {normalized_subjects} ({len(normalized_subjects)} Users)")
    if args.gesture:
        print(f"Gesture Filter:     {args.gesture}")
    sample_limit_str = f"First {args.samples_per_class} samples of every gesture per user" if args.samples_per_class > 0 else "All available samples"
    print(f"Sample Selection:   {sample_limit_str}")
    print(f"Rest Delay:         {args.interval_rest:.2f} seconds between gestures")
    print("=" * 80)

    # Collect matching trials
    per_class_limit = args.samples_per_class if args.samples_per_class > 0 else None
    trials = collect_test_trials(dataset_path, subject_filter=normalized_subjects, samples_per_class=per_class_limit)
    if args.gesture:
        trials = [t for t in trials if t[1].upper() == args.gesture.upper()]

    if args.max_trials:
        trials = trials[:args.max_trials]

    if not trials:
        print("[ERROR] No matching CSV files found with the given filters.")
        sys.exit(1)

    print(f"Collected {len(trials)} trials for sequential replay.\n")

    # Enable Windows 1ms high resolution timer
    winmm = enable_windows_high_resolution_timer()

    try:
        ser = serial.Serial(
            port=port,
            baudrate=args.baud,
            timeout=0.2,
            write_timeout=1.0
        )
        ser.dtr = True
        ser.rts = True
        time.sleep(0.3)
        ser.reset_input_buffer()
        ser.reset_output_buffer()

        print("[SYS] Probing ESP32-S3 firmware readiness...")
        ready = False
        for probe in range(8):
            try:
                ser.write(b"PING\n")
            except (serial.SerialTimeoutException, serial.SerialException):
                time.sleep(0.15)
                continue
            time.sleep(0.15)
            if ser.in_waiting > 0:
                raw = ser.read(ser.in_waiting).decode("utf-8", errors="ignore").strip()
                if any(k in raw for k in ["REPLAY_READY", "TCA-GBM", "REPLAY", "M3", "M0", "M1", "M2", "HAT"]):
                    print(f"[ESP32 HANDSHAKE] Verified firmware active: {raw}")
                    ready = True
                    break
        if not ready:
            print("[WARN] No explicit handshake response received, but port is open. Proceeding with stream...")

        print("\n>>> STARTING REPLAY STREAM IN 2 SECONDS (ENSURE BLE CLIENT IS CONNECTED) <<<\n")
        time.sleep(2.0)

        results = []
        for idx, (csv_file, g_name, s_name) in enumerate(trials, start=1):
            samples = load_trajectory_csv(csv_file)
            lbl_id = CLASS_MAP[g_name]

            res = stream_gesture_trial(ser, samples, lbl_id, f"{g_name} ({s_name})", idx)
            results.append(res)

            # Insert quiescent resting pause so ESP32 GPSM FSM safely completes and returns to STATE_REST
            time.sleep(args.interval_rest)

        print("\n" + "=" * 80)
        print("   REPLAY EMULATION FINISHED SUCCESSFULLY")
        print("=" * 80)
        print(f"Total Trials Streamed: {len(results)}")
        avg_overall_jitter = np.mean([r['avg_jitter_ms'] for r in results])
        print(f"Mean Streaming Jitter: {avg_overall_jitter:.3f} ms (sub-millisecond accuracy)")
        print("=" * 80)

    except KeyboardInterrupt:
        print("\n[INFO] Replay stream aborted by user.")
    except Exception as e:
        print(f"\n[ERROR] Exception occurred during serial replay: {e}")
        import traceback
        traceback.print_exc()
    finally:
        disable_windows_high_resolution_timer(winmm)
        if 'ser' in locals() and ser.is_open:
            ser.close()
            print("[SYS] Serial port closed cleanly.")

if __name__ == "__main__":
    main()
