# HAT TCA-GBM Deployment Package (COMSNETS 2027)

Complete embedded deployment package for **Temporal Context-Augmented Gradient Boosting (TCA-GBM)** for wearable head gesture recognition.

## System Architecture
- **Classifier**: TCA-GBM (Full 127 Features - 62 Physical/Kinematic Invariants + 65 Intra-Gesture Phase Dynamics)
- **Kinematic FSM**: Multi-Stroke Chaining with 500ms Terminal Rest & 500ms Post-Fire Refractory Guard
- **Confidence Gate**: $\ge 65\%$ (0.65f) threshold for false-positive prevention
- **Target Hardware**: ESP32-S3 (Xtensa 32-bit LX7 @ 240 MHz, hardware FPU) + BNO085 9-DoF IMU @ 100Hz
- **BLE Protocol**: 7.5ms low-latency connection interval, rich telemetry packet (\M:<gesture>:<confidence>:<duration>\)

## Folder Structure
\hat_tca_gbm_deploy/
├── firmware/
│   └── hat_tca_firmware/
│       ├── hat_tca_firmware.ino       # ESP32-S3 Arduino sketch with 100Hz BNO085 & BLE
│       ├── feature_extraction_tca.h   # Layer 1 FSM + Layer 2 IGPD + Layer 3 Feature Extractor (127 feats)
│       ├── inference_engine.h         # Scaler + XGBoost evaluation + 65% confidence gating
│       ├── scaler_params.h            # 127-Feature Mean & Scale vectors
│       ├── class_names.h              # 8 TCA-GBM gesture class names
│       ├── feature_names.h            # 127 feature names
│       ├── xgb_model_K59.c            # Single-precision C model (78.7 KB, strictly < 250 KB)
│       ├── xgb_model_K59.h            # Linkage header
│       └── README.md                  # Arduino flashing guide
├── gesture_display_tca.py             # 60 FPS Real-Time BLE visualizer GUI (with live telemetry)
├── test_parity.py                     # C vs Python parity verification script
├── artifacts/                         # Synchronized model binaries and metadata
│   ├── xgb_model_K59.c
│   ├── xgb_model_K59.h
│   ├── xgb_model_K59.joblib
│   ├── scaler_K59.joblib
│   ├── model_metadata_K59.json
│   ├── scaler_params.h
│   └── feature_names.h
└── README.md                          # This documentation
\
## Supported Gesture Classes
1. **ANTI_CLOCKWISE_CIRCLE** (↺ Neon Cyan)
2. **CLOCKWISE_CIRCLE** (🔄 Neon Purple)
3. **PITCH_DOWN** (👇 Neon Red - Double Nod)
4. **PITCH_UP** (👆 Neon Green - Double Nod)
5. **RIGHT_TICK** (✅ Neon Lime)
6. **YAW_LEFT** (👈 Neon Blue - Double Turn)
7. **YAW_RIGHT** (👉 Neon Orange - Double Turn)
8. **Z** (⚡ Neon Yellow)
9. *Resting / Neutral* (💤 Slate Gray - dynamic FSM state)

## Quick Start Guide

### 1. Verify Model Parity
Validate compilation with MinGW GCC and verify numerical parity (< 1e-4 error):
\\ash
python test_parity.py
\
### 2. Flash ESP32-S3 Firmware
1. Open \irmware/hat_tca_firmware/hat_tca_firmware.ino\ in Arduino IDE.
2. Select Board: **ESP32S3 Dev Module**.
3. Connect ESP32-S3 via USB and click **Upload**.
4. LED turns **Blue** (advertising as \HAT-GESTURE-XGB\).

### 3. Launch Real-Time Display GUI
Run the 60 FPS real-time visualizer:
\\ash
python gesture_display_tca.py
\Click **Scan & Connect BLE**. The LED turns **Green**, and live gesture triggers appear with instant visual cards, confidence percentage, duration, and FSM state telemetry.
