// ============================================================================
// HAT PURE THRESHOLD GESTURE CLASSIFIER - SERIAL REPLAY & BLE FIRMWARE
// ============================================================================
// Hardware Target: ESP32-S3 (Xtensa 32-bit LX7, USB-CDC Native)
// Features:
// 1. 100Hz USB-CDC Serial Replay mode for streaming threshold test datasets from PC
// 2. Position-Velocity Agreement & Return-Bounce Protection Locks (Zero ML)
// 3. 7-State FSM Interaction Engine
// 4. Low-Latency BLE GATT Server ("HAT-PURE-THRESHOLD")
// 5. High-Resolution Microsecond Latency Profiling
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
#include "esp_bt.h"

// Forward-declare BK-CLA Cross-Layer Adaptation Enums & Functions
enum LinkScheduleMode { LINK_SCHEDULE_LOW_POWER = 0, LINK_SCHEDULE_BURST = 1 };
enum LinkRobustnessTier { TIER_PRISTINE = 2, TIER_MODERATE = 1, TIER_DEGRADED = 0 };
void setBLELinkSchedule(LinkScheduleMode mode);
void applyLinkRobustnessTier(LinkRobustnessTier tier);
void setStatusLED(uint8_t r, uint8_t g, uint8_t b);
void sendStatsPacket();

#include "threshold_classifier_engine.h"
#include "threshold_class_names.h"

// ============================================================================
// OPERATIONAL MODE SWITCH:
// Uncomment SERIAL_REPLAY_MODE to stream test datasets from PC via USB-CDC Serial.
// Comment out SERIAL_REPLAY_MODE to use the physical BNO085 IMU over I2C.
// ============================================================================
#define SERIAL_REPLAY_MODE

#ifdef SERIAL_REPLAY_MODE
#include "serial_replay_mode.h"
SerialReplayEngine replayEngine;
#endif

// ------------------------------ PIN CONFIGURATION ---------------------------
#define LED_PIN       21
#define LED_COUNT     1
Adafruit_NeoPixel statusLED(LED_COUNT, LED_PIN, NEO_RGB + NEO_KHZ800);

void setStatusLED(uint8_t r, uint8_t g, uint8_t b) {
    statusLED.setPixelColor(0, statusLED.Color(r, g, b));
    statusLED.show();
}

// ------------------------------ BLE CONFIGURATION ---------------------------
#define DEVICE_NAME         "HAT-PURE-THRESHOLD"
#define SERVICE_UUID        "12345678-1234-1234-1234-123456789012"
#define CHARACTERISTIC_UUID "12345678-1234-1234-1234-123456789013"
#define COMMAND_CHAR_UUID   "0000181E-0000-1000-8000-00805F9B34FB"
#define STATS_CHAR_UUID     "0000181C-0000-1000-8000-00805F9B34FB"
#define BKCLA_CHAR_UUID     "0000181D-0000-1000-8000-00805F9B34FB"

BLEServer* pServer = NULL;
BLECharacteristic* pCharacteristic = NULL;
BLECharacteristic* pCommandCharacteristic = NULL;
BLECharacteristic* pStatsCharacteristic = NULL;
BLECharacteristic* pBKCLACharacteristic = NULL;

bool deviceConnected = false;
bool bleStreamingEnabled = true;
bool needReadvertise = false;
uint32_t disconnectTime = 0;

uint32_t stat_total_evals = 0;
uint32_t stat_gestures_sent = 0;
unsigned long lastStatTime = 0;
const unsigned long STAT_INTERVAL_MS = 1000;

// BK-CLA State
LinkScheduleMode currentSchedule = LINK_SCHEDULE_LOW_POWER;
unsigned long lastKinematicActivityTime = 0;
const unsigned long RESTING_IDLE_TIMEOUT_MS = 1200;
uint8_t connectedClientBDA[6] = {0};

LinkRobustnessTier currentTier = TIER_PRISTINE;
uint8_t packetRedundancyCount = 1;
uint32_t stat_burst_transitions = 0;
uint32_t stat_redundant_packets_sent = 0;

void setBLELinkSchedule(LinkScheduleMode mode) {
    if (!deviceConnected || !pServer) return;
    if (mode == currentSchedule) return;

    if (mode == LINK_SCHEDULE_BURST) {
        pServer->updateConnParams(connectedClientBDA, 6, 6, 0, 400); // 7.5ms interval
        currentSchedule = LINK_SCHEDULE_BURST;
        stat_burst_transitions++;
        Serial.println("[K-DCI] PTC Active Motion -> Link Escalated to BURST (CI=7.5ms, SL=0)");
    } else {
        pServer->updateConnParams(connectedClientBDA, 32, 32, 4, 400); // 40ms interval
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
            Serial.println("[CL-AGR] Tier: PRISTINE (-3dBm, 1x Packet)");
            break;
        case TIER_MODERATE:
            esp_ble_tx_power_set(ESP_BLE_PWR_TYPE_CONN_HDL0, ESP_PWR_LVL_P3); // +3 dBm
            packetRedundancyCount = 2;
            Serial.println("[CL-AGR] Tier: MODERATE (+3dBm, 2x Duplicate)");
            break;
        case TIER_DEGRADED:
            esp_ble_tx_power_set(ESP_BLE_PWR_TYPE_CONN_HDL0, ESP_PWR_LVL_P9); // +9 dBm
            packetRedundancyCount = 3;
            Serial.println("[CL-AGR] Tier: DEGRADED (+9dBm, 3x Triplicate)");
            break;
    }
}

// ------------------------------ BNO085 IMU ----------------------------------
#define BNO08X_RESET -1
Adafruit_BNO08x bno08x(BNO08X_RESET);
sh2_SensorValue_t sensorValue;

SensorSample pendingSample = {};
bool gotAccel = false;
bool gotGyro = false;
bool gotQuat = false;
bool hasInitialSample = false;
unsigned long lastValidSampleTime = 0;

// ------------------------------ CLASSIFIER INSTANCE -------------------------
PureThresholdClassifier classifier;
GestureType prevGesture = GESTURE_RESTING;
InteractionState prevState = STATE_NEUTRAL_IDLE;
unsigned long lastNonRestingTime = 0;
unsigned long ledHoldUntilMs = 0;

void sendBLE(const char* message) {
    if (!deviceConnected || !pCharacteristic || !bleStreamingEnabled) return;
    pCharacteristic->setValue((uint8_t*)message, strlen(message));
    for (uint8_t rep = 0; rep < packetRedundancyCount; rep++) {
        pCharacteristic->notify();
        if (packetRedundancyCount > 1 && rep < packetRedundancyCount - 1) {
            stat_redundant_packets_sent++;
            delay(3);
        }
    }
    stat_gestures_sent++;
}

void sendStatsPacket() {
    if (!deviceConnected || !pStatsCharacteristic) return;
    unsigned long now = millis();
    if (now - lastStatTime < STAT_INTERVAL_MS) return;
    lastStatTime = now;

    char statBuffer[128];
    snprintf(statBuffer, sizeof(statBuffer), "STATS:%lu,%lu,100.0\n", stat_total_evals, stat_gestures_sent);
    pStatsCharacteristic->setValue((uint8_t*)statBuffer, strlen(statBuffer));
    pStatsCharacteristic->notify();

    if (pBKCLACharacteristic && deviceConnected) {
        char bkclaBuffer[64];
        snprintf(bkclaBuffer, sizeof(bkclaBuffer), "BKCLA:%d,%d,%lu,%lu\n",
                 (int)currentSchedule, (int)currentTier,
                 stat_burst_transitions, stat_redundant_packets_sent);
        pBKCLACharacteristic->setValue((uint8_t*)bkclaBuffer, strlen(bkclaBuffer));
        pBKCLACharacteristic->notify();
    }
}

class CommandCallbacks: public BLECharacteristicCallbacks {
    void onWrite(BLECharacteristic *pChar) {
        std::string rxValue = pChar->getValue();
        if (rxValue.length() > 0) {
            if (rxValue[0] == 'Q' && rxValue.length() >= 2) {
                uint8_t qTier = rxValue[1] - '0';
                if (qTier <= 2) applyLinkRobustnessTier((LinkRobustnessTier)qTier);
            } else if (rxValue[0] == 'T' || rxValue[0] == 't' || rxValue[0] == 'R' || rxValue[0] == 'r') {
                classifier.zeroBaseline();
                Serial.println("[BLE CMD] Baseline zeroed (Tare applied)");
            } else if (rxValue.find("START") != std::string::npos) {
                bleStreamingEnabled = true;
                Serial.println("[BLE CMD] Streaming Enabled");
            } else if (rxValue.find("STOP") != std::string::npos) {
                bleStreamingEnabled = false;
                Serial.println("[BLE CMD] Streaming Paused");
            }
        }
    }
};

class MyServerCallbacks: public BLEServerCallbacks {
    void onConnect(BLEServer* pServer, esp_ble_gatts_cb_param_t *param) {
        deviceConnected = true;
        needReadvertise = false;
        BLEDevice::stopAdvertising();
        memcpy(connectedClientBDA, param->connect.remote_bda, 6);
        setStatusLED(0, 255, 0); // Green = Connected

        pServer->updateConnParams(connectedClientBDA, 32, 32, 4, 400);
        currentSchedule = LINK_SCHEDULE_LOW_POWER;
        applyLinkRobustnessTier(TIER_PRISTINE);
        stat_total_evals = 0;
        stat_gestures_sent = 0;
        lastKinematicActivityTime = millis();
        classifier.zeroBaseline();
        Serial.println("[BLE] Client connected. Pure Threshold GATT ready.");
    }

    void onDisconnect(BLEServer* pServer) {
        deviceConnected = false;
        needReadvertise = true;
        disconnectTime = millis();
        setStatusLED(0, 0, 255); // Blue = Advertising
        Serial.println("[BLE] Client disconnected.");
    }
};

bool updateUnifiedIMU(SensorSample &outSample) {
    int eventCount = 0;
    bool readAnyEvent = false;

    while (bno08x.getSensorEvent(&sensorValue) && eventCount < 20) {
        eventCount++;
        readAnyEvent = true;
        switch (sensorValue.sensorId) {
            case SH2_ACCELEROMETER:
                pendingSample.ax = sensorValue.un.accelerometer.x;
                pendingSample.ay = sensorValue.un.accelerometer.y;
                pendingSample.az = sensorValue.un.accelerometer.z;
                gotAccel = true;
                break;
            case SH2_GYROSCOPE_CALIBRATED:
                pendingSample.gx = sensorValue.un.gyroscope.x;
                pendingSample.gy = sensorValue.un.gyroscope.y;
                pendingSample.gz = sensorValue.un.gyroscope.z;
                gotGyro = true;
                break;
            case SH2_GAME_ROTATION_VECTOR:
                pendingSample.qw = sensorValue.un.gameRotationVector.real;
                pendingSample.qx = sensorValue.un.gameRotationVector.i;
                pendingSample.qy = sensorValue.un.gameRotationVector.j;
                pendingSample.qz = sensorValue.un.gameRotationVector.k;
                gotQuat = true;
                break;
        }
    }

    if (readAnyEvent) lastValidSampleTime = millis();
    if (gotAccel && gotGyro && gotQuat) hasInitialSample = true;
    if (!hasInitialSample || !readAnyEvent) return false;

    pendingSample.timestamp_ms = millis();
    outSample = pendingSample;
    return true;
}

void setup() {
#ifdef SERIAL_REPLAY_MODE
    replayEngine.begin();
#else
    Serial.begin(115200);
    delay(200);
    Serial.println("==================================================");
    Serial.println("HAT PURE THRESHOLD GESTURE CLASSIFIER (ESP32-S3)");
    Serial.println("Deterministic Kinematic Rules (Zero ML)");
    Serial.println("==================================================");
#endif

    statusLED.begin();
    statusLED.setBrightness(32);
    setStatusLED(0, 0, 255); // Blue

    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        nvs_flash_erase();
        nvs_flash_init();
    }

    BLEDevice::init(DEVICE_NAME);
    BLEDevice::setMTU(247);

    pServer = BLEDevice::createServer();
    pServer->setCallbacks(new MyServerCallbacks());

    BLEService *pService = pServer->createService(BLEUUID(SERVICE_UUID), 30);

    pCharacteristic = pService->createCharacteristic(
        CHARACTERISTIC_UUID,
        BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_NOTIFY
    );
    pCharacteristic->addDescriptor(new BLE2902());
    pCharacteristic->setValue("M:RESTING:NEUTRAL_IDLE:0:0");

    pCommandCharacteristic = pService->createCharacteristic(
        COMMAND_CHAR_UUID,
        BLECharacteristic::PROPERTY_WRITE
    );
    pCommandCharacteristic->setCallbacks(new CommandCallbacks());

    pStatsCharacteristic = pService->createCharacteristic(
        STATS_CHAR_UUID,
        BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_NOTIFY
    );
    pStatsCharacteristic->addDescriptor(new BLE2902());

    pBKCLACharacteristic = pService->createCharacteristic(
        BKCLA_CHAR_UUID,
        BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_NOTIFY
    );
    pBKCLACharacteristic->addDescriptor(new BLE2902());

    pService->start();

    BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
    pAdvertising->addServiceUUID(SERVICE_UUID);
    pAdvertising->setScanResponse(true);

    BLEAdvertisementData advertisementData;
    advertisementData.setName(DEVICE_NAME);
    advertisementData.setCompleteServices(BLEUUID(SERVICE_UUID));
    pAdvertising->setAdvertisementData(advertisementData);

    BLEDevice::startAdvertising();
    Serial.printf("[BLE] Advertising started cleanly as %s\n", DEVICE_NAME);

#ifndef SERIAL_REPLAY_MODE
    Wire.begin();
    Wire.setClock(400000);
    Wire.setTimeOut(10);
    if (bno08x.begin_I2C()) {
        bno08x.enableReport(SH2_ACCELEROMETER, 10000);
        bno08x.enableReport(SH2_GYROSCOPE_CALIBRATED, 10000);
        bno08x.enableReport(SH2_GAME_ROTATION_VECTOR, 10000);
    }
#endif

    classifier.reset();
    Serial.println("[SYS] Pure Threshold Classifier Initialized Successfully.\n");
}

unsigned long lastTickMicros = 0;
bool wasInResting = true;
uint8_t previousTrialLabel = 0;

void loop() {
#ifdef SERIAL_REPLAY_MODE
    replayEngine.service();
#endif

    if (needReadvertise && !deviceConnected) {
        if (millis() - disconnectTime >= 1500) {
            needReadvertise = false;
            if (!deviceConnected) {
                BLEDevice::startAdvertising();
                Serial.println("[BLE] Re-advertising started cleanly after 1.5s delay!");
            }
        }
    }

    // 100Hz Ticker (10ms interval)
    unsigned long currentMicros = micros();
    if (currentMicros - lastTickMicros < 10000) return;
    lastTickMicros = currentMicros;
    if (lastValidSampleTime == 0) lastValidSampleTime = millis();

    SensorSample currentSample = {};
#ifdef SERIAL_REPLAY_MODE
    uint8_t currentLabel = 0;
    if (!replayEngine.popSample(currentSample, currentLabel)) {
        return; // Awaiting incoming test data from PC
    }

    // Auto-re-tare when transitioning between trials
    if (previousTrialLabel > 0 && currentLabel == 0) {
        classifier.zeroBaseline();
    }
    previousTrialLabel = currentLabel;
#else
    if (!updateUnifiedIMU(currentSample)) {
        return;
    }
#endif

    // Run Pure Threshold Classifier with microsecond profiling
    int64_t t_infer_start = micros();
    GestureType currentGesture = classifier.update(
        currentSample.ax, currentSample.ay, currentSample.az,
        currentSample.gx, currentSample.gy, currentSample.gz,
        currentSample.qx, currentSample.qy, currentSample.qz, currentSample.qw,
        10.0f
    );
    InteractionState currentState = classifier.getCurrentState();
    int64_t t_infer_done = micros();
    uint32_t infer_latency_us = (t_infer_done - t_infer_start)/1000;

    // K-DCI: Pre-warm BLE link to 7.5ms during active movement
    if (currentState != STATE_NEUTRAL_IDLE || currentGesture != GESTURE_RESTING) {
        lastKinematicActivityTime = millis();
        if (currentSchedule != LINK_SCHEDULE_BURST) {
            setBLELinkSchedule(LINK_SCHEDULE_BURST);
        }
    } else if (millis() - lastKinematicActivityTime > RESTING_IDLE_TIMEOUT_MS) {
        if (currentSchedule != LINK_SCHEDULE_LOW_POWER) {
            setBLELinkSchedule(LINK_SCHEDULE_LOW_POWER);
        }
    }

    // Output on non-resting gesture detection or state change
    if (currentGesture != GESTURE_RESTING) {
        stat_total_evals++;
        setStatusLED(255, 0, 255); // Purple = Detected
        ledHoldUntilMs = millis() + 200;

        const char* gName = classifier.getGestureName(currentGesture);
        const char* sName = classifier.getStateName(currentState);

        Serial.printf("[PTC HIT] %s | State: %s | Infer: %lu us\n", gName, sName, (unsigned long)infer_latency_us);

        // Send BLE Packet: M:GESTURE:STATE:INFER_US:TIMESTAMP_US
        char blePacket[96];
        snprintf(blePacket, sizeof(blePacket), "M:%s:%s:%lu:%lu",
                 gName, sName,
                 (unsigned long)infer_latency_us,
                 (unsigned long)(t_infer_done & 0xFFFFFFFF));
        sendBLE(blePacket);

        wasInResting = false;
    } else {
        if (millis() >= ledHoldUntilMs) {
            if (deviceConnected) setStatusLED(0, 255, 0); // Green
            else setStatusLED(0, 0, 255);                 // Blue
        }
        wasInResting = true;
    }

    prevGesture = currentGesture;
    prevState = currentState;

    sendStatsPacket();
}
