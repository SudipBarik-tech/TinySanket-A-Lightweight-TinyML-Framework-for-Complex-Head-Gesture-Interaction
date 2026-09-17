# hat_firmware_M3 - Ablation M3 Firmware
Target: ESP32-S3 (Xtensa LX7 dual core, USB-CDC Native)
Architecture: Sequence-Only IGTC Tokens (65 Features)

## Files:
- `hat_firmware_M3.ino`: Main Arduino sketch
- `xgb_model_M3.c` / `.h`: Single-precision C-transpiled XGBoost model
- `scaler_params.h`: Normalization means & scales (65 features)
- `inference_engine.h`: Fast inference evaluator
- `feature_extraction_tca.h`: Physical and phase feature extraction
- `serial_replay_mode.h`: 100Hz binary serial streaming engine
- `class_names.h`: 8 canonical gesture classes

## How to Flash:
1. Open `hat_firmware_M3.ino` in Arduino IDE.
2. Select Board: "ESP32S3 Dev Module".
3. Under Tools, ensure:
   - USB CDC On Boot: "Enabled"
   - Flash Size: "8MB" (or "4MB")
   - Partition Scheme: "Huge APP (3MB No OTA / 1MB SPIFFS)"
4. Click Upload (or use arduino-cli).
