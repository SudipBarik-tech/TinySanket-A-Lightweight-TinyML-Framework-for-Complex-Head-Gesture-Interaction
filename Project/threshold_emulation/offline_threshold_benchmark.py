#!/usr/bin/env python3
"""
offline_threshold_benchmark.py
==============================
Offline evaluation of the Pure Threshold Gesture Classifier across all 975 CSV trajectories
in 'threshold data' (C:/Users/DELL/Downloads/dhhucygf/threshold data).

Computes accuracy, per-class sensitivity, and confusion matrix without requiring hardware.
"""

import sys
from pathlib import Path
from collections import Counter
import pandas as pd
import numpy as np
from sklearn.metrics import accuracy_score, classification_report, confusion_matrix

BASE_DIR = Path(__file__).resolve().parent
GUI_DIR = BASE_DIR.parent / "Pure threshold!" / "pure_threshold_gui"
DATA_DIR = BASE_DIR.parent / "threshold data"

sys.path.insert(0, str(GUI_DIR))
try:
    from threshold_classifier import ThresholdClassifier
except ImportError as e:
    print(f"[ERROR] Failed to import ThresholdClassifier from {GUI_DIR}: {e}")
    sys.exit(1)

def main():
    print("=" * 85)
    print("   OFFLINE BENCHMARK: PURE THRESHOLD CLASSIFIER ON 'threshold data'")
    print(f"   Dataset Location: {DATA_DIR}")
    print("=" * 85)

    clf = ThresholdClassifier(sample_rate_hz=100.0)
    files = sorted(list(DATA_DIR.glob("*/*/*.csv")))
    print(f"Discovered {len(files)} trajectory CSV files across {len(set(f.parts[-3] for f in files))} classes.\n")

    if not files:
        print("[ERROR] No files found. Check path.")
        return

    y_true = []
    y_pred = []
    results = []

    for idx, f in enumerate(files, start=1):
        true_label = f.parts[-3]
        subject = f.parts[-2]

        try:
            res = clf.classify_file(f)
            pred_label = res['predicted_gesture']
        except Exception as ex:
            pred_label = "ERROR"

        y_true.append(true_label)
        y_pred.append(pred_label)

        results.append({
            "file": f.name,
            "subject": subject,
            "true_gesture": true_label,
            "pred_gesture": pred_label,
            "correct": (true_label == pred_label)
        })

        if idx % 100 == 0 or idx == len(files):
            print(f"  Processed {idx:3d}/{len(files)} files...")

    acc = accuracy_score(y_true, y_pred)
    df_results = pd.DataFrame(results)

    print("\n" + "=" * 85)
    print(f"OVERALL THRESHOLD CLASSIFIER ACCURACY: {acc * 100.0:.2f}% ({sum(df_results['correct'])}/{len(y_true)} correct)")
    print("=" * 85)

    print("\nPER-GESTURE PERFORMANCE BREAKDOWN:")
    for g_name in sorted(set(y_true)):
        sub = df_results[df_results["true_gesture"] == g_name]
        c = sum(sub["correct"])
        tot = len(sub)
        pct = (c / tot) * 100.0 if tot > 0 else 0.0
        print(f"  - {g_name:42s}: {c:3d}/{tot:3d} correct ({pct:5.1f}%)")

    # Save summary
    out_csv = BASE_DIR / "offline_threshold_benchmark_results.csv"
    df_results.to_csv(out_csv, index=False)
    print(f"\n[SAVED] File-by-file results saved to: {out_csv.name}")

if __name__ == "__main__":
    main()
