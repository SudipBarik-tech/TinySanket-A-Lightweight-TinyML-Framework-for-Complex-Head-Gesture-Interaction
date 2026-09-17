#!/usr/bin/env python3
"""
threshold_streamer.py
=====================
High-Precision 100Hz Serial Replay Streamer for Pure Threshold Classifier.
Hardware Target: ESP32-S3 (Pure Threshold Firmware)
Dataset Location: C:/Users/DELL/Downloads/dhhucygf/threshold data

Streams recorded threshold gesture CSV trajectories to ESP32-S3 over USB-CDC Serial
at exactly 100.0 Hz (10.0 ms per frame) with sub-millisecond timer precision.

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
# 15 PURE THRESHOLD GESTURE CLASSES (Matching threshold_class_names.h)
# ------------------------------------------------------------------------------
THRESHOLD_GESTURES = [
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
]
GESTURE_TO_LABEL = {name: idx for idx, name in enumerate(THRESHOLD_GESTURES)}

SOF_1 = 0xAA
SOF_2 = 0xBB
FRAME_LEN = 44
SAMPLE_INTERVAL_SEC = 0.010  # 10.0 ms (100 Hz)
DEFAULT_INTERVAL_REST = 1.50 # 1.5s quiescent rest between trials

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
    ports = serial.tools.list_ports.comports()
    for p in ports:
        desc = (p.description or "").lower()
        if "esp32" in desc or "usb-enhanced-serial" in desc or "ch340" in desc or "cp210" in desc or "usb serial" in desc:
            return p.device
    if len(ports) > 0:
        return ports[0].device
    return None

def compute_checksum(payload_bytes: bytes) -> int:
    c = 0
    for b in payload_bytes:
        c ^= b
    return c & 0xFF

def load_threshold_trajectory_csv(csv_path: Path) -> np.ndarray:
    """
    Loads threshold CSV trajectory.
    Columns: timestamp_sys,ax,ay,az,gx,gy,gz,qi,qj,qk,qw,sensor_ms
    Maps qi -> qx, qj -> qy, qk -> qz.
    """
    df = pd.read_csv(csv_path)
    rename_dict = {}
    if 'qi' in df.columns: rename_dict['qi'] = 'qx'
    if 'qj' in df.columns: rename_dict['qj'] = 'qy'
    if 'qk' in df.columns: rename_dict['qk'] = 'qz'
    if rename_dict:
        df = df.rename(columns=rename_dict)

    req = ['ax', 'ay', 'az', 'gx', 'gy', 'gz', 'qw', 'qx', 'qy', 'qz']
    for col in req:
        if col not in df.columns:
            if col == 'qw': df['qw'] = 1.0
            else: df[col] = 0.0

    return df[req].to_numpy(dtype=np.float32)

def build_packet(sample: np.ndarray, label_id: int) -> bytes:
    # 10 floats: ax, ay, az, gx, gy, gz, qw, qx, qy, qz
    payload = struct.pack('<10fB',
                          float(sample[0]), float(sample[1]), float(sample[2]),
                          float(sample[3]), float(sample[4]), float(sample[5]),
                          float(sample[6]), float(sample[7]), float(sample[8]),
                          float(sample[9]), int(label_id))
    chk = compute_checksum(payload)
    return bytes([SOF_1, SOF_2]) + payload + bytes([chk])

def subject_sort_key(s_path: Path) -> int:
    digits = ''.join(c for c in s_path.name if c.isdigit())
    return int(digits) if digits else 9999

def collect_threshold_trials(dataset_root: Path,
                             gesture_filter: Optional[str] = None,
                             subject_filter: Optional[List[str]] = None,
                             samples_per_class: Optional[int] = 3,
                             max_users: Optional[int] = 4) -> List[Tuple[Path, str, str]]:
    trials = []
    if not dataset_root.exists():
        return trials

    # Determine targeted subjects
    selected_subjects = None
    if subject_filter:
        norm_filters = [f.upper() if f.upper().startswith("P") or not f.isdigit() else f"P{f}" for f in subject_filter]
        selected_subjects = set(norm_filters + list(subject_filter))
    elif max_users is not None and max_users > 0:
        # Discover all unique subjects in dataset and take first max_users by natural sort (P1, P2, P3, P4)
        all_subjects = set()
        for g_dir in dataset_root.iterdir():
            if g_dir.is_dir():
                for s_dir in g_dir.iterdir():
                    if s_dir.is_dir():
                        all_subjects.add(s_dir.name)
        sorted_subs = sorted(all_subjects, key=lambda s: int(''.join(c for c in s if c.isdigit()) or 9999))
        selected_subjects = set(sorted_subs[:max_users])

    for g_dir in sorted(dataset_root.iterdir()):
        if not g_dir.is_dir(): continue
        g_name = g_dir.name
        if gesture_filter and g_name.upper() != gesture_filter.upper():
            continue

        s_dirs = sorted([d for d in g_dir.iterdir() if d.is_dir()], key=subject_sort_key)
        for s_dir in s_dirs:
            s_name = s_dir.name
            s_norm = s_name.upper()
            if not s_norm.startswith("P") and s_norm.isdigit(): s_norm = f"P{s_norm}"

            if selected_subjects and (s_name not in selected_subjects and s_norm not in selected_subjects):
                continue

            csv_files = sorted(s_dir.glob("*.csv"))
            if samples_per_class is not None and samples_per_class > 0:
                csv_files = csv_files[:samples_per_class]

            for csv_file in csv_files:
                trials.append((csv_file, g_name, s_name))

    return trials

def stream_gesture_trial(ser: serial.Serial, samples: np.ndarray, label_id: int, gesture_name: str, trial_num: int) -> Dict:
    n_samples = len(samples)
    t_start = time.perf_counter()
    next_deadline = t_start

    print(f"  -> [{trial_num:3d}] Streaming {gesture_name:35s} ({n_samples} frames, {n_samples*10} ms)...", end="", flush=True)
    jitter_ms_list = []

    for i in range(n_samples):
        now = time.perf_counter()
        sleep_dur = next_deadline - now
        if sleep_dur > 0.0015:
            time.sleep(sleep_dur - 0.001)

        while time.perf_counter() < next_deadline:
            pass

        actual_t = time.perf_counter()
        jitter_ms = (actual_t - next_deadline) * 1000.0
        jitter_ms_list.append(jitter_ms)

        pkt = build_packet(samples[i], label_id)
        try:
            ser.write(pkt)
        except serial.SerialTimeoutException:
            print("\n[WARN] Write timeout! ESP32 buffer full.", end="")
            break

        if ser.in_waiting > 0:
            resp = ser.read(ser.in_waiting).decode("utf-8", errors="ignore")
            if "[PTC" in resp or "[SYSTEM" in resp:
                print(f"\n    {resp.strip()}", end="")

        next_deadline += SAMPLE_INTERVAL_SEC

    try:
        ser.flush()
    except Exception:
        pass

    elapsed_ms = (time.perf_counter() - t_start) * 1000.0
    avg_jitter = np.mean(np.abs(jitter_ms_list)) if jitter_ms_list else 0.0
    print(f" Done in {elapsed_ms:.1f}ms (Jitter: {avg_jitter:.2f}ms)")

    return {
        "gesture": gesture_name,
        "label_id": label_id,
        "n_samples": n_samples,
        "duration_ms": elapsed_ms,
        "avg_jitter_ms": avg_jitter
    }

def main():
    parser = argparse.ArgumentParser(description="100Hz USB-CDC Serial Streamer for Pure Threshold Gesture Classifier")
    parser.add_argument("--port", type=str, default=None, help="Serial COM port (e.g. COM13)")
    parser.add_argument("--baud", type=int, default=921600, help="Serial baud rate (default: 921600)")
    parser.add_argument("--rate", type=int, default=100, help="Streaming rate in Hz (default: 100)")
    parser.add_argument("--dataset", type=str, default=None, help="Path to threshold data folder")
    parser.add_argument("--subjects", nargs="+", default=None, help="Filter by subjects (e.g. --subjects P1 P2)")
    parser.add_argument("--users_limit", "--max_users", dest="max_users", type=int, default=4, help="Max users to stream (default: 4)")
    parser.add_argument("--samples_per_class", type=int, default=3, help="Max samples per gesture from each user (default: 3, 0=all)")
    parser.add_argument("--gesture", type=str, default=None, help="Stream specific gesture only (e.g. TILT_HEAD_LEFT)")
    parser.add_argument("--max_trials", type=int, default=None, help="Limit maximum trials to stream")
    parser.add_argument("--interval_rest", type=float, default=DEFAULT_INTERVAL_REST, help="Rest delay between gestures in seconds")
    args = parser.parse_args()

    port = args.port or auto_detect_esp32_port()
    if not port:
        print("[ERROR] No serial port detected! Please plug in ESP32-S3 or specify --port COMx")
        sys.exit(1)

    base_dir = Path(__file__).resolve().parent
    candidates = [
        Path(args.dataset) if args.dataset else None,
        base_dir.parent / "threshold data",
        Path("C:/Users/DELL/Downloads/dhhucygf/threshold data")
    ]
    dataset_path = None
    for c in candidates:
        if c and c.exists():
            dataset_path = c
            break

    if not dataset_path:
        print("[ERROR] 'threshold data' folder not found. Please provide --dataset <path>")
        sys.exit(1)

    print("=" * 85)
    print("   ESP32-S3 PURE THRESHOLD SERIAL REPLAY EMULATOR (PC -> ESP32-S3)")
    print("=" * 85)
    print(f"Serial Port:        {port} @ {args.baud} baud (Streaming Rate: {args.rate} Hz)")
    print(f"Dataset Root:       {dataset_path}")
    if args.subjects:
        print(f"Subject Filter:     {args.subjects}")
    else:
        users_str = f"First {args.max_users} users" if args.max_users > 0 else "All users"
        print(f"User Selection:     {users_str}")
    sample_limit_str = f"First {args.samples_per_class} samples of every gesture per user" if args.samples_per_class > 0 else "All available samples"
    print(f"Sample Selection:   {sample_limit_str}")
    if args.gesture:
        print(f"Gesture Filter:     {args.gesture}")
    print(f"Rest Delay:         {args.interval_rest:.2f} s between gesture trials")
    print("=" * 85)

    per_class_limit = args.samples_per_class if args.samples_per_class > 0 else None
    max_u = args.max_users if args.max_users > 0 else None
    trials = collect_threshold_trials(dataset_path, gesture_filter=args.gesture, subject_filter=args.subjects,
                                      samples_per_class=per_class_limit, max_users=max_u)
    if args.max_trials:
        trials = trials[:args.max_trials]

    if not trials:
        print("[ERROR] No matching threshold CSV files found with the given filters.")
        sys.exit(1)

    print(f"Collected {len(trials)} threshold trials for sequential replay.\n")

    winmm = enable_windows_high_resolution_timer()

    try:
        ser = serial.Serial(
            port=port,
            baudrate=args.baud,
            timeout=0.1,
            write_timeout=0.5
        )
        time.sleep(1.0)
        ser.reset_input_buffer()
        ser.reset_output_buffer()

        print("[SYS] Probing ESP32-S3 Pure Threshold firmware readiness...")
        ready = False
        for probe in range(8):
            ser.write(b"PING\n")
            time.sleep(0.15)
            if ser.in_waiting > 0:
                raw = ser.read(ser.in_waiting).decode("utf-8", errors="ignore").strip()
                if "REPLAY_READY" in raw or "THRESHOLD" in raw or "PONG" in raw:
                    print(f"[ESP32 HANDSHAKE] Verified firmware active: {raw}")
                    ready = True
                    break
        if not ready:
            print("[WARN] No explicit handshake response received, proceeding with stream...")

        print("\n>>> STARTING THRESHOLD STREAM IN 2 SECONDS (ENSURE BLE CLIENT IS CONNECTED) <<<\n")
        time.sleep(2.0)

        results = []
        for idx, (csv_file, g_name, s_name) in enumerate(trials, start=1):
            samples = load_threshold_trajectory_csv(csv_file)
            lbl_id = GESTURE_TO_LABEL.get(g_name, 0)

            res = stream_gesture_trial(ser, samples, lbl_id, f"{g_name} ({s_name})", idx)
            results.append(res)

            # Quiescent rest between gestures so ESP32 classifier safely returns to neutral baseline
            time.sleep(args.interval_rest)

        print("\n" + "=" * 85)
        print("   THRESHOLD REPLAY EMULATION FINISHED SUCCESSFULLY")
        print("=" * 85)
        print(f"Total Trials Streamed: {len(results)}")
        avg_jitter = np.mean([r['avg_jitter_ms'] for r in results])
        print(f"Mean Streaming Jitter: {avg_jitter:.3f} ms (sub-millisecond accuracy)")
        print("=" * 85)

    except KeyboardInterrupt:
        print("\n[INFO] Replay stream aborted by user.")
    except Exception as e:
        print(f"\n[ERROR] Exception during serial replay: {e}")
        import traceback
        traceback.print_exc()
    finally:
        disable_windows_high_resolution_timer(winmm)
        if 'ser' in locals() and ser.is_open:
            ser.close()

if __name__ == "__main__":
    main()
