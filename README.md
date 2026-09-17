# 🧢 HAT: Lightweight TinyML Framework for Intelligent Wearable Interaction
### *(Easy-to-Understand Guide for Beginners & Researchers)*

[![Target: COMSNETS 2027](https://img.shields.io/badge/Target-COMSNETS%202027-blue.svg)](https://comsnets.org/)
[![Hardware: ESP32-S3 + BNO085](https://img.shields.io/badge/Hardware-ESP32--S3%20%2B%20BNO085-green.svg)]()
[![Model: TCA-GBM](https://img.shields.io/badge/Model-TCA--GBM-orange.svg)]()
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)]()

---

## 💡 1. What is this project in simple words?

Imagine wearing a normal cap, smart glasses, or headphones with a tiny microchip and motion sensor attached. 

Whenever you move your head — like **nodding up and down**, **turning left or right**, or **drawing a circle or a 'Z' in the air with your head** — the tiny chip instantly understands exactly what gesture you made and sends it via Bluetooth to your mobile phone or computer!

### 🌟 Why is it called "TinyML"?
* **ML (Machine Learning)** usually runs on big supercomputers or sends your data to the cloud over the internet.
* **TinyML** means running smart AI models directly inside a **very small, cheap, coin-sized microchip** (like the ESP32-S3) that runs on a small battery.
* **100% Private & Instant**: Your data never leaves the device, doesn't need internet, and reacts in less than 5 milliseconds!

---

## ❓ 2. Why did we build this? (Real-Life Uses)

1. **♿ Hands-Free Help for Differently-Abled People**: People who cannot use their hands (due to paralysis, ALS, or injury) can easily control an electric wheelchair, navigate a computer mouse, or answer phone calls just by gentle head nods and turns.
2. **🥽 Smart Glasses & Earables**: When walking, jogging, or carrying shopping bags, you can skip music tracks or accept calls with a quick head movement without touching your phone.
3. **🏭 Factory Workers & Surgeons**: In sterile hospital operation rooms or dusty industrial factory floors where hands must stay clean or busy, doctors and technicians can flip digital pages or control machines effortlessly.

---

## 🧩 3. The Big Problem & How HAT Solves It

### The Common Problem:
If you make a simple rule like *"if head turns faster than X speed, trigger an action"*, it fails completely in real life:
* Human heads naturally shake, wobble, and tilt slightly while walking or talking.
* People pause in the middle of a complex movement (like drawing a 'Z' shape).
* Normal threshold programs either miss the gesture or trigger false alarms 50 times an hour!

### Our Solution: The 3-Layer Smart Architecture
To solve this, we created a 3-layer system that works just like the human brain:

`
┌────────────────────────────────────────────────────────────────────────┐
│  STEP 1: Smart Boundary Watchdog (Layer 1 - Gesture FSM)                │
│  Waits patiently. Understands when you actually started moving and     │
│  when you finished, ignoring tiny natural head wobbles & pauses.       │
└───────────────────────────────────┬────────────────────────────────────┘
                                    ▼
┌────────────────────────────────────────────────────────────────────────┐
│  STEP 2: Step-by-Step Movement Breakdown (Layer 2 - Phase Detector)    │
│  Breaks a complex movement into simple pieces:                         │
│  (e.g., For 'Z': Move Right ➔ Pause ➔ Move Diagonal ➔ Move Right)     │
└───────────────────────────────────┬────────────────────────────────────┘
                                    ▼
┌────────────────────────────────────────────────────────────────────────┐
│  STEP 3: Super-Fast AI Brain (Layer 3 - TCA-GBM / Decision Trees)       │
│  A tiny, highly optimized AI model (only ~78 KB in size!) that checks  │
│  65% confidence before confirming: "Yes, that was a Z-gesture!"         │
└────────────────────────────────────────────────────────────────────────┘
`

---

## 🎮 4. Which Head Gestures Does It Recognize?

Here are the 8 active head gestures and 1 rest position:

| # | Gesture Name | How to do it | What it feels like | Example Action |
|---|---|---|---|---|
| 1 | **ANTI_CLOCKWISE_CIRCLE** (↺) | Roll your head counter-clockwise | Drawing a circle to the left | Rewind video / Previous track |
| 2 | **CLOCKWISE_CIRCLE** (🔄) | Roll your head clockwise | Drawing a circle to the right | Forward video / Next track |
| 3 | **PITCH_DOWN** (👇) | Double nod downwards | Saying \"Yes\" firmly twice | Select / Confirm / Click OK |
| 4 | **PITCH_UP** (👆) | Double nod upwards | Looking up twice | Scroll up / Back to top |
| 5 | **RIGHT_TICK** (✅) | Quick down then sharp right-up | Drawing a checkmark (tick) in air | Accept Call / Task Complete |
| 6 | **YAW_LEFT** (👈) | Turn head left twice | Looking over left shoulder twice | Previous page / Turn Left |
| 7 | **YAW_RIGHT** (👉) | Turn head right twice | Looking over right shoulder twice | Next page / Turn Right |
| 8 | **Z** (⚡) | Move right, diagonal left, move right | Tracing the letter 'Z' with nose | Emergency SOS / Special trigger |
| 9 | **Resting / Neutral** (💤) | Keep head straight and still | Normal relaxed posture | No action (Safe idle state) |

---

## 🛠️ 5. Hardware Needed (Low Cost & Easily Available)

You don't need expensive equipment to build this:
1. **ESP32-S3 Development Board** (~₹500 to ₹800 / \–\): A small microcontroller board with built-in Wi-Fi and Bluetooth Low Energy (BLE).
2. **BNO085 9-Axis Motion Sensor** (~₹1,200 to ₹1,800 / \–\): A precision sensor that measures head rotation angles (quaternions), gravity, and angular speed 100 times every second.
3. **4 Connecting Jumper Wires** (I2C: SDA, SCL, 3.3V, GND).
4. **USB Cable or 3.7V LiPo Battery** to power the board.

---

## 📁 6. What is Inside This Repository?

`	ext
HAT-Lightweight-TinyML-Framework/
│
├── 📂 Dataset/                             # Real recorded motion data
│   ├── Combined_HAT_Data_P1_P30/          # Complete collected data from 30 participants (P1 to P30)
│   ├── ml_gesture_data_clean_valid/       # Cleaned & labeled data used for training AI
│   ├── threshold data/                    # Benchmark data for simple baseline comparisons
│   └── tta_gesture_data_clean_valid/      # Unseen user test data (Test-Time Adaptation)
│
├── 📂 Project/                             # All code, models, and tools
│   ├── 📂 XGB N!/                         # AI Model Training & Research
│   │   ├── hat-xgboost-v2-tca-gbm.py      # Main Python script to train the model & generate C code
│   │   ├── eval_unseen_tta_ablation.py    # Tests how well the model works on brand new people
│   │   ├── 📂 hat_tca_gbm_deploy/         # Ready-to-flash C/C++ firmware for ESP32-S3
│   │   │   ├── 📂 firmware/               # Arduino sketch (.ino) & C headers
│   │   │   ├── gesture_display_tca.py     # 60 FPS live GUI screen showing head movements
│   │   │   └── test_parity.py             # Checks that C-code matches Python 100%
│   │   └── 📂 plots/                      # Beautiful graphs & confusion matrix charts
│   │
│   ├── 📂 Pure threshold!/                # Traditional non-AI threshold comparison app
│   ├── 📂 threshold_emulation/            # Replay and benchmark scripts for baseline tests
│   ├── 📂 ML emulation/                   # Model variations (M0, M1, M2, M3)
│   ├── 📂 Data Collector/                 # Arduino code to record new head motion data
│   ├── ble_validator.py                   # Automatic tool to test Bluetooth live response
│   └── serial_streamer.py                 # Live sensor data streamer over USB Cable
│
├── .gitignore                             # Ignores large archives and temp files
└── README.md                              # This document
`

---

## 🚀 7. Step-by-Step Guide: How to Run It

### Step A: View Live Movements on Your Screen (60 FPS Visualizer)
If your ESP32-S3 is running and sending Bluetooth data:
1. Make sure you have Python installed (Python 3.10 to 3.13).
2. Open terminal/PowerShell and go to the deploy directory:
   `ash
   cd "Project/XGB N!/hat_tca_gbm_deploy"
   `
3. Install required packages:
   `ash
   pip install bleak PyQt6 pyqtgraph numpy
   `
4. Run the display application:
   `ash
   python gesture_display_tca.py
   `
5. Click **Scan & Connect BLE**. Move your head, and you will see dynamic cards popup with gesture name, confidence percentage, and duration in real time!

---

### Step B: Flash the Firmware onto the ESP32-S3
1. Download and open the free **Arduino IDE**.
2. Go to Project/XGB N!/hat_tca_gbm_deploy/firmware/hat_tca_firmware/ and open hat_tca_firmware.ino.
3. In Arduino IDE, select your board as **ESP32S3 Dev Module**.
4. Connect the board using USB and click the **Upload (➡️)** button.
5. Once uploaded:
   * The board LED turns **Blue** (meaning: searching for Bluetooth connection).
   * Once your computer or phone connects, the LED turns **Green** (actively classifying gestures at 100 Hz!).

---

### Step C: Train or Tweak the AI Model Yourself
If you want to train the model from scratch on the dataset:
1. Navigate to:
   `ash
   cd "Project/XGB N!"
   `
2. Run the main training script:
   `ash
   python hat-xgboost-v2-tca-gbm.py
   `
3. The script will automatically:
   - Load P1 to P30 dataset files.
   - Extract 127 physical and phase features.
   - Run 5-fold cross-validation.
   - Select the top 59 best features.
   - Output ready-to-use C code (xgb_model_K59.c) for the microcontroller!

---

## 👥 8. About the Dataset (P1 to P30)

* **Participants**: 30 diverse human subjects (P1 to P30), including both male and female users aged between 19 and 55.
* **Recording Conditions**: Seated, standing, and natural head orientations.
* **Sensor Rate**: 100 Hz (100 readings per second from the BNO085 sensor).
* **Signals Tracked**:
  * 3-Axis Angular Velocity (Gyroscope: roll, pitch, yaw)
  * 3-Axis Linear Acceleration (Accelerometer: x, y, z)
  * Absolute 3D Orientation (Quaternions: , q_x, q_y, q_z$)

---

## ❓ 9. Frequently Asked Questions (FAQ)

#### Q1: Can I run this without the physical ESP32 hardware?
**Yes!** You can explore the dataset, train models, inspect confusion matrices, and run 	est_parity.py on any normal laptop or PC with Python.

#### Q2: Why use XGBoost instead of Deep Learning (like CNN or LSTM)?
Deep neural networks are too heavy — they require megabytes of RAM and lots of battery power. Our **TCA-GBM** model takes **under 80 KB of memory**, runs in less than 5 milliseconds on a \ microchip, and still gives state-of-the-art accuracy!

#### Q3: Does it work if a new person wears it without retraining?
**Yes!** The system is tested using strict cross-validation on unseen subjects (Leave-One-Subject-Out and Test-Time Adaptation), meaning it recognizes gestures from people it has never seen before.

---

## 📜 10. Research & Target Venue

* **Target Conference**: **COMSNETS 2027** (AIoT Track)
* **Lead Author / Maintainer**: Sudip Barik ([@SudipBarik-tech](https://github.com/SudipBarik-tech))
* **Topic**: Temporal Context-Augmented Gradient Boosting for Resource-Constrained Wearable Head Gesture Interaction.

---

*⭐ If you find this project useful for your research or DIY wearable project, please consider starring this repository!*
