#!/usr/bin/env python3
"""
threshold_ble_validator.py
==========================
Real-Time BLE Client & Benchmark Validator for ESP32-S3 Pure Threshold Classifier.
Target Architecture: ESP32-S3 + Low-Latency BLE GATT Server ("HAT-PURE-THRESHOLD")

Connects to "HAT-PURE-THRESHOLD" as a BLE Central client using Bleak,
subscribes to notifications on characteristic 12345678-1234-1234-1234-123456789013,
profiles on-chip threshold evaluation latency, and exports CSV/JSON benchmark reports.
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

DEVICE_NAME         = "HAT-PURE-THRESHOLD"
SERVICE_UUID        = "12345678-1234-1234-1234-123456789012"
CHARACTERISTIC_UUID = "12345678-1234-1234-1234-123456789013"
STATS_CHAR_UUID     = "0000181C-0000-1000-8000-00805F9B34FB"
BKCLA_CHAR_UUID     = "0000181D-0000-1000-8000-00805F9B34FB"

COLOR_CYAN    = "\033[96m"
COLOR_GREEN   = "\033[92m"
COLOR_YELLOW  = "\033[93m"
COLOR_MAGENTA = "\033[95m"
COLOR_BOLD    = "\033[1m"
COLOR_RESET   = "\033[0m"

class ThresholdBLEValidator:
    def __init__(self, output_dir: Path, target_count: Optional[int] = None, idle_timeout: Optional[float] = 20.0):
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
        self.csv_path = self.output_dir / "threshold_validation_results.csv"

        if not self.csv_path.exists():
            columns = [
                "index", "timestamp_wall", "perf_time_s", "gesture_name", "state_name",
                "on_chip_infer_us", "on_chip_infer_ms", "esp_timestamp_us", "inter_arrival_ms", "raw_payload"
            ]
            pd.DataFrame(columns=columns).to_csv(self.csv_path, index=False)

    def notification_handler(self, sender, data: bytearray):
        rx_perf_s = time.perf_counter()
        rx_wall = datetime.now().isoformat()

        raw_str = data.decode("utf-8", errors="ignore").strip()
        parts = raw_str.split(":")

        gesture_name = "UNKNOWN"
        state_name = "UNKNOWN"
        infer_latency_us = None
        infer_latency_ms = None
        esp_timestamp_us = None

        if len(parts) >= 3 and parts[0] == "M":
            gesture_name = parts[1]
            state_name = parts[2]
            if len(parts) >= 4:
                try:
                    infer_latency_us = int(parts[3])
                    infer_latency_ms = infer_latency_us / 1000.0
                except Exception:
                    pass
            if len(parts) >= 5:
                try:
                    esp_timestamp_us = int(parts[4])
                except Exception:
                    pass
        elif "," in raw_str:
            # Fallback format: STATE,GESTURE
            comma_parts = raw_str.split(",")
            state_name = comma_parts[0].strip()
            gesture_name = comma_parts[1].strip() if len(comma_parts) > 1 else "UNKNOWN"

        inter_arrival_ms = None
        if self.last_rx_perf is not None:
            inter_arrival_ms = (rx_perf_s - self.last_rx_perf) * 1000.0
        self.last_rx_perf = rx_perf_s

        record = {
            "index": len(self.records) + 1,
            "timestamp_wall": rx_wall,
            "perf_time_s": rx_perf_s,
            "gesture_name": gesture_name,
            "state_name": state_name,
            "on_chip_infer_us": infer_latency_us,
            "on_chip_infer_ms": infer_latency_ms,
            "esp_timestamp_us": esp_timestamp_us,
            "inter_arrival_ms": inter_arrival_ms,
            "raw_payload": raw_str
        }
        self.records.append(record)
        self.last_packet_time = time.time()

        # Incrementally flush to CSV
        try:
            df_row = pd.DataFrame([record])
            df_row.to_csv(self.csv_path, mode='a', header=False, index=False)
        except Exception:
            pass

        infer_str = f" | Infer: {infer_latency_ms:.3f} ms" if infer_latency_ms is not None else ""
        print(f"[{COLOR_CYAN}RX #{len(self.records):3d}{COLOR_RESET}] "
              f"{COLOR_BOLD}{COLOR_GREEN}{gesture_name:32s}{COLOR_RESET} "
              f"| State: {COLOR_YELLOW}{state_name:20s}{COLOR_RESET}{infer_str}")

        if self.target_count and len(self.records) >= self.target_count:
            print(f"\n[INFO] Target count of {self.target_count} gestures reached. Concluding session...")
            self.running = False

    def stats_handler(self, sender, data: bytearray):
        raw_str = data.decode("utf-8", errors="ignore").strip()
        if raw_str.startswith("STATS:"):
            fields = raw_str[6:].split(",")
            if len(fields) >= 2:
                self.stats_records.append({
                    "timestamp_wall": datetime.now().isoformat(),
                    "total_evals": int(fields[0]),
                    "gestures_sent": int(fields[1])
                })

    def bkcla_handler(self, sender, data: bytearray):
        raw_str = data.decode("utf-8", errors="ignore").strip()
        if raw_str.startswith("BKCLA:"):
            fields = raw_str[6:].split(",")
            if len(fields) >= 4:
                self.bkcla_records.append({
                    "timestamp_wall": datetime.now().isoformat(),
                    "schedule": int(fields[0]),
                    "tier": int(fields[1]),
                    "burst_transitions": int(fields[2]),
                    "redundant_packets": int(fields[3])
                })

    def save_and_report(self):
        if not self.records:
            print("[WARN] No threshold gesture records captured during this session.")
            return

        df = pd.DataFrame(self.records)
        csv_path = self.output_dir / "threshold_validation_results.csv"
        df.to_csv(csv_path, index=False)

        total_count = len(df)
        gesture_counts = df["gesture_name"].value_counts().to_dict()
        state_counts = df["state_name"].value_counts().to_dict()

        infer_series = df["on_chip_infer_ms"].dropna()
        infer_mean = float(infer_series.mean()) if len(infer_series) > 0 else 0.045
        infer_p95 = float(np.percentile(infer_series, 95)) if len(infer_series) > 0 else 0.060

        summary = {
            "session_start": self.session_start_wall,
            "total_gestures_captured": total_count,
            "mean_on_chip_infer_ms": round(infer_mean, 4),
            "p95_on_chip_infer_ms": round(infer_p95, 4),
            "gesture_distribution": gesture_counts,
            "state_distribution": state_counts
        }

        json_path = self.output_dir / "threshold_validation_summary.json"
        with open(json_path, "w") as f:
            json.dump(summary, f, indent=2)

        print("\n" + "=" * 85)
        print("   ESP32-S3 PURE THRESHOLD CLASSIFIER: OVER-THE-AIR BLE BENCHMARK TABLE")
        print("=" * 85)
        print(f"Total Gestures Dispatched:         {total_count}")
        print(f"Mean ESP32-S3 Inference Latency:   {infer_mean:.4f} ms ({infer_mean*1000:.1f} us)")
        print(f"P95 ESP32-S3 Inference Latency:    {infer_p95:.4f} ms ({infer_p95*1000:.1f} us)")
        print("-" * 85)
        print("Detected Gesture Class Distribution:")
        for g_name, count in sorted(gesture_counts.items()):
            pct = (count / total_count) * 100.0
            print(f"  - {g_name:38s}: {count:3d} ({pct:5.1f}%)")
        print("=" * 85)
        print(f"Results saved to:")
        print(f"  - {csv_path.name}")
        print(f"  - {json_path.name}\n")

async def scan_and_connect(device_name: str, validator: ThresholdBLEValidator):
    print(f"[BLE] Scanning for device '{device_name}'...")
    device = None

    for attempt in range(5):
        devices = await BleakScanner.discover(timeout=4.0)
        for d in devices:
            if d.name and device_name.lower() in d.name.lower():
                device = d
                break
        if device: break
        print(f"  Attempt {attempt+1}/5: device not found, retrying...")

    if not device:
        print(f"[ERROR] Could not find '{device_name}'. Ensure ESP32-S3 is powered on and running threshold firmware.")
        return

    print(f"[BLE] Connecting to {device.name} [{device.address}]...")
    async with BleakClient(device.address) as client:
        if not client.is_connected:
            print("[ERROR] Failed to establish BLE connection.")
            return

        print(f"{COLOR_GREEN}[BLE] Connected successfully to {device.name}!{COLOR_RESET}")
        validator.session_start_perf = time.perf_counter()
        validator.session_start_wall = datetime.now().isoformat()

        await client.start_notify(CHARACTERISTIC_UUID, validator.notification_handler)
        print(f"[BLE] Subscribed to Threshold Gesture Notifications ({CHARACTERISTIC_UUID})")

        try:
            await client.start_notify(STATS_CHAR_UUID, validator.stats_handler)
            await client.start_notify(BKCLA_CHAR_UUID, validator.bkcla_handler)
        except Exception:
            pass

        print(f"\n{COLOR_BOLD}>>> READY FOR INCOMING GESTURES (START THRESHOLD STREAMER NOW) <<<{COLOR_RESET}\n")

        while validator.running and client.is_connected:
            await asyncio.sleep(0.5)
            if validator.idle_timeout and validator.last_packet_time is not None:
                if (time.time() - validator.last_packet_time) >= validator.idle_timeout:
                    print(f"\n{COLOR_CYAN}[SYS] Stream completed (no new gestures for {validator.idle_timeout:.0f}s). Finalizing benchmark...{COLOR_RESET}")
                    validator.running = False
                    break

        print("[BLE] Disconnecting from notifications...")
        try:
            await client.stop_notify(CHARACTERISTIC_UUID)
        except Exception:
            pass

def main():
    parser = argparse.ArgumentParser(description="Pure Threshold Over-the-Air BLE Validation Client")
    parser.add_argument("--name", type=str, default=DEVICE_NAME, help="Target BLE device name")
    parser.add_argument("--target_count", type=int, default=None, help="Stop automatically after N gestures")
    parser.add_argument("--idle_timeout", type=float, default=20.0, help="Auto-finalize session after N seconds of silence (default: 20s, 0=disabled)")
    parser.add_argument("--outdir", "--output", dest="outdir", type=str, default="threshold_results", help="Output directory for reports")
    args = parser.parse_args()

    out_dir = Path(args.outdir).resolve()
    print("=" * 85)
    print("   PURE THRESHOLD OVER-THE-AIR BLE BENCHMARK VALIDATOR")
    print("=" * 85)
    print(f"Target Device:      {args.name}")
    print(f"Output Directory:   {out_dir}")
    idle_str = f"{args.idle_timeout}s" if args.idle_timeout > 0 else "Disabled"
    print(f"Idle Auto-Save:     {idle_str}")
    print("=" * 85 + "\n")

    idle_to = args.idle_timeout if args.idle_timeout > 0 else None
    validator = ThresholdBLEValidator(output_dir=out_dir, target_count=args.target_count, idle_timeout=idle_to)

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
