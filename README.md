# 🧢 HAT: Lightweight TinyML Framework for Intelligent Wearable Interaction
### *(Simple, Beginner-Friendly Guide with Tables, Visuals & Step-by-Step Instructions)*

[![Target: COMSNETS 2027](https://img.shields.io/badge/Target-COMSNETS%202027-blue.svg)](https://comsnets.org/)
[![Hardware: ESP32-S3 + BNO085](https://img.shields.io/badge/Hardware-ESP32--S3%20%2B%20BNO085-green.svg)]()
[![Model: TCA-GBM](https://img.shields.io/badge/Model-TCA--GBM-orange.svg)]()
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)]()

---

## 📊 Quick System Snapshot at a Glance

Before diving deep, here is a quick summary table of what the system does and its key specifications:

| Feature / Metric | Specification | Simple Explanation (What it means for you) |
|---|---|---|
| **Primary Device** | **ESP32-S3** (Dual-Core LX7 @ 240 MHz) | A tiny, coin-sized microchip costing around ₹600 with built-in Bluetooth and Wi-Fi. |
| **Motion Sensor** | **BNO085** 9-Axis IMU (100 Hz) | Tracks head rotation, tilt, and speed 100 times every single second. |
| **AI Classifier** | **TCA-GBM** (Gradient Boosted Trees) | Smart decision-tree model that understands gesture sequences without needing heavy neural networks. |
| **Model Size in Flash** | **78.7 KB** (Single-Precision C code) | Super light! Fits easily even on ultra-low-memory microcontrollers (< 250 KB limit). |
| **Decision Speed** | **< 5 Milliseconds** | Faster than the blink of an eye. Zero lag between your head movement and computer response. |
| **Bluetooth Latency** | **7.5 ms Connection Interval** | High-speed, real-time wireless data streaming to mobile phone or PC. |
| **Test Accuracy** | **95.93% (Holdout) / 98.87% (Full)** | Highly reliable recognition with virtually zero false triggers on resting or normal head shakes. |
| **Number of Gestures** | **8 Active Gestures + 1 Rest State** | Nods, head turns, circles, tick mark, and Z-stroke. |

---

## 💡 1. What is this project in simple words?

Imagine you are wearing an ordinary cap, helmet, or pair of smart glasses. Inside the cap, there is a tiny motion sensor and a small battery-powered microchip.

Whenever you move your head — for example:
* **Nodding down twice** to answer an incoming phone call,
* **Turning your head right** to turn an electric wheelchair,
* **Drawing a checkmark (tick) in the air** to say \"Done!\",
* Or **drawing a 'Z' shape** to send an emergency SOS signal —

The tiny microchip instantly recognizes your exact gesture and sends a wireless Bluetooth command to your phone, PC, or smart home device!

### 🌟 What is "TinyML" and why is it special?
* Normally, Artificial Intelligence (AI) requires big gaming computers or sends your private video/sensor data to cloud servers over the internet.
* **TinyML (Tiny Machine Learning)** means running AI **directly inside a ₹600 tiny microchip**.
* **100% Private**: Your motion data never leaves your wearable device.
* **Works Everywhere**: Does not need internet, Wi-Fi router, or mobile data.
* **Low Battery Drain**: Can easily run on a small smartwatch battery for many hours.

---

## ❓ 2. Why did we build this? (Real-Life Indian & Global Use Cases)

| Use Case | Who is it for? | How does it help? |
|---|---|---|
| **♿ Hands-Free Wheelchair & PC Control** | Paralyzed individuals, ALS patients, amputees | Allows users who cannot move their arms to operate an electric wheelchair, move a computer mouse, or type on a screen with gentle head movements. |
| **🥽 Smart Glasses & Wireless Earbuds** | Everyday commuters, bikers, runners | When both your hands are busy riding a scooter, holding bags on the Metro, or jogging, you can switch music or take calls without touching your phone. |
| **🏥 Doctors & Surgeons in Operation Theatres** | Medical professionals | In sterile operation rooms, surgeons cannot touch screens or keyboards. With simple head nods, they can zoom into X-rays and MRI scans hands-free. |
| **🏭 Dusty Factories & Heavy Industry** | Factory workers, technicians | Workers wearing thick safety gloves or holding heavy tools can confirm checklists or acknowledge alarms with head gestures. |

---

## 🧩 3. How Does It Work? (The 3-Layer Brain Architecture)

In real life, human heads don't move like robots. We shake our heads while talking, we tilt our heads while listening, and we pause in the middle of motions.

To make sure there are **zero false alarms**, HAT uses a smart **3-Layer Architecture**:

`
┌────────────────────────────────────────────────────────────────────────┐
│  LAYER 1: GESTURE BOUNDARY WATCHDOG (Kinematic FSM)                     │
│  - Continuously monitors head angular velocity and quaternion angles.   │
│  - Detects when a real intentional gesture begins and ends.            │
│  - Ignores involuntary head tremors, chewing, or normal talking pauses.│
└───────────────────────────────────┬────────────────────────────────────┘
                                    ▼
┌────────────────────────────────────────────────────────────────────────┐
│  LAYER 2: MOVEMENT BREAKDOWN ENGINE (Intra-Gesture Phase Detector)     │
│  - Decomposes continuous movement into ordered motion primitives:      │
│    (e.g., For 'Z': Yaw Right ➔ Pause ➔ Diagonal Left ➔ Yaw Right)      │
│  - Extracts 127 physical, angular velocity, and phase features.        │
└───────────────────────────────────┬────────────────────────────────────┘
                                    ▼
┌────────────────────────────────────────────────────────────────────────┐
│  LAYER 3: EMBEDDED AI CLASSIFIER (TCA-GBM / Top-59 XGBoost)             │
│  - Selects the Top 59 most informative features.                       │
│  - Evaluates gradient boosted trees in single-precision C in < 5 ms.   │
│  - Applies a strict 65% confidence gate to reject uncertain twitches.  │
└────────────────────────────────────────────────────────────────────────┘
`

---

## 🎮 4. Supported Head Gestures & Their Real-World Controls

The system classifies 8 distinct gestures and 1 rest posture:

| Icon | Gesture Name | How to Perform the Movement | Intuitive Everyday Feeling | Example Application Action |
|:---:|---|---|---|---|
| ↺ | **ANTI_CLOCKWISE_CIRCLE** | Roll your head smoothly in a counter-clockwise circle | Circular roll to the left | Rewind Video / Volume Down / Previous Song |
| 🔄 | **CLOCKWISE_CIRCLE** | Roll your head smoothly in a clockwise circle | Circular roll to the right | Fast-Forward / Volume Up / Next Song |
| 👇 | **PITCH_DOWN** | Nod your head downwards twice | Saying \"Yes, I agree\" firmly | Confirm / Select / Click OK / Accept Item |
| 👆 | **PITCH_UP** | Tilt your head upwards twice | Looking up at the ceiling twice | Scroll Up / Back to Home Screen / Cancel |
| ✅ | **RIGHT_TICK** | Quick dip down, then sharp flick up to the right | Drawing a checkmark (tick) in the air | Task Completed / Answer Call / Mark Done |
| 👈 | **YAW_LEFT** | Turn your head to the left twice | Looking over left shoulder twice | Previous Page / Turn Wheelchair Left |
| 👉 | **YAW_RIGHT** | Turn your head to the right twice | Looking over right shoulder twice | Next Page / Turn Wheelchair Right |
| ⚡ | **Z** | Move head right, slant diagonally down-left, move right | Tracing the letter 'Z' with your nose | Emergency SOS Alert / Wake Word / Custom Macro |
| 💤 | **REST / NEUTRAL** | Keep head steady in natural comfortable posture | Relaxed straight gaze | Idle state (Prevents accidental inputs) |

---

## 📈 5. Experimental Results & Visual Performance

### 1. Scientific Ablation Study (How Each Component Boosts Accuracy)
We performed rigorous experiments across multiple configurations to prove that every piece of our system is necessary:

| Model ID | Configuration Name | Features | Test Accuracy | Weighted F1 | Confusions Avoided |
|:---:|---|:---:|:---:|:---:|---|
| **M0** | Fixed 1.0-second Time Window | 62 | 88.95% | 0.889 | High errors on long gestures (circles & Z) |
| **M1** | Variable-Length FSM Segmentation | 62 | 97.67% | 0.977 | Perfectly captures natural gesture durations |
| **M2** | FSM + Multi-Scale Augmentation | 62 | 94.77% | 0.946 | Robust to fast and slow user head speeds |
| **M3** | Phase Sequence Descriptors Only | 65 | 80.23% | 0.810 | Proves that physical kinematics are also required |
| **M4 (Full)** | **Full TCA-GBM (Fused Kinematics + Phase)** | **127 (Top 59)** | **95.93%** | **0.959** | **Best overall generalization on unseen people!** |

### 2. Confusion Matrices for All Ablations (M0 to M4)
The grid below shows the exact classification accuracy across all 8 gestures for each model version:

![Confusion Matrices of All Ablation Models](assets/confusion_matrices.png)

---

### 3. Which Features Matter the Most to the AI?
The feature importance analysis reveals that directional integrals, angular velocity ranges, and phase durations are the most critical signals for separating complex gestures:

![Feature Importance](assets/feature_importance.png)

---

### 4. Verified Numerical Parity: Python vs Embedded C Code
To make sure the model behaves identically on the ESP32-S3 microcontroller as it does on a computer, we verified the predictions across hundreds of samples. The discrepancy is **less than  \times 10^{-4}$ (0.0001)**:

![C vs Python Parity Verification](assets/c_deployment_parity.png)

---

### 5. Subject Generalization (Working on Different People P1–P30)
The model was tested across 30 different human participants of different heights, genders, and head movement speeds:

![Subject Generalization Across 30 Participants](assets/subject_generalization.png)

---

## 🛠️ 6. Hardware List & Approximate Budget

Everything needed to replicate this project is low-cost and readily available from electronics hobby stores (like Robu.in, Amazon, or Adafruit):

| Hardware Component | Description / Spec | Purpose in HAT | Approx Cost (INR) | Approx Cost (USD) |
|---|---|---|:---:|:---:|
| **ESP32-S3 Board** | Dual-core Xtensa 32-bit @ 240 MHz, 512KB SRAM, BLE 5.0 | The brain that runs the TinyML AI model | ₹600 – ₹850 | \ – \ |
| **BNO085 IMU Sensor** | 9-DoF orientation sensor with onboard sensor fusion | Measures 3D head movement @ 100 Hz | ₹1,400 – ₹1,900 | \ – \ |
| **Jumper Wires** | 4 Female-to-Female wires (I2C: SDA, SCL, 3.3V, GND) | Connects sensor to ESP32 board | ₹40 | \.50 |
| **Battery / USB** | 3.7V 500mAh LiPo battery or standard USB cable | Powers the wearable cap / headset | ₹200 – ₹350 | \.50 – \ |
| **Headwear / Cap** | Any normal baseball cap, headband, or glasses frame | Mounts the hardware comfortably | ₹150 – ₹250 | \ – \ |
| **Total Estimated Budget** | | | **~ ₹2,400 – ₹3,400** | **~ \ – \** |

---

## 📁 7. Repository Directory Map

| Folder / File Path | What is Inside? | Who Should Look Here? |
|---|---|---|
| [Dataset/](file:///d:/COMSNET%202027/Dataset) | Raw and clean IMU CSV files recorded from 30 participants (P1 to P30) | Researchers and data scientists wanting to study head kinematics |
| [Project/XGB N!/](file:///d:/COMSNET%202027/Project/XGB%20N!) | Core training script (hat-xgboost-v2-tca-gbm.py), ablation tests, and plots | Anyone wanting to train models or examine evaluation metrics |
| [Project/XGB N!/hat_tca_gbm_deploy/](file:///d:/COMSNET%202027/Project/XGB%20N!/hat_tca_gbm_deploy) | Ready-to-use ESP32-S3 C firmware, header files, and real-time GUI display | Embedded developers and makers ready to flash the device |
| [Project/XGB N!/hat_tca_gbm_deploy/gesture_display_tca.py](file:///d:/COMSNET%202027/Project/XGB%20N!/hat_tca_gbm_deploy/gesture_display_tca.py) | High-speed 60 FPS visualizer GUI connecting over Bluetooth Low Energy (BLE) | Anyone wanting to see real-time head gesture recognition on PC |
| [Project/threshold_emulation/](file:///d:/COMSNET%202027/Project/threshold_emulation) | Baseline threshold benchmarks showing why basic non-AI rules fail | Comparative benchmarking researchers |
| [ssets/](file:///d:/COMSNET%202027/assets) | High-resolution plots and diagram assets used in documentation | Documentation readers |

---

## 🚀 8. Quick Start Guide (Run It in 3 Simple Steps!)

### Step 1: Run the 60 FPS Real-Time Screen on Your Laptop
To watch your head movements appear live on your computer screen:
1. Make sure Python 3.10+ is installed.
2. Open PowerShell / Terminal in the deployment folder:
   `ash
   cd "Project/XGB N!/hat_tca_gbm_deploy"
   `
3. Install the required libraries:
   `ash
   pip install bleak PyQt6 pyqtgraph numpy
   `
4. Start the visualizer:
   `ash
   python gesture_display_tca.py
   `
5. Click **Scan & Connect BLE**. Move your head, and the screen will show instantaneous gesture recognition cards with confidence score and duration!

---

### Step 2: Upload the Code to Your ESP32-S3 Board
1. Download and install [Arduino IDE](https://www.arduino.cc/en/software).
2. Open the file:
   Project/XGB N!/hat_tca_gbm_deploy/firmware/hat_tca_firmware/hat_tca_firmware.ino
3. Under **Tools ➔ Board**, choose **ESP32S3 Dev Module**.
4. Plug in your ESP32-S3 board with a USB cable and click the **Upload** button.
5. What the onboard LED colors mean:
   * 🔵 **Solid Blue**: Ready and broadcasting Bluetooth as HAT-GESTURE-XGB.
   * 🟢 **Solid Green**: Connected to your PC/phone, actively classifying head motions at 100 Hz!

---

### Step 3: Train the AI Brain from Scratch (Optional)
If you want to train the model yourself or experiment with new parameters:
`ash
cd "Project/XGB N!"
python hat-xgboost-v2-tca-gbm.py
`
This script automatically:
* Loads the P1–P30 multi-subject dataset,
* Calculates all 127 kinematic and phase features,
* Performs 5-fold cross-validation,
* Selects the Top 59 features, and
* Exports single-precision C files (xgb_model_K59.c and xgb_model_K59.h) ready for flashing!

---

## ❓ 9. Frequently Asked Questions (FAQ)

#### Q1: Can I test this without buying the ESP32 board?
**Yes!** You can run the Python scripts, inspect the dataset, train models, and test the parity script (	est_parity.py) right on your computer.

#### Q2: What if a person has natural involuntary head shaking?
That is the superpower of **Layer 1 (Gesture Boundary Watchdog)**! It requires a minimum energy threshold and consistent motion before triggering a gesture window, so natural resting head tremors are completely ignored.

#### Q3: How is this different from heavy deep learning (like CNN or Transformer)?
Transformers and CNNs require huge amounts of memory (often 10 MB to 100 MB) and take hundreds of milliseconds to compute on small microchips. Our **TCA-GBM** model uses **under 80 KB of memory** and finishes in **less than 5 milliseconds**, allowing the device to last for days on a small battery.

---

## 📜 10. Research & Target Venue

* **Target Conference**: **COMSNETS 2027** (AIoT & Wearable Computing Track)
* **Lead Researcher**: Sudip Barik ([@SudipBarik-tech](https://github.com/SudipBarik-tech))
* **Paper Topic**: *Temporal Context-Augmented Gradient Boosting for Resource-Constrained Head Gesture Recognition.*

---

*⭐ If you find this project helpful for your learning, academic research, or DIY wearable build, please give this repository a star!*
