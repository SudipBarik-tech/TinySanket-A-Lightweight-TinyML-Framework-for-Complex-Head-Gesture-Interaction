# HAT TCA-GBM Firmware (ESP32-S3 + BNO085)

## Overview
This firmware runs the full **TCA-GBM (Temporal Context-Augmented Gradient Boosting)** model directly on an **ESP32-S3** microcontroller with hardware FPU, coupled with an Adafruit/SparkFun **BNO085 9-DoF IMU** over I2C at 400kHz.

## Hardware Connections
| ESP32-S3 Pin | BNO085 Pin | Description |
| :--- | :--- | :--- |
| **3V3** | VCC | 3.3V Power |
| **GND** | GND | Ground |
| **GPIO 1 (SDA)** / Default SDA | SDA | I2C Data (400 kHz) |
| **GPIO 2 (SCL)** / Default SCL | SCL | I2C Clock |
| **GPIO 21** | DI (NeoPixel) | Onboard WS2812 RGB Status LED |

## Arduino IDE Setup
1. **Board Package**:
   - Install **esp32 by Espressif Systems** (version 2.0.14 or later, or 3.x) via Arduino Board Manager.
   - Select Board: **ESP32S3 Dev Module**.
   - USB CDC On Boot: **Enabled**
   - Flash Size: **4MB (32Mb)** or **8MB**
   - Partition Scheme: **Huge APP (3MB No OTA / 1MB SPIFFS)** or default.
   - PSRAM: **OPI PSRAM** (if board has PSRAM) or **Disabled**.

2. **Required Libraries**:
   - `Adafruit BNO08x` (install via Library Manager)
   - `Adafruit NeoPixel` (install via Library Manager)
   - `ESP32 BLE Arduino` (built into ESP32 board package)

3. **Compilation**:
   - Open `hat_tca_firmware.ino` in Arduino IDE.
   - Click **Verify** to confirm compilation without errors.
   - Connect ESP32-S3 via USB and click **Upload**.
   - Open Serial Monitor at **115200 baud** to monitor initialization and live gesture triggers.

## LED Status Indications
- **Blue**: Initializing or Disconnected (Advertising).
- **Green**: Connected to Host Central over BLE.
- **Magenta Flash**: Gesture detected and evaluated by TCA-GBM.
- **Red**: Hardware error (e.g. BNO085 I2C not detected).
