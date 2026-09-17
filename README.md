# 🧢 TinySanket: A Lightweight TinyML Framework for Complex Head-Gesture Interaction
### *(An Intuitive, Beginner-Friendly Guide with Real Hardware Visuals, Architecture Diagrams & Step-by-Step Instructions)*

[![Target: COMSNETS 2027](https://img.shields.io/badge/Target-COMSNETS%202027-blue.svg)](https://comsnets.org/)
[![Hardware: ESP32-S3 + BNO085](https://img.shields.io/badge/Hardware-ESP32--S3%20%2B%20BNO085-green.svg)]()
[![Model: TCA-GBM](https://img.shields.io/badge/Model-TCA--GBM-orange.svg)]()
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)]()

> **"Sanket" (संकेत / সংকেত)** means **"Sign"** or **"Gesture"** in Sanskrit, Hindi, and Bengali.  
> **TinySanket** brings together **TinyML** (Tiny Machine Learning) and **Sanket** (Head Gestures) to allow hands-free wearable computing for everyone.

---

## 📸 Real Hardware Prototype

The entire TinySanket system is built using compact, low-cost electronic components mounted neatly onto a standard baseball cap:

![TinySanket Hardware Prototype Module and Cap-Mounted System](assets/hardware_prototype.jpg)

### 🔍 Hardware Breakdown:
* **ESP32-S3 Zero**: Ultra-compact 32-bit dual-core microcontroller running the embedded TinyML C code and Bluetooth Low Energy (BLE).
* **BNO085 9-DoF Sensor**: High-precision orientation and inertial measurement unit tracking 3D motion 100 times every second.
* **TP4056 Charging Module**: Built-in USB Type-C battery charger and power regulator.
* **Lithium Battery**: Lightweight rechargeable LiPo cell providing several hours of continuous hands-free operation.
* **Power Slide Switch**: Simple on/off toggle.

---

## 📊 Quick System Snapshot at a Glance

| Feature / Metric | Specification | Simple Explanation (What it means for you) |
|---|---|---|
| **System Name** | **TinySanket** | Lightweight TinyML framework for head-gesture human-computer interaction. |
| **Primary Microchip** | **ESP32-S3 Zero** (240 MHz) | Coin-sized, affordable microchip with hardware floating-point acceleration. |
| **Motion Sensor** | **BNO085** 9-Axis IMU (100 Hz) | Tracks head rotation, tilt, and speed 100 times every second. |
| **AI Classifier** | **TCA-GBM** (Temporal Context XGBoost) | Smart decision-tree model that understands gesture sequences without heavy deep networks. |
| **Model Flash Size** | **78.7 KB** (Single-Precision C code) | Ultra-lightweight! Fits inside virtually any low-cost microcontroller (< 250 KB limit). |
| **Decision Latency** | **< 5 Milliseconds** | Instantaneous. Faster than a human blink (zero lag between motion and action). |
| **Bluetooth Speed** | **7.5 ms BLE Connection Interval** | High-frequency wireless streaming to mobile phones, laptops, and tablets. |
| **Test Accuracy** | **95.93% (Holdout) / 98.87% (Full)** | High recognition accuracy with near-zero false alarms during natural talking or resting. |
| **Active Gestures** | **8 Active Gestures + 1 Rest State** | Nods, head turns, circles, tick marks, and Z-strokes. |

---

## 💡 1. What is TinySanket in Simple Words?

Imagine wearing a smart cap or glasses. Inside the cap, a tiny motion sensor measures how your head turns or tilts. 

Whenever you make an intentional movement:
* **Nodding downwards twice** to answer an incoming phone call,
* **Turning your head right twice** to steer an electric wheelchair,
* **Drawing a checkmark (tick) in the air** to confirm a task or checklist,
* Or **drawing a 'Z' shape** with your head to trigger an emergency SOS alert —

**TinySanket** understands your movement immediately and sends a Bluetooth command to your smartphone, laptop, wheelchair controller, or smart TV.

### 🌟 Why "TinyML"?
* Traditional AI requires heavy servers or sends your private video and sensor data across the internet to the cloud.
* **TinyML runs 100% on the tiny ₹600 chip inside the cap**:
  1. **Zero Internet Needed**: Works seamlessly in rural areas, basements, or outdoor trails.
  2. **Complete Privacy**: Your personal movement data never leaves your device.
  3. **Instant Response**: Reacts in under 5 milliseconds with negligible battery drain.

---

## ❓ 2. Who is TinySanket For? (Real-Life Applications)

| Application Domain | Target Users | How TinySanket Helps |
|---|---|---|
| **♿ Assistive Accessibility** | Paralyzed individuals, ALS patients, amputees | Enables individuals who cannot use their hands to steer an electric wheelchair, control a computer mouse, or type on virtual keyboards using subtle head gestures. |
| **🥽 Smart Glasses & Wearables** | Commuters, cyclists, runners | When carrying grocery bags, riding a bike, or crowded on the Metro, skip music tracks or accept phone calls without reaching into your pocket. |
| **🏥 Healthcare & Surgery** | Surgeons and sterile operating room staff | Doctors can navigate through MRI scans, CT scans, and patient medical charts hands-free without breaking sterile antiseptic protocols. |
| **🏭 Industrial & Hazardous Work** | Factory technicians, miners, construction workers | Workers wearing heavy gloves or carrying tools can easily acknowledge machinery alarms or sign off inspections. |

---

## 🧩 3. System Architecture & How It Works

Human head motion is messy: people tilt their heads while listening, twitch slightly while walking, and pause between strokes. 

To solve this, TinySanket uses a modular **End-to-End Pipeline**:

![TinySanket System Architecture](assets/system_architecture.png)

### The 4 Stages:
1. **Input Signal**: High-frequency 100 Hz 9-DoF IMU data (accelerometer, gyroscope, and rotation quaternions).
2. **Preprocessing**: Low-pass noise filtering and gravity normalization.
3. **Gesture Phase State Machine**: Kinematic boundary watchdog that knows exactly when you start and finish moving, ignoring random head wobbles.
4. **TCA-GBM Model**: Combines hand-crafted kinematic descriptors with Intra-Gesture Phase Dynamics (IGPD) and classifies with an optimized XGBoost engine.

---

## 🧠 4. Detailed Machine Learning Pipeline & Test-Time Adaptation (TTA)

When a gesture is performed, TinySanket extracts **127 multi-scale features** (62 physical descriptors + 65 intra-gesture phase descriptors):

![TinySanket Detailed ML Pipeline and Test-Time Adaptation](assets/ml_pipeline.jpg)

### Smart Confidence Gating & TTA:
* **Confidence Gate ($\tau \ge 65\%$)**: If the AI model is at least 65% confident, the gesture triggers immediately.
* **Test-Time Adaptation (TTA)**: If a new user moves differently and confidence falls below $\tau$, the system cross-references against a local **User Prototype Database** to boost confidence without needing heavy retraining!

---

## 🎮 5. Complete Head Gesture Visual Guide

Below is the complete visual reference showing how each head movement is performed:

![Complete Head Gesture Visual Illustrations](assets/gesture_illustrations.png)

### Supported Gesture Action Mapping:

| Icon | Gesture Name | How to Perform | Intuitive Feeling | Example Real-Life Control |
|:---:|---|---|---|---|
| ↺ | **ANTI_CLOCKWISE_CIRCLE** | Smooth circular roll to the left | Rolling head counter-clockwise | Rewind Video / Previous Track / Volume Down |
| 🔄 | **CLOCKWISE_CIRCLE** | Smooth circular roll to the right | Rolling head clockwise | Fast-Forward / Next Track / Volume Up |
| 👇 | **PITCH_DOWN** | Nod downwards twice | Saying "Yes" firmly | Select / Confirm / Click OK / Accept Call |
| 👆 | **PITCH_UP** | Tilt head upwards twice | Looking up at the ceiling | Scroll Up / Back to Home Screen / Cancel |
| ✅ | **RIGHT_TICK** | Dip down, then sharp flick up-right | Drawing a checkmark in the air | Mark Task Done / Acknowledge Alarm |
| 👈 | **YAW_LEFT** | Turn head left twice | Looking over left shoulder | Previous Page / Turn Wheelchair Left |
| 👉 | **YAW_RIGHT** | Turn head right twice | Looking over right shoulder | Next Page / Turn Wheelchair Right |
| ⚡ | **Z** | Right, diagonal down-left, right | Tracing the letter 'Z' with nose | Emergency SOS Signal / Custom Macro |
| 💤 | **REST / NEUTRAL** | Keep head still in natural posture | Relaxed straight gaze | Idle state (Prevents accidental clicks) |

---

## 📈 6. Experimental Results & Verification

### 1. Scientific Ablation Study
We benchmarked 5 distinct model configurations to prove that each layer is essential:

| Model ID | Configuration Name | Features | Test Accuracy | Weighted F1 | Confusions Avoided |
|:---:|---|:---:|:---:|:---:|---|
| **M0** | Fixed 1.0-second Time Window | 62 | 88.95% | 0.889 | High errors on long multi-stroke gestures (circles & Z) |
| **M1** | Variable-Length FSM Segmentation | 62 | 97.67% | 0.977 | Accurately segments variable-speed gestures |
| **M2** | FSM + Multi-Scale Augmentation | 62 | 94.77% | 0.946 | Robust to fast and slow user head speeds |
| **M3** | Phase Sequence Descriptors Only | 65 | 80.23% | 0.810 | Proves that physical kinematics are also required |
| **M4 (Full)** | **Full TCA-GBM (Kinematics + Phase Dynamics)** | **127 (Top 59)** | **95.93%** | **0.959** | **Best overall generalization on unseen people!** |

### 2. Confusion Matrices Across All Models
Performance comparison across all 8 gestures for M0 through M4:

![Confusion Matrices of All Ablation Models](assets/confusion_matrices.png)

---

### 3. Which Features Matter the Most?
Ranking the most informative features in the 127-feature pool:

![Feature Importance](assets/feature_importance.png)

---

### 4. Verified Numerical Parity: Python vs Embedded C Code
Predictions of the compiled single-precision C model on the ESP32-S3 match Python 32-bit float output with an error strictly **less than 0.0001 (< 1e-4)**:

![C vs Python Parity Verification](assets/c_deployment_parity.png)

---

### 5. Multi-User Generalization (Tested on 30 People P1–P30)
Evaluated across 30 diverse human subjects of different ages, genders, and movement speeds:

![Subject Generalization Across 30 Participants](assets/subject_generalization.png)

---

## 🛠️ 7. Hardware List & Budget

| Component | Description / Specification | Purpose | Approx Cost (INR) | Approx Cost (USD) |
|---|---|---|:---:|:---:|
| **ESP32-S3 Zero** | Dual-core 32-bit Xtensa @ 240 MHz, BLE 5.0 | TinyML execution brain | ₹600 – ₹850 | $7 – $10 |
| **BNO085 IMU Sensor** | 9-Axis sensor with onboard sensor fusion | 3D motion tracking @ 100 Hz | ₹1,400 – ₹1,900 | $17 – $23 |
| **Charging Board** | TP4056 USB Type-C module with battery protection | Power management & charging | ₹50 – ₹80 | $0.60 – $1.00 |
| **LiPo Battery** | 3.7V 300–500mAh Lithium-Polymer cell | Lightweight power source | ₹200 – ₹350 | $2.50 – $4.00 |
| **Cap / Mount** | Standard baseball cap or 3D printed clip | Wearable head mounting | ₹150 – ₹250 | $2.00 – $3.00 |
| **Total Estimated Budget** | | | **~ ₹2,400 – ₹3,400** | **~ $28 – $40** |

---

## 📁 8. Repository Structure

| Directory / File | Contents | Target Audience |
|---|---|---|
| [`Dataset/`](Dataset/) | Cleaned & raw IMU CSV datasets from 30 participants (P1 to P30) | Kinematics researchers & data analysts |
| [`Project/XGB N!/`](Project/XGB%20N!/) | Core training pipeline (`hat-xgboost-v2-tca-gbm.py`), ablations, and plots | ML engineers training or tweaking models |
| [`Project/XGB N!/hat_tca_gbm_deploy/`](Project/XGB%20N!/hat_tca_gbm_deploy/) | Ready-to-flash ESP32-S3 Arduino sketch and C code (`xgb_model_K59.c`) | Embedded developers flashing hardware |
| [`Project/XGB N!/hat_tca_gbm_deploy/gesture_display_tca.py`](Project/XGB%20N!/hat_tca_gbm_deploy/gesture_display_tca.py) | 60 FPS real-time Bluetooth visualizer screen | Anyone wanting to test live head motion on a PC |
| [`Project/threshold_emulation/`](Project/threshold_emulation/) | Baseline threshold comparison scripts | Benchmarking researchers |
| [`assets/`](assets/) | Hardware photos, system diagrams, and high-res result plots | Documentation readers |

---

## 🚀 9. Quick Start Guide

### Step 1: Run the 60 FPS Visualizer GUI on Your Laptop
```bash
cd "Project/XGB N!/hat_tca_gbm_deploy"
pip install bleak PyQt6 pyqtgraph numpy
python gesture_display_tca.py
```
Click **Scan & Connect BLE** to watch live head motions, confidence scores, and FSM states update at 60 frames per second.

---

### Step 2: Flash the ESP32-S3 Firmware
1. Open `Project/XGB N!/hat_tca_gbm_deploy/firmware/hat_tca_firmware/hat_tca_firmware.ino` in Arduino IDE.
2. Select Board: **ESP32S3 Dev Module**.
3. Click **Upload (➡️)** via USB.
4. Onboard LED indicators:
   * 🔵 **Blue**: Broadcasting Bluetooth as `HAT-GESTURE-XGB`.
   * 🟢 **Green**: Connected to PC/mobile, actively inferring gestures at 100 Hz.

---

### Step 3: Train the Model from Scratch (Optional)
```bash
cd "Project/XGB N!"
python hat-xgboost-v2-tca-gbm.py
```
Automatically trains on the P1–P30 dataset, ranks the Top-59 features, and exports optimized C code (`xgb_model_K59.c` and `xgb_model_K59.h`).

---

## ❓ 10. Frequently Asked Questions (FAQ)

#### Q1: Can I try this without buying any hardware?
**Yes!** You can examine all dataset files in `Dataset/`, run the training script, inspect confusion matrices, and run `test_parity.py` on any PC or laptop.

#### Q2: What if someone nods or shakes their head while talking?
The **Gesture Phase State Machine (Layer 1)** continuously watches head velocity and requires an intentional acceleration burst before opening a gesture window. Casual head twitches and speech movements are rejected.

#### Q3: Why not use deep neural networks like CNNs or Transformers?
Transformers and large neural networks require megabytes of memory and take hundreds of milliseconds to compute on microcontrollers. **TCA-GBM** uses **under 80 KB of memory** and completes inference in **under 5 milliseconds**, allowing the wearable to operate for days on a compact battery.

---

## 📜 11. Research & Target Venue

* **Project Name**: **TinySanket**
* **Conference**: **COMSNETS 2027**
* **Lead Researcher**: Sudip Barik ([@SudipBarik-tech](https://github.com/SudipBarik-tech))
* **Paper Title**: *TinySanket: A Lightweight TinyML Framework for Complex Head-Gesture Interaction.*

---

*⭐ If you find TinySanket helpful for your research, university coursework, or assistive project, please consider starring this repository!*
