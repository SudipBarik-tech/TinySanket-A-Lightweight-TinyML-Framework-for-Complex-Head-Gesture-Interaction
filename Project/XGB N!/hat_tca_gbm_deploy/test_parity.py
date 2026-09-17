"""
test_parity.py
==============
Validates C code compilation and numerical parity between Python model and C model.
Uses MinGW GCC to compile xgb_model_K59.c into a test executable and evaluates test vectors.
"""

import os
import sys
import json
import subprocess
import numpy as np
import joblib

def run_parity_test():
    base_dir = os.path.dirname(os.path.abspath(__file__))
    art_dir = os.path.join(base_dir, "artifacts")
    fw_dir = os.path.join(base_dir, "firmware", "hat_tca_firmware")

    c_file = os.path.join(fw_dir, "xgb_model_K59.c")
    meta_file = os.path.join(art_dir, "model_metadata_K59.json")
    model_file = os.path.join(art_dir, "xgb_model_K59.joblib")

    if not os.path.exists(c_file):
        raise FileNotFoundError(f"Missing {c_file}")

    print("=" * 70)
    print("TCA-GBM C MODEL COMPILATION & PARITY TEST")
    print("=" * 70)

    # 1. Load Python model and metadata
    py_model = joblib.load(model_file)
    with open(meta_file) as f:
        meta = json.load(f)

    classes = meta["classes"]
    n_classes = len(classes)
    n_features = meta["num_features"]
    print(f"[MODEL] Loaded Python model: {n_features} features, {n_classes} classes")

    # 2. Generate random test vectors and predict with Python
    np.random.seed(42)
    n_samples = 10
    test_inputs = np.random.randn(n_samples, n_features).astype(np.float32)
    py_probs = py_model.predict_proba(test_inputs)
    py_preds = np.argmax(py_probs, axis=1)

    # 3. Create test harness C file
    harness_c = os.path.join(base_dir, "temp_harness.c")
    exe_file = os.path.join(base_dir, "temp_harness.exe")

    lines = [
        "#include <stdio.h>",
        "#include <stdlib.h>",
        "void score(float * input, float * output);",
        "int main() {",
        f"    static const float test_data[{n_samples}][{n_features}] = {{"
    ]
    for row in test_inputs:
        row_str = ", ".join(f"{v:.7e}f" for v in row)
        lines.append(f"        {{ {row_str} }},")
    lines.append("    };")
    lines.append(f"    float output[{n_classes}];")
    lines.append(f"    for (int s = 0; s < {n_samples}; s++) {{")
    lines.append("        score((float*)test_data[s], output);")
    lines.append(f"        for (int c = 0; c < {n_classes}; c++) {{")
    lines.append('            printf("%.8e ", output[c]);')
    lines.append("        }")
    lines.append('        printf("\\n");')
    lines.append("    }")
    lines.append("    return 0;")
    lines.append("}")

    with open(harness_c, "w") as f:
        f.write("\n".join(lines) + "\n")

    # 4. Compile with GCC
    gcc_path = "gcc"
    if os.path.exists(r"C:\MinGW\bin\gcc.exe"):
        gcc_path = r"C:\MinGW\bin\gcc.exe"

    print(f"[COMPILER] Compiling with {gcc_path}...")
    compile_cmd = [gcc_path, "-O3", "-o", exe_file, harness_c, c_file]
    comp_res = subprocess.run(compile_cmd, capture_output=True, text=True)
    if comp_res.returncode != 0:
        raise RuntimeError(f"GCC Compilation failed:\n{comp_res.stderr}")
    print("[COMPILER] Compilation successful!")

    # 5. Execute C test harness
    run_res = subprocess.run([exe_file], capture_output=True, text=True)
    if run_res.returncode != 0:
        raise RuntimeError(f"Execution failed:\n{run_res.stderr}")

    c_lines = run_res.stdout.strip().splitlines()
    c_probs = np.array([[float(v) for v in line.split()] for line in c_lines])
    c_preds = np.argmax(c_probs, axis=1)

    # 6. Verify numerical parity
    diff = np.max(np.abs(py_probs - c_probs))
    print(f"[PARITY] Maximum absolute probability difference: {diff:.6e}")
    if diff >= 1e-4:
        raise ValueError(f"Numerical parity failed! Max diff {diff} >= 1e-4")

    print("[PARITY] Numerical probability parity: PASSED (< 1e-4)")

    # 7. Check argmax match
    if not np.array_equal(py_preds, c_preds):
        raise ValueError(f"Prediction mismatch: Python={py_preds}, C={c_preds}")

    print(f"[PARITY] Class prediction argmax: 100% MATCH across all {n_samples} test vectors!")
    for s in range(min(5, n_samples)):
        print(f"  Sample {s+1}: Predicted = {classes[c_preds[s]]} (P={c_probs[s][c_preds[s]]:.4f})")

    # Cleanup
    try:
        if os.path.exists(harness_c): os.remove(harness_c)
        if os.path.exists(exe_file): os.remove(exe_file)
    except Exception:
        pass

    print("=" * 70)
    print("ALL VERIFICATION CHECKS PASSED!")
    print("=" * 70)

if __name__ == "__main__":
    run_parity_test()
