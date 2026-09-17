# Pure Threshold Gesture Classifier - Hardware-in-the-Loop Emulation

This package provides a completely isolated, standalone environment for streaming and evaluating the **Pure Threshold Classifier (Zero ML)** using recorded threshold gesture data (`threshold data`) on the **ESP32-S3** over 100Hz USB-CDC Serial Replay and Low-Latency BLE.

It is kept completely separate from the XGBoost ML pipeline to avoid any collision or confusion.

---

## Directory Structure

```text
c:\Users\DELL\Downloads\dhhucygf\threshold_emulation\
├── firmware\
│   └── pure_threshold_replay_firmware\
│       ├── pure_threshold_replay_firmware.ino  # Main Arduino sketch (USB CDC + BLE)
│       ├── threshold_classifier_engine.h       # Deterministic kinematic classifier
│       ├── serial_replay_mode.h                # 100Hz binary frame parser
│       └── threshold_class_names.h             # 15 gesture and 7 state names
├── threshold_streamer.py                       # Streams 'threshold data' at 100Hz over USB
├── threshold_ble_validator.py                  # Captures BLE GATT notifications from ESP32
├── offline_threshold_benchmark.py              # Pure Python offline evaluator on threshold CSVs
└── README.md                                   # This instruction manual
```

---

## Dataset
* **Location**: `C:\Users\DELL\Downloads\dhhucygf\threshold data`
* **Contents**: 975 CSV trajectories across 16 subjects (`P1` to `P16`) and 14 classes:
  - `DOUBLE_LEFT_TILT`, `DOUBLE_RIGHT_TILT`
  - `HOLD_HEAD_DOWN`, `HOLD_HEAD_LEFT`, `HOLD_HEAD_RIGHT`, `HOLD_HEAD_UP`
  - `LEFT_TILT_HEAD_MOVEMENT_UP_PITCH_RIGHT_LEFT`
  - `RESTING`
  - `SINGLE_PITCH_DOWN`, `SINGLE_PITCH_UP`
  - `SINGLE_YAW_LEFT`, `SINGLE_YAW_RIGHT`
  - `TILT_HEAD_LEFT`, `TILT_HEAD_RIGHT`

---

## How to Flash & Run (When you are ready to test)

> [!NOTE]
> Per your instructions, **do not run these commands while your ESP32-S3 is busy with another task**. Run them only when you are ready to test the Pure Threshold firmware.

### Step 1: Flash Firmware via Arduino IDE
1. Open `threshold_emulation\firmware\pure_threshold_replay_firmware\pure_threshold_replay_firmware.ino` in Arduino IDE.
2. Select:
   - **Board**: `"ESP32S3 Dev Module"`
   - **USB CDC On Boot**: `"Enabled"`
   - **Flash Size**: `"8MB"` (or `"4MB"`)
   - **Partition Scheme**: `"Huge APP (3MB No OTA / 1MB SPIFFS)"`
   - **Port**: `COM13` (or your ESP32-S3 port)
3. Click **Upload**. Wait until complete.

---

### Step 2: Start the BLE Validator (Terminal 1)
```powershell
cd C:\Users\DELL\Downloads\dhhucygf\threshold_emulation
python threshold_ble_validator.py --outdir threshold_results
```
* Scans and connects to `"HAT-PURE-THRESHOLD"`.
* The ESP32 NeoPixel LED will turn **Green** when connected.

---

### Step 3: Stream Threshold Trajectories (Terminal 2)
```powershell
cd C:\Users\DELL\Downloads\dhhucygf\threshold_emulation
python threshold_streamer.py --port COM13
```

#### Optional Filtering:
* Stream only a specific gesture:
  ```powershell
  python threshold_streamer.py --port COM13 --gesture TILT_HEAD_LEFT
  ```
* Stream only a specific subject:
  ```powershell
  python threshold_streamer.py --port COM13 --subjects P1 P2
  ```
* Limit total trials:
  ```powershell
  python threshold_streamer.py --port COM13 --max_trials 20
  ```

---

### Step 4: Optional Offline Benchmark (No ESP32 required)
To test the threshold classifier logic on the 975 CSV files on your PC without touching the ESP32:
```powershell
cd C:\Users\DELL\Downloads\dhhucygf\threshold_emulation
python offline_threshold_benchmark.py
```
