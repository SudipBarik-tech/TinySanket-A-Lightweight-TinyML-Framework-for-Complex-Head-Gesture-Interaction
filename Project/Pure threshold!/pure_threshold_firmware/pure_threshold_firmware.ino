// ============================================================================
// HAT PURE THRESHOLD GESTURE CLASSIFIER FIRMWARE (ESP32-S3 + BNO085)
// ============================================================================
// Features:
// 1. Full 7-State FSM (Neutral, Left/Right Pending, LTHMOV Active, Hold Active)
// 2. Symmetric Double Left & Double Right Tilt Arbitration
// 3. Roll/Pitch/Yaw Return-Bounce Protection Locks
// 4. Zero ML, Zero Mouse Emulation, Deterministic Low-Latency Stream (100 Hz)
// 5. Dual Telemetry: High-Speed USB Serial CDC + Wireless Bluetooth BLE
// ============================================================================

#include <Wire.h>
#include <Adafruit_BNO08x.h>
#include <Adafruit_NeoPixel.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
#include <nvs_flash.h>
#include <math.h>
#include "threshold_classifier_engine.h"

// ----------------------------------------------------------------------------
// PIN CONFIGURATION & HARDWARE
// ----------------------------------------------------------------------------
#define LED_PIN       21
#define LED_COUNT     1
#define BNO08X_RESET  -1

Adafruit_NeoPixel statusLED(LED_COUNT, LED_PIN, NEO_RGB + NEO_KHZ800);
Adafruit_BNO08x bno08x(BNO08X_RESET);
sh2_SensorValue_t sensorValue;

// ----------------------------------------------------------------------------
// BLE GATT SERVER CONFIGURATION
// ----------------------------------------------------------------------------
#define DEVICE_NAME         "HAT-PURE-THRESHOLD"
#define SERVICE_UUID        "12345678-1234-1234-1234-123456789012"
#define CHARACTERISTIC_UUID "12345678-1234-1234-1234-123456789013"

BLEServer* pServer = NULL;
BLECharacteristic* pCharacteristic = NULL;
bool deviceConnected = false;
bool oldDeviceConnected = false;

volatile bool pendingTare = false;

// ==============================================================================
// BK-CLA: K-DCI & CL-AGR FOR PURE THRESHOLD CLASSIFIER
// ==============================================================================
#include "esp_bt.h"

enum LinkScheduleMode { LINK_SCHEDULE_LOW_POWER = 0, LINK_SCHEDULE_BURST = 1 };
LinkScheduleMode currentSchedule = LINK_SCHEDULE_LOW_POWER;
unsigned long lastKinematicActivityTime = 0;
const unsigned long RESTING_IDLE_TIMEOUT_MS = 1200; // 1.2s rest before entering low power
uint8_t connectedClientBDA[6] = {0};

enum LinkRobustnessTier { TIER_PRISTINE = 2, TIER_MODERATE = 1, TIER_DEGRADED = 0 };
LinkRobustnessTier currentTier = TIER_PRISTINE;
uint8_t packetRedundancyCount = 1;

void setBLELinkSchedule(LinkScheduleMode mode) {
    if (!deviceConnected || !pServer) return;
    if (mode == currentSchedule) return;

    if (mode == LINK_SCHEDULE_BURST) {
        pServer->updateConnParams(connectedClientBDA, 6, 6, 0, 400); // 7.5ms Low Latency
        currentSchedule = LINK_SCHEDULE_BURST;
        Serial.println("[K-DCI] PTC Active Motion -> Link Escalated to BURST (CI=7.5ms, SL=0)");
    } else {
        pServer->updateConnParams(connectedClientBDA, 32, 32, 4, 400); // 40ms Low Power
        currentSchedule = LINK_SCHEDULE_LOW_POWER;
        Serial.println("[K-DCI] PTC Neutral Dwell -> Link Stepped Down to LOW-POWER (CI=40ms, SL=4)");
    }
}

void applyLinkRobustnessTier(LinkRobustnessTier tier) {
    currentTier = tier;
    switch (tier) {
        case TIER_PRISTINE:
            esp_ble_tx_power_set(ESP_BLE_PWR_TYPE_CONN_HDL0, ESP_PWR_LVL_N3); // -3 dBm
            packetRedundancyCount = 1;
            break;
        case TIER_MODERATE:
            esp_ble_tx_power_set(ESP_BLE_PWR_TYPE_CONN_HDL0, ESP_PWR_LVL_P3); // +3 dBm
            packetRedundancyCount = 2;
            break;
        case TIER_DEGRADED:
            esp_ble_tx_power_set(ESP_BLE_PWR_TYPE_CONN_HDL0, ESP_PWR_LVL_P9); // +9 dBm (Max)
            packetRedundancyCount = 3;
            break;
    }
}

class MyServerCallbacks: public BLEServerCallbacks {
    void onConnect(BLEServer* pServer, esp_ble_gatts_cb_param_t *param) {
        deviceConnected = true;
        pendingTare = true; // Auto-tare baseline on BLE connection
        memcpy(connectedClientBDA, param->connect.remote_bda, 6);

        // Start in Low-Power K-DCI schedule
        pServer->updateConnParams(connectedClientBDA, 32, 32, 4, 400); // 40ms interval, 4 slave latency
        currentSchedule = LINK_SCHEDULE_LOW_POWER;
        applyLinkRobustnessTier(TIER_PRISTINE);
        lastKinematicActivityTime = millis();
        Serial.println("[BLE] PTC connected. Initialized in Low-Power K-DCI schedule (CI=40ms, SL=4).");
    }
    void onDisconnect(BLEServer* pServer) {
        deviceConnected = false;
    }
};

class MyCharacteristicCallbacks: public BLECharacteristicCallbacks {
    void onWrite(BLECharacteristic *pChar) {
        std::string rxVal = pChar->getValue();
        if (rxVal.length() > 0) {
            char cmd = rxVal[0];
            if (cmd == 'r' || cmd == 'R' || cmd == 't' || cmd == 'T') {
                pendingTare = true;
            } else if (cmd == 'Q' && rxVal.length() >= 2) {
                uint8_t qTier = rxVal[1] - '0';
                if (qTier <= 2) {
                    applyLinkRobustnessTier((LinkRobustnessTier)qTier);
                }
            }
        }
    }
};

// Pure Threshold Classifier Engine Instance
PureThresholdClassifier classifier;

// Timing & State
unsigned long lastSampleTimeUs = 0;
const unsigned long SAMPLE_INTERVAL_US = 10000; // 100 Hz = 10,000 µs
GestureType prevGesture = GESTURE_RESTING;
InteractionState prevState = STATE_NEUTRAL_IDLE;

// ----------------------------------------------------------------------------
// STATUS NEOPIXEL LED & GESTURE HOLD TIMERS
// ----------------------------------------------------------------------------
unsigned long ledHoldUntilMs = 0;
unsigned long bleRestingHoldUntilMs = 0;
bool pendingRestingBLE = false;
InteractionState pendingRestingState = STATE_NEUTRAL_IDLE;

void setStatusLED(uint8_t r, uint8_t g, uint8_t b) {
    statusLED.setPixelColor(0, statusLED.Color(r, g, b));
    statusLED.show();
}

void updateLEDForGesture(GestureType g) {
    if (g != GESTURE_RESTING) {
        ledHoldUntilMs = millis() + 300; // Hold gesture LED color for 300ms
    } else if (millis() < ledHoldUntilMs) {
        return; // Retain current gesture color while hold timer is active
    }

    switch (g) {
        case GESTURE_SINGLE_PITCH_UP:     setStatusLED(255, 140, 0); break;   // Orange
        case GESTURE_SINGLE_PITCH_DOWN:   setStatusLED(255, 69, 0); break;    // Red-Orange
        case GESTURE_SINGLE_YAW_LEFT:     setStatusLED(0, 191, 255); break;   // DeepSkyBlue
        case GESTURE_SINGLE_YAW_RIGHT:    setStatusLED(30, 144, 255); break;  // DodgerBlue
        case GESTURE_TILT_HEAD_LEFT:      setStatusLED(255, 20, 147); break;  // DeepPink
        case GESTURE_TILT_HEAD_RIGHT:     setStatusLED(218, 112, 214); break; // Orchid
        case GESTURE_DOUBLE_LEFT_TILT:    setStatusLED(255, 255, 0); break;   // Yellow
        case GESTURE_DOUBLE_RIGHT_TILT:   setStatusLED(255, 215, 0); break;   // Gold
        case GESTURE_HOLD_HEAD_UP:        setStatusLED(0, 255, 127); break;   // SpringGreen
        case GESTURE_HOLD_HEAD_DOWN:      setStatusLED(46, 139, 87); break;   // SeaGreen
        case GESTURE_HOLD_HEAD_LEFT:      setStatusLED(0, 250, 154); break;   // MediumSpringGreen
        case GESTURE_HOLD_HEAD_RIGHT:     setStatusLED(32, 178, 170); break;  // LightSeaGreen
        case GESTURE_LEFT_TILT_HEAD_MOVEMENT_UP_PITCH_RIGHT_LEFT: setStatusLED(138, 43, 226); break; // BlueViolet
        case GESTURE_RESTING:             setStatusLED(0, 0, 255); break;     // Blue (Resting)
        default:                          setStatusLED(50, 50, 50); break;
    }
}

void sendBLEGesture(InteractionState s, GestureType g) {
    if (!deviceConnected || !pCharacteristic) return;

    // If a discrete non-resting gesture fired:
    if (g != GESTURE_RESTING) {
        pendingRestingBLE = false;
        bleRestingHoldUntilMs = millis() + 150; // Hold for 150ms before allowing RESTING notification
        
        const char* sName = classifier.getStateName(s);
        const char* gName = classifier.getGestureName(g);
        char msg[64];
        snprintf(msg, sizeof(msg), "%s,%s", sName, gName);
        
        pCharacteristic->setValue((uint8_t*)msg, strlen(msg));
        // CL-AGR: Transmit with dynamic burst redundancy (1x, 2x, or 3x) against body-shadowing
        for (uint8_t rep = 0; rep < packetRedundancyCount; rep++) {
            pCharacteristic->notify();
            if (packetRedundancyCount > 1 && rep < packetRedundancyCount - 1) {
                delay(3);
            }
        }
        updateLEDForGesture(g);
        return;
    }

    // If resting, but hold timer hasn't expired, defer sending RESTING notification
    if (millis() < bleRestingHoldUntilMs) {
        pendingRestingBLE = true;
        pendingRestingState = s;
        return;
    }

    if (g == prevGesture && s == prevState) return;
    
    const char* sName = classifier.getStateName(s);
    const char* gName = classifier.getGestureName(g);
    char msg[64];
    snprintf(msg, sizeof(msg), "%s,%s", sName, gName);
    
    pCharacteristic->setValue((uint8_t*)msg, strlen(msg));
    pCharacteristic->notify();
    updateLEDForGesture(g);
}

// ----------------------------------------------------------------------------
// SETUP
// ----------------------------------------------------------------------------
void setup() {
    Serial.begin(115200);
    delay(400);

    statusLED.begin();
    statusLED.setBrightness(32);
    setStatusLED(0, 0, 255); // Blue on boot

    Serial.println("=============================================");
    Serial.println("HAT PURE THRESHOLD CLASSIFIER (ESP32-S3)");
    Serial.println("=============================================");

    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        nvs_flash_erase();
        nvs_flash_init();
    }

    // Initialize BLE
    BLEDevice::init(DEVICE_NAME);
    BLEDevice::setMTU(247);

    pServer = BLEDevice::createServer();
    pServer->setCallbacks(new MyServerCallbacks());

    BLEService *pService = pServer->createService(SERVICE_UUID);
    pCharacteristic = pService->createCharacteristic(
        CHARACTERISTIC_UUID,
        BLECharacteristic::PROPERTY_READ |
        BLECharacteristic::PROPERTY_NOTIFY |
        BLECharacteristic::PROPERTY_WRITE
    );
    pCharacteristic->setCallbacks(new MyCharacteristicCallbacks());
    pCharacteristic->addDescriptor(new BLE2902());
    pCharacteristic->setValue("GESTURE:RESTING");
    pService->start();

    BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
    pAdvertising->addServiceUUID(SERVICE_UUID);
    pAdvertising->setScanResponse(true);
    pAdvertising->setMinPreferred(0x06);

    BLEAdvertisementData advData;
    advData.setName(DEVICE_NAME);
    advData.setCompleteServices(BLEUUID(SERVICE_UUID));
    pAdvertising->setAdvertisementData(advData);

    BLEDevice::startAdvertising();
    Serial.println("[BLE] GATT Advertising started.");

    // Initialize I2C & BNO085
    Wire.begin();
    Wire.setClock(400000);

    if (!bno08x.begin_I2C()) {
        Serial.println("[IMU] Error: BNO085 not detected on I2C!");
        setStatusLED(255, 0, 0); // Solid Red on Error
        while (1) delay(100);
    }

    Serial.println("[IMU] BNO085 initialized successfully.");
    bno08x.enableReport(SH2_GAME_ROTATION_VECTOR, SAMPLE_INTERVAL_US);
    bno08x.enableReport(SH2_GYROSCOPE_CALIBRATED, SAMPLE_INTERVAL_US);
    bno08x.enableReport(SH2_ACCELEROMETER, SAMPLE_INTERVAL_US);

    setStatusLED(0, 255, 0); // Green on Ready
    delay(500);
    setStatusLED(0, 0, 255); // Blue Idle
}

// ----------------------------------------------------------------------------
// MAIN LOOP (100 Hz Streaming & Gesture Processing)
// ----------------------------------------------------------------------------
void loop() {
    if (!deviceConnected && oldDeviceConnected) {
        delay(500);
        pServer->startAdvertising();
        oldDeviceConnected = deviceConnected;
    }
    if (deviceConnected && !oldDeviceConnected) {
        oldDeviceConnected = deviceConnected;
    }

    // Handle deferred RESTING BLE notification after gesture hold
    if (pendingRestingBLE && millis() >= bleRestingHoldUntilMs) {
        pendingRestingBLE = false;
        if (deviceConnected && pCharacteristic) {
            const char* sName = classifier.getStateName(pendingRestingState);
            char msg[64];
            snprintf(msg, sizeof(msg), "%s,RESTING", sName);
            pCharacteristic->setValue((uint8_t*)msg, strlen(msg));
            pCharacteristic->notify();
        }
        prevGesture = GESTURE_RESTING;
        prevState = pendingRestingState;
    }

    // Restore Blue resting LED after hold duration expires
    if (millis() >= ledHoldUntilMs && prevGesture == GESTURE_RESTING) {
        setStatusLED(0, 0, 255);
    }

    if (pendingTare) {
        classifier.zeroBaseline();
        pendingTare = false;
        Serial.println("[SYSTEM] Neutral baseline zeroed (Tare applied).");
    }

    if (Serial.available()) {
        char cmd = Serial.read();
        if (cmd == 'r' || cmd == 'R' || cmd == 't' || cmd == 'T') {
            classifier.zeroBaseline();
            Serial.println("[SYSTEM] Classifier neutral baseline zeroed via Serial.");
        }
    }

    if (bno08x.wasReset()) {
        bno08x.enableReport(SH2_GAME_ROTATION_VECTOR, SAMPLE_INTERVAL_US);
        bno08x.enableReport(SH2_GYROSCOPE_CALIBRATED, SAMPLE_INTERVAL_US);
        bno08x.enableReport(SH2_ACCELEROMETER, SAMPLE_INTERVAL_US);
    }

    if (bno08x.getSensorEvent(&sensorValue)) {
        static float ax = 0.0f, ay = 0.0f, az = 9.8f;
        static float gx = 0.0f, gy = 0.0f, gz = 0.0f;
        static float qi = 0.0f, qj = 0.0f, qk = 0.0f, qw = 1.0f;

        if (sensorValue.sensorId == SH2_ACCELEROMETER) {
            ax = sensorValue.un.accelerometer.x;
            ay = sensorValue.un.accelerometer.y;
            az = sensorValue.un.accelerometer.z;
        }
        else if (sensorValue.sensorId == SH2_GYROSCOPE_CALIBRATED) {
            gx = sensorValue.un.gyroscope.x;
            gy = sensorValue.un.gyroscope.y;
            gz = sensorValue.un.gyroscope.z;
        }
        else if (sensorValue.sensorId == SH2_GAME_ROTATION_VECTOR) {
            qi = sensorValue.un.gameRotationVector.i;
            qj = sensorValue.un.gameRotationVector.j;
            qk = sensorValue.un.gameRotationVector.k;
            qw = sensorValue.un.gameRotationVector.real;

            unsigned long nowUs = micros();
            float dtMs = (nowUs - lastSampleTimeUs) / 1000.0f;
            if (dtMs <= 0.0f || dtMs > 50.0f) dtMs = 10.0f;
            lastSampleTimeUs = nowUs;

            // Run Pure Threshold Classifier Engine
            GestureType currentGesture = classifier.update(ax, ay, az, gx, gy, gz, qi, qj, qk, qw, dtMs);
            InteractionState currentState = classifier.getCurrentState();

            // ==================================================================
            // K-DCI: KINEMATIC PRE-WARMING FOR PTC
            // ==================================================================
            if (currentState != STATE_NEUTRAL_IDLE) {
                lastKinematicActivityTime = millis();
                if (currentSchedule != LINK_SCHEDULE_BURST) {
                    setBLELinkSchedule(LINK_SCHEDULE_BURST);
                }
            } else if (millis() - lastKinematicActivityTime > RESTING_IDLE_TIMEOUT_MS) {
                if (currentSchedule != LINK_SCHEDULE_LOW_POWER) {
                    setBLELinkSchedule(LINK_SCHEDULE_LOW_POWER);
                }
            }

            float filtYaw, filtPitch, filtRoll;
            classifier.getFilteredEuler(filtYaw, filtPitch, filtRoll);

            // 1. High-Speed USB Serial Telemetry Output (Relative Yaw and Pitch for calibrated display)
            Serial.printf("$DATA,%lu,%.2f,%.2f,%.2f,%.3f,%.3f,%.3f,%.1f,%.1f,%.1f,%s,%s\n",
                          millis(), ax, ay, az, gx, gy, gz, 
                          classifier.getRelativeYaw(), 
                          classifier.getRelativePitch(), 
                          filtRoll,
                          classifier.getStateName(currentState),
                          classifier.getGestureName(currentGesture));

            // 2. Wireless BLE Notification
            sendBLEGesture(currentState, currentGesture);

            prevGesture = currentGesture;
            prevState = currentState;
        }
    }
}
