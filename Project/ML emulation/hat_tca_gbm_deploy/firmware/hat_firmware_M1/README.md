# hat_firmware_M1 - Ablation M1 Firmware
Target: ESP32-S3 (Xtensa LX7 dual core, USB-CDC Native)
Architecture: Variable-Length FSM (Pure Trials) (62 Features)

## Files:
- `hat_firmware_M1.ino`: Main Arduino sketch
- `xgb_model_M1.c` / `.h`: Single-precision C-transpiled XGBoost model
- `scaler_params.h`: Normalization means & scales (62 features)
- `inference_engine.h`: Fast inference evaluator
- `feature_extraction_tca.h`: Physical and phase feature extraction
- `serial_replay_mode.h`: 100Hz binary serial streaming engine
- `class_names.h`: 8 canonical gesture classes

## How to Flash:
1. Open `hat_firmware_M1.ino` in Arduino IDE.
2. Select Board: "ESP32S3 Dev Module".
3. Under Tools, ensure:
   - USB CDC On Boot: "Enabled"
   - Flash Size: "8MB" (or "4MB")
   - Partition Scheme: "Huge APP (3MB No OTA / 1MB SPIFFS)"
4. Click Upload (or use arduino-cli).
