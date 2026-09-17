# HAT: Lightweight TinyML Framework for Intelligent Wearable Interaction

[![Target: COMSNETS 2027](https://img.shields.io/badge/Target-COMSNETS%202027-blue.svg)](https://comsnets.org/)
[![Hardware: ESP32-S3 + BNO085](https://img.shields.io/badge/Hardware-ESP32--S3%20%2B%20BNO085-green.svg)]()
[![Model: TCA-GBM](https://img.shields.io/badge/Model-TCA--GBM-orange.svg)]()

Research-grade embedded implementation of **Temporal Context-Augmented Gradient Boosting (TCA-GBM)** for resource-constrained wearable head gesture interaction.

---

## 📖 Overview

Head gesture interaction provides hands-free accessibility and natural interaction in wearable devices (smart glasses, earables, helmets). However, continuous head motion suffers from subtle transitions, involuntary head tremors, and high intra-subject variability.

**HAT** addresses these challenges using a **three-layer embedded architecture**:

1. **Layer 1: Gesture Boundary FSM**: Variable-length segmentation with kinematic inflection bounding to avoid premature splitting of compound gestures.
2. **Layer 2: Intra-Gesture Phase Detector (IGPD)**: Decomposes gestures into ordered submovement primitives (e.g. YAW+, YAW-, PITCH+, PITCH-, INTERNAL_PAUSE, DIAGONAL).
3. **Layer 3: TCA-GBM Classifier**: Gradient boosting tree model fusing 62 physical/kinematic invariants and 65 intra-gesture phase dynamics (127 total descriptors), selected down to Top-59 deployable features for single-precision C deployment (< 250 KB flash) on ESP32-S3.

---

## 🎯 Supported Gestures

- **ANTI_CLOCKWISE_CIRCLE** (↺)
- **CLOCKWISE_CIRCLE** (🔄)
- **PITCH_DOWN** (👇 Double Nod Down)
- **PITCH_UP** (👆 Double Nod Up)
- **RIGHT_TICK** (✅ Checkmark)
- **YAW_LEFT** (👈 Double Turn Left)
- **YAW_RIGHT** (👉 Double Turn Right)
- **Z** (⚡ Z-Stroke)
- *Resting / Neutral* (Dynamic FSM state)

---

## 📂 Repository Structure

`
├── Dataset/                                # Cleaned & raw multi-subject IMU datasets (P1-P30)
│   ├── Combined_HAT_Data_P1_P30/
│   ├── ml_gesture_data_clean_valid/
│   ├── threshold data/
│   └── tta_gesture_data_clean_valid/
├── Project/
│   ├── XGB N!/                             # TCA-GBM model training, ablation suite & artifacts
│   │   ├── hat-xgboost-v2-tca-gbm.py       # Core training & ablation pipeline
│   │   ├── eval_unseen_tta_ablation.py     # Unseen subject evaluation
│   │   ├── hat_tca_gbm_deploy/             # Embedded C firmware & deployment package
│   │   └── plots/                          # Confusion matrices & evaluation plots
│   ├── threshold_emulation/                # Baseline threshold comparison & firmware
│   ├── Pure threshold!/                    # Pure threshold GUI and benchmark
│   ├── ML emulation/                       # Emulation scripts for various ablations (M0-M3)
│   ├── Data Collector/                     # Data logging scripts
│   ├── ble_validator.py                    # Real-time BLE validation
│   └── serial_streamer.py                  # Serial telemetry streamer
├── .gitignore
└── README.md
`

---

## 🚀 Quick Start

### 1. Model Training & Ablations
`ash
cd "Project/XGB N!"
python hat-xgboost-v2-tca-gbm.py
`

### 2. Verify Embedded Parity
Verify numerical equivalence between Python floating-point inference and the compiled single-precision C engine:
`ash
cd "Project/XGB N!/hat_tca_gbm_deploy"
python test_parity.py
`

### 3. Flash ESP32-S3 Firmware
1. Open Project/XGB N!/hat_tca_gbm_deploy/firmware/hat_tca_firmware/hat_tca_firmware.ino in Arduino IDE.
2. Target Board: **ESP32S3 Dev Module**.
3. Flash the firmware via USB. The onboard LED will advertise as HAT-GESTURE-XGB.

### 4. Real-Time Telemetry & Visualizer GUI
`ash
cd "Project/XGB N!/hat_tca_gbm_deploy"
python gesture_display_tca.py
`
Click **Scan & Connect BLE** to observe 60 FPS real-time gesture telemetry, FSM states, and classification confidence.

---

## 📄 Citation / Target Venue
- **Conference**: COMSNETS 2027 (AIoT Track)
- **Framework**: HAT (Lightweight TinyML Framework for Intelligent Wearable Interaction)
