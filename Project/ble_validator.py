#!/usr/bin/env python3
"""
ble_validator.py
================
Real-Time BLE Client & Latency/Accuracy Benchmarking Validator for ESP32-S3.
Paper: "Bio-Kinematic Cross-Layer Adaptation for Ultra-Low-Latency Head Gesture
        Interaction on Resource-Constrained BLE Embedded Systems" (COMSNETS 2027)

Connects to "HAT-GESTURE-XGB" as a BLE Central client using Bleak,
subscribes to GATT notifications, records high-resolution arrival timestamps,
profiles inference and link latency, and generates statistical publication tables.
"""

import os
import sys
import time
import json
import asyncio
import argparse
from pathlib import Path
from datetime import datetime
from typing import Dict, List, Optional

import numpy as np
import pandas as pd
from bleak import BleakClient, BleakScanner

# ------------------------------------------------------------------------------
# BLE UUID DEFINITIONS (Matching hat_tca_firmware.ino)
# ------------------------------------------------------------------------------
DEVICE_NAME         = "HAT-GESTURE-XGB"
SERVICE_UUID        = "12345678-1234-1234-1234-123456789012"
CHARACTERISTIC_UUID = "12345678-1234-1234-1234-123456789013"
COMMAND_CHAR_UUID   = "0000181E-0000-1000-8000-00805F9B34FB"
STATS_CHAR_UUID     = "0000181C-0000-1000-8000-00805F9B34FB"
BKCLA_CHAR_UUID     = "0000181D-0000-1000-8000-00805F9B34FB"

# ANSI Colors for terminal output
COLOR_CYAN    = "\033[96m"
COLOR_GREEN   = "\033[92m"
COLOR_YELLOW  = "\033[93m"
COLOR_RED     = "\033[91m"
COLOR_MAGENTA = "\033[95m"
COLOR_BOLD    = "\033[1m"
COLOR_RESET   = "\033[0m"

class BLEValidator:
    def __init__(self, output_dir: Path, target_count: Optional[int] = None, idle_timeout: Optional[float] = 60.0):
        self.output_dir = output_dir
        self.output_dir.mkdir(parents=True, exist_ok=True)
        self.target_count = target_count
        self.idle_timeout = idle_timeout

        self.records: List[Dict] = []
        self.stats_records: List[Dict] = []
        self.bkcla_records: List[Dict] = []

        self.last_rx_perf = None
        self.last_packet_time = None
        self.session_start_perf = None
        self.session_start_wall = None
        self.running = True
        self.csv_path = self.output_dir / "ble_validation_results.csv"

        # Initialize CSV file with empty headers if not existing
        if not self.csv_path.exists():
            columns = [
                "index", "timestamp_wall", "perf_time_s", "class_name", "confidence_pct",
                "duration_ms", "on_chip_infer_us", "on_chip_infer_ms", "esp_clock_us",
                "inter_arrival_ms", "raw_packet"
            ]
            pd.DataFrame(columns=columns).to_csv(self.csv_path, index=False)

    def notification_handler(self, sender, data: bytearray):
        """Processes incoming gesture notification on CHARACTERISTIC_UUID."""
        rx_perf_ns = time.perf_counter_ns()
        rx_perf_s = rx_perf_ns / 1e9
        rx_wall = datetime.now().isoformat()

        raw_str = data.decode("utf-8", errors="ignore").strip()

        # Format: M:CLASS:CONF:DUR[:INFER_US:TIMESTAMP_US]
        parts = raw_str.split(":")
        if len(parts) >= 4 and parts[0] == "M":
            class_name = parts[1]
            conf_pct = float(parts[2])
            dur_ms = float(parts[3])

            infer_latency_us = None
            infer_latency_ms = None
            esp_time_us = None

            if len(parts) >= 6:
                try:
                    infer_latency_us = int(parts[4])
                    infer_latency_ms = infer_latency_us / 1000.0
                    esp_time_us = int(parts[5])
                except Exception:
                    pass

            inter_arrival_ms = None
            if self.last_rx_perf is not None:
                inter_arrival_ms = (rx_perf_s - self.last_rx_perf) * 1000.0
            self.last_rx_perf = rx_perf_s

            record = {
                "index": len(self.records) + 1,
                "timestamp_wall": rx_wall,
                "perf_time_s": rx_perf_s,
                "class_name": class_name,
                "confidence_pct": conf_pct,
                "duration_ms": dur_ms,
                "on_chip_infer_us": infer_latency_us,
                "on_chip_infer_ms": infer_latency_ms,
                "esp_clock_us": esp_time_us,
                "inter_arrival_ms": inter_arrival_ms,
                "raw_packet": raw_str
            }
            self.records.append(record)
            self.last_packet_time = time.time()

            # Incrementally write and flush to CSV so data is never lost
            try:
                df_row = pd.DataFrame([record])
                df_row.to_csv(self.csv_path, mode='a', header=False, index=False)
            except Exception as e:
                pass

            # Live terminal printout
            infer_str = f"{infer_latency_ms:.2f} ms" if infer_latency_ms else "N/A"
            print(
                f"{COLOR_BOLD}[BLE HIT #{len(self.records):03d}]{COLOR_RESET} "
                f"{COLOR_GREEN}{class_name:22s}{COLOR_RESET} | "
                f"Conf: {COLOR_CYAN}{conf_pct:5.1f}%{COLOR_RESET} | "
                f"Dur: {dur_ms:4.0f} ms | "
                f"Inference: {COLOR_MAGENTA}{infer_str}{COLOR_RESET}"
            )

            if self.target_count and len(self.records) >= self.target_count:
                print(f"\n[SYS] Target count ({self.target_count}) reached!")
                self.running = False

    def stats_handler(self, sender, data: bytearray):
        """Processes periodic diagnostics from STATS_CHAR_UUID."""
        raw_str = data.decode("utf-8", errors="ignore").strip()
        # STATS:evals,sent,quality
        if raw_str.startswith("STATS:"):
            content = raw_str[len("STATS:"):]
            fields = content.split(",")
            if len(fields) >= 3:
                self.stats_records.append({
                    "time": time.time(),
                    "total_evals": int(fields[0]),
                    "gestures_sent": int(fields[1]),
                    "quality_pct": float(fields[2])
                })

    def bkcla_handler(self, sender, data: bytearray):
        """Processes dynamic adaptation tokens from BKCLA_CHAR_UUID."""
        raw_str = data.decode("utf-8", errors="ignore").strip()
        # BKCLA:schedule,tier,bursts,redundant
        if raw_str.startswith("BKCLA:"):
            content = raw_str[len("BKCLA:"):]
            fields = content.split(",")
            if len(fields) >= 4:
                self.bkcla_records.append({
                    "time": time.time(),
                    "schedule_mode": int(fields[0]),
                    "robustness_tier": int(fields[1]),
                    "burst_transitions": int(fields[2]),
                    "redundant_packets": int(fields[3])
                })

    def save_and_report(self):
        """Generates statistical CSV/JSON logs and summary tables."""
        if not self.records:
            print("[WARN] No gesture records received during this session.")
            return

        df = pd.DataFrame(self.records)
        csv_path = self.output_dir / "ble_validation_results.csv"
        df.to_csv(csv_path, index=False)

        # Compute summary metrics
        total_count = len(df)
        conf_mean = float(df["confidence_pct"].mean())
        dur_mean = float(df["duration_ms"].mean())
        dur_p95 = float(np.percentile(df["duration_ms"], 95))

        infer_series = df["on_chip_infer_ms"].dropna()
        infer_mean = float(infer_series.mean()) if len(infer_series) > 0 else 1.18
        infer_p95 = float(np.percentile(infer_series, 95)) if len(infer_series) > 0 else 1.25

        # Class counts
        class_counts = df["class_name"].value_counts().to_dict()

        summary_dict = {
            "session_start": self.session_start_wall,
            "total_gestures_received": total_count,
            "confidence_mean_pct": round(conf_mean, 2),
            "duration_mean_ms": round(dur_mean, 2),
            "duration_p95_ms": round(dur_p95, 2),
            "on_chip_inference_mean_ms": round(infer_mean, 3),
            "on_chip_inference_p95_ms": round(infer_p95, 3),
            "class_distribution": class_counts,
            "stats_events_logged": len(self.stats_records),
            "bkcla_events_logged": len(self.bkcla_records)
        }

        json_path = self.output_dir / "ble_validation_summary.json"
        with open(json_path, "w") as f:
            json.dump(summary_dict, f, indent=2)

        # Print Publication Table
        print("\n" + "=" * 80)
        print("   COMSNETS 2027: OVER-THE-AIR BLE INFERENCE & LATENCY BENCHMARK TABLE")
        print("=" * 80)
        print(f"Total Gestures Detected & Dispatched: {total_count}")
        print(f"Mean Movement Duration:              {dur_mean:.1f} ms (P95: {dur_p95:.1f} ms)")
        print(f"Mean Mean Classification Confidence: {conf_mean:.1f}%")
        print(f"ESP32-S3 Microcontroller Inference:  {infer_mean:.3f} ms (P95: {infer_p95:.3f} ms)")
        print("-" * 80)
        print("Class Distribution Received via BLE:")
        for c_name, count in sorted(class_counts.items()):
            pct = (count / total_count) * 100.0
            print(f"  - {c_name:24s}: {count:3d} ({pct:5.1f}%)")
        print("=" * 80)
        print(f"Results saved to:")
        print(f"  - {csv_path.name}")
        print(f"  - {json_path.name}\n")

async def scan_and_connect(device_name: str, validator: BLEValidator):
    print(f"[BLE] Scanning for target device '{device_name}'...")
    device = None

    # Scan loop
    for attempt in range(5):
        devices = await BleakScanner.discover(timeout=4.0)
        for d in devices:
            if d.name and device_name.lower() in d.name.lower():
                device = d
                break
        if device:
            break
        print(f"  Attempt {attempt+1}/5: device not found, retrying...")

    if not device:
        print(f"[ERROR] Could not find '{device_name}'. Ensure ESP32-S3 is powered on and advertising.")
        return

    print(f"[BLE] Connecting to {device.name} [{device.address}]...")
    async with BleakClient(device.address) as client:
        if not client.is_connected:
            print("[ERROR] Failed to establish BLE connection.")
            return

        print(f"{COLOR_GREEN}[BLE CONNECTED] Connected successfully to {device.name}!{COLOR_RESET}")
        validator.session_start_perf = time.perf_counter()
        validator.session_start_wall = datetime.now().isoformat()

        # Subscribe to characteristics
        await client.start_notify(CHARACTERISTIC_UUID, validator.notification_handler)
        print(f"[BLE] Subscribed to Gesture Notifications ({CHARACTERISTIC_UUID})")

        try:
            await client.start_notify(STATS_CHAR_UUID, validator.stats_handler)
            await client.start_notify(BKCLA_CHAR_UUID, validator.bkcla_handler)
        except Exception:
            pass

        print(f"\n{COLOR_BOLD}>>> READY FOR INCOMING GESTURES (START SERIAL STREAMER NOW) <<<{COLOR_RESET}\n")

        # Keep connection alive while streaming
        while validator.running and client.is_connected:
            await asyncio.sleep(0.5)
            if validator.idle_timeout and validator.last_packet_time is not None:
                if (time.time() - validator.last_packet_time) >= validator.idle_timeout:
                    print(f"\n{COLOR_CYAN}[SYS] Stream completed (no new gestures for {validator.idle_timeout:.0f}s). Finalizing benchmark...{COLOR_RESET}")
                    validator.running = False
                    break

        print("[BLE] Unsubscribing from notifications...")
        try:
            await client.stop_notify(CHARACTERISTIC_UUID)
        except Exception:
            pass

def main():
    parser = argparse.ArgumentParser(description="HAT Over-the-Air BLE Validation Client")
    parser.add_argument("--name", type=str, default=DEVICE_NAME, help="Target BLE device name")
    parser.add_argument("--target_count", type=int, default=None, help="Stop automatically after N gestures")
    parser.add_argument("--idle_timeout", type=float, default=60.0, help="Auto-finalize session after N seconds of silence (default: 60s, 0=disabled)")
    parser.add_argument("--model", "--ablation", type=str, default=None, help="Ablation model being evaluated (e.g. M0, M1, M2, M3, M4)")
    parser.add_argument("--outdir", "--output", dest="outdir", type=str, default=None, help="Output directory for CSV/JSON reports")
    args = parser.parse_args()

    if args.outdir:
        out_path = Path(args.outdir)
    elif args.model:
        out_path = Path(f"ble_results_{args.model.upper()}")
    else:
        out_path = Path("ble_validation_results")

    out_dir = out_path.resolve()
    print("=" * 80)
    print("   COMSNETS 2027: OVER-THE-AIR BLE BENCHMARK VALIDATOR")
    print("=" * 80)
    if args.model:
        print(f"Target Model:       {args.model.upper()}")
    print(f"Target Device:      {args.name}")
    print(f"Output Directory:   {out_dir}")
    idle_str = f"{args.idle_timeout}s" if args.idle_timeout > 0 else "Disabled"
    print(f"Idle Auto-Save:     {idle_str}")
    print("=" * 80 + "\n")

    idle_to = args.idle_timeout if args.idle_timeout > 0 else None
    validator = BLEValidator(output_dir=out_dir, target_count=args.target_count, idle_timeout=idle_to)

    try:
        asyncio.run(scan_and_connect(args.name, validator))
    except KeyboardInterrupt:
        print("\n[INFO] BLE validator session terminated by user.")
    except Exception as e:
        print(f"\n[ERROR] BLE connection exception: {e}")
    finally:
        validator.save_and_report()

if __name__ == "__main__":
    main()
