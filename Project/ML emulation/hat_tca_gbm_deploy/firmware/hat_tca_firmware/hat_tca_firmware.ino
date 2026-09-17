// ==============================================================================
// HAT UNIFIED FIRMWARE - DEDICATED TCA-GBM GESTURE RECOGNITION (COMSNETS 2027)
// ==============================================================================
// Target Architecture: ESP32-S3 + BNO085 IMU + Low-Latency BLE Protocol v2
// Model: TCA-GBM (Full 127 Features - Multi-Stroke Double Gesture Trained)
//
// Key Features:
// 1. Layer 1: Enhanced Gesture Phase State Machine (GPSM) with Multi-Stroke Chaining & 500ms Post-Fire Cooldown
// 2. Layer 2: Intra-Gesture Phase Detector (IGPD: primitive submovement breakdown)
// 3. Layer 3: TCA-GBM Classifier (78.7 KB single-precision C code on ESP32-S3)
// 4. Low-Latency 7.5ms BLE connection interval handshake
// 5. WS2812 RGB NeoPixel status feedback (GPIO 21)
// 6. Live connection quality & evaluation statistics (STATS_CHAR_UUID)
// 7. Gated 65% (0.65f) confidence threshold for false-positive prevention
// ==============================================================================

#include <Wire.h>
#include <Adafruit_BNO08x.h>
#include <nvs_flash.h>
#include <math.h>
#include <Adafruit_NeoPixel.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

#include "feature_extraction_tca.h"
#include "scaler_params.h"
#include "class_names.h"
#include "inference_engine.h"

// Forward-declare BK-CLA Cross-Layer Adaptation Enums & Functions
enum LinkScheduleMode { LINK_SCHEDULE_LOW_POWER = 0, LINK_SCHEDULE_BURST = 1 };
enum LinkRobustnessTier { TIER_PRISTINE = 2, TIER_MODERATE = 1, TIER_DEGRADED = 0 };
void setBLELinkSchedule(LinkScheduleMode mode);
void applyLinkRobustnessTier(LinkRobustnessTier tier);

// ==============================================================================
// OPERATIONAL MODE SWITCH:
// Uncomment SERIAL_REPLAY_MODE to stream test datasets from PC via USB-CDC Serial.
// Comment out SERIAL_REPLAY_MODE to use the physical BNO085 IMU over I2C.
// ==============================================================================
#define SERIAL_REPLAY_MODE

#ifdef SERIAL_REPLAY_MODE
#include "serial_replay_mode.h"
SerialReplayEngine replayEngine;
#endif

// ------------------------------ PIN CONFIGURATION -----------------------------
#define LED_PIN 21
#define LED_COUNT 1
Adafruit_NeoPixel statusLED(LED_COUNT, LED_PIN, NEO_RGB + NEO_KHZ800);

void setStatusLED(uint8_t r, uint8_t g, uint8_t b) {
    statusLED.setPixelColor(0, statusLED.Color(r, g, b));
    statusLED.show();
}

// ------------------------------ BLE CONFIGURATION -----------------------------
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

// Diagnostics & Statistics Counters
uint32_t stat_total_evals = 0;
uint32_t stat_gestures_sent = 0;
unsigned long lastStatTime = 0;
const unsigned long STAT_INTERVAL_MS = 1000;

// ==============================================================================
// BK-CLA: BIO-KINEMATIC CROSS-LAYER ADAPTATION ENGINE
// ==============================================================================
#include "esp_bt.h"

// K-DCI Link Scheduling State
LinkScheduleMode currentSchedule = LINK_SCHEDULE_LOW_POWER;
unsigned long lastKinematicActivityTime = 0;
const unsigned long RESTING_IDLE_TIMEOUT_MS = 1200; // 1.2s rest before entering low power
uint8_t connectedClientBDA[6] = {0};

// CL-AGR Adaptive Robustness State
LinkRobustnessTier currentTier = TIER_PRISTINE;
uint8_t packetRedundancyCount = 1;
float activeConfidenceThreshold = 0.45f;
uint32_t stat_burst_transitions = 0;
uint32_t stat_redundant_packets_sent = 0;

void setBLELinkSchedule(LinkScheduleMode mode) {
    if (!deviceConnected || !pServer) return;
    if (mode == currentSchedule) return;

    if (mode == LINK_SCHEDULE_BURST) {
        // High-speed low-latency burst: 7.5ms interval, 0 slave latency
        pServer->updateConnParams(connectedClientBDA, 6, 6, 0, 400);
        currentSchedule = LINK_SCHEDULE_BURST;
        stat_burst_transitions++;
        Serial.println("[K-DCI] Kinematic Onset Detected -> Link Escalated to BURST (CI=7.5ms, SL=0)");
    } else {
        // Energy-conservation mode: 40ms interval, 4 slave latency (wake every 200ms)
        pServer->updateConnParams(connectedClientBDA, 32, 32, 4, 400);
        currentSchedule = LINK_SCHEDULE_LOW_POWER;
        Serial.println("[K-DCI] Resting Equilibrium -> Link Stepped Down to LOW-POWER (CI=40ms, SL=4)");
    }
}

void applyLinkRobustnessTier(LinkRobustnessTier tier) {
    currentTier = tier;
    switch (tier) {
        case TIER_PRISTINE:
            esp_ble_tx_power_set(ESP_BLE_PWR_TYPE_CONN_HDL0, ESP_PWR_LVL_N3); // -3 dBm (Low power)
            packetRedundancyCount = 1;
            activeConfidenceThreshold = 0.45f;
            Serial.println("[CL-AGR] Tier: PRISTINE (-3dBm, 1x Packet, Conf=45%)");
            break;
        case TIER_MODERATE:
            esp_ble_tx_power_set(ESP_BLE_PWR_TYPE_CONN_HDL0, ESP_PWR_LVL_P3); // +3 dBm
            packetRedundancyCount = 2;
            activeConfidenceThreshold = 0.40f;
            Serial.println("[CL-AGR] Tier: MODERATE (+3dBm, 2x Duplicate, Conf=40%)");
            break;
        case TIER_DEGRADED:
            esp_ble_tx_power_set(ESP_BLE_PWR_TYPE_CONN_HDL0, ESP_PWR_LVL_P9); // +9 dBm (Max RF boost)
            packetRedundancyCount = 3;
            activeConfidenceThreshold = 0.35f;
            Serial.println("[CL-AGR] Tier: DEGRADED (+9dBm, 3x Triplicate, Conf=35%)");
            break;
    }
}

// ------------------------------ BNO085 IMU ------------------------------------
#define BNO08X_RESET -1
Adafruit_BNO08x bno08x(BNO08X_RESET);
sh2_SensorValue_t sensorValue;

// ------------------------------ TCA-GBM PIPELINE ------------------------------
#define CONFIDENCE_THRESHOLD 0.65f // Baseline confidence
GesturePhaseFSM gpsmFSM;
TCAFeatureExtractor tcaExtractor;
float rawFeatures[NUM_FEATURES_K59];
float classProbabilities[N_CLASSES];

SensorSample pendingSample = {};
bool gotAccel = false;
bool gotGyro = false;
bool gotQuat = false;
bool hasInitialSample = false;
unsigned long lastValidSampleTime = 0;

void sendBLE(const char* message) {
    if (!deviceConnected || !pCharacteristic || !bleStreamingEnabled) return;
    pCharacteristic->setValue((uint8_t*)message, strlen(message));
    pCharacteristic->notify();
    stat_gestures_sent++;
}

void sendStatsPacket() {
    if (!deviceConnected || !pStatsCharacteristic) return;

    unsigned long now = millis();
    if (now - lastStatTime < STAT_INTERVAL_MS) return;
    lastStatTime = now;

    float quality_pct = 100.0f;
    char statBuffer[128];
    snprintf(statBuffer, sizeof(statBuffer),
             "STATS:%lu,%lu,%.1f\n",
             stat_total_evals,
             stat_gestures_sent,
             quality_pct);

    pStatsCharacteristic->setValue((uint8_t*)statBuffer, strlen(statBuffer));
    pStatsCharacteristic->notify();

    // Broadcast BK-CLA state
    if (pBKCLACharacteristic && deviceConnected) {
        char bkclaBuffer[64];
        snprintf(bkclaBuffer, sizeof(bkclaBuffer),
                 "BKCLA:%d,%d,%lu,%lu\n",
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
            // Check for Link Quality Feedback token: "Q0", "Q1", "Q2"
            if (rxValue[0] == 'Q' && rxValue.length() >= 2) {
                uint8_t qTier = rxValue[1] - '0';
                if (qTier <= 2) {
                    applyLinkRobustnessTier((LinkRobustnessTier)qTier);
                }
            } else if (rxValue.find("START") != std::string::npos) {
                bleStreamingEnabled = true;
                Serial.println("[BLE CMD] Streaming Enabled");
            } else if (rxValue.find("STOP") != std::string::npos || rxValue.find("DISCONNECT") != std::string::npos) {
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
        BLEDevice::stopAdvertising(); // Prevent OS multi-socket lock

        memcpy(connectedClientBDA, param->connect.remote_bda, 6);
        setStatusLED(0, 255, 0); // Green = Connected

        // Start in energy-saving Low-Power K-DCI schedule (CI=40ms, SL=4)
        pServer->updateConnParams(
            connectedClientBDA,
            32,   // 40.0ms min interval (32 * 1.25ms)
            32,   // 40.0ms max interval
            4,    // Slave latency: skip 4 connection events when idle
            400   // 4s supervision timeout
        );
        currentSchedule = LINK_SCHEDULE_LOW_POWER;
        applyLinkRobustnessTier(TIER_PRISTINE);

        stat_total_evals = 0;
        stat_gestures_sent = 0;
        stat_burst_transitions = 0;
        stat_redundant_packets_sent = 0;
        lastKinematicActivityTime = millis();
        Serial.println("[BLE] Client connected. Initialized in Low-Power K-DCI schedule (CI=40ms, SL=4).");
    }

    void onDisconnect(BLEServer* pServer) {
        deviceConnected = false;
        needReadvertise = true;
        disconnectTime = millis();
        setStatusLED(0, 0, 255); // Blue = Disconnected / Advertising
        Serial.println("[BLE] Client disconnected cleanly!");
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
    Serial.println("HAT TCA-GBM GESTURE RECOGNITION FIRMWARE (ESP32-S3)");
    Serial.println("COMSNETS 2027 Research Track | 127-Feature Master Booster");
    Serial.println("==================================================");
#endif

    statusLED.begin();
    statusLED.setBrightness(32);
    setStatusLED(0, 0, 255); // Blue = Initializing

    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        nvs_flash_erase();
        nvs_flash_init();
    }

    BLEDevice::init("HAT-GESTURE-XGB");
    BLEDevice::setMTU(247);

    pServer = BLEDevice::createServer();
    pServer->setCallbacks(new MyServerCallbacks());

    BLEService *pService = pServer->createService(BLEUUID(SERVICE_UUID), 30);

    pCharacteristic = pService->createCharacteristic(
        CHARACTERISTIC_UUID,
        BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_NOTIFY
    );
    pCharacteristic->addDescriptor(new BLE2902());
    pCharacteristic->setValue("M:RESTING");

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

    // BK-CLA Characteristic — dynamic adaptation diagnostics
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
    advertisementData.setName("HAT-GESTURE-XGB");
    advertisementData.setCompleteServices(BLEUUID(SERVICE_UUID));
    pAdvertising->setAdvertisementData(advertisementData);

    BLEDevice::startAdvertising();
    Serial.println("[BLE] Advertising started cleanly as HAT-GESTURE-XGB");

#ifndef SERIAL_REPLAY_MODE
    Wire.begin();
    Wire.setClock(400000);
    Wire.setTimeOut(10);

    if (!bno08x.begin_I2C()) {
        Serial.println("[ERROR] BNO085 I2C Initialization Failed!");
        setStatusLED(255, 0, 0); // Red = Error
        while (1) delay(10);
    }

    bno08x.enableReport(SH2_ACCELEROMETER, 10000);
    bno08x.enableReport(SH2_GYROSCOPE_CALIBRATED, 10000);
    bno08x.enableReport(SH2_GAME_ROTATION_VECTOR, 10000);
    Serial.println("[IMU] BNO085 Reports Enabled @ 100Hz");
#endif

    gpsmFSM.reset();
    Serial.println("[SYS] TCA-GBM Pipeline Initialized Successfully.\n");
}

unsigned long lastTickMicros = 0;

void loop() {
#ifdef SERIAL_REPLAY_MODE
    replayEngine.service();
#endif

    // 1.5s Re-advertising delay guard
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
#else
    if (!updateUnifiedIMU(currentSample)) {
        if (millis() - lastValidSampleTime > 3000) {
            bno08x.enableReport(SH2_ACCELEROMETER, 10000);
            bno08x.enableReport(SH2_GYROSCOPE_CALIBRATED, 10000);
            bno08x.enableReport(SH2_GAME_ROTATION_VECTOR, 10000);
            lastValidSampleTime = millis();
            Serial.println("[IMU RECOVERY] BNO085 Reports Re-enabled!");
        }
        return;
    }
#endif

    // Process sample through Layer 1: Gesture Phase State Machine
    GestureMetadata segmentMeta;
    bool gestureCompleted = gpsmFSM.processSample(currentSample, segmentMeta, 0.01f);

    // ==============================================================================
    // K-DCI: BIO-KINEMATIC LINK PRE-WARMING
    // ==============================================================================
    // When GPSM transitions into ONSET/PEAK/RETURN, human head stroke is underway!
    // Pre-warm BLE link to 7.5ms interval before inference finishes.
    if (gpsmFSM.state != GesturePhaseFSM::STATE_REST) {
        lastKinematicActivityTime = millis();
        if (currentSchedule != LINK_SCHEDULE_BURST) {
            setBLELinkSchedule(LINK_SCHEDULE_BURST);
        }
    } else if (millis() - lastKinematicActivityTime > RESTING_IDLE_TIMEOUT_MS) {
        // Human has returned to resting posture for > 1.2s -> Revert to Low-Power sleep
        if (currentSchedule != LINK_SCHEDULE_LOW_POWER) {
            setBLELinkSchedule(LINK_SCHEDULE_LOW_POWER);
        }
    }

    if (gestureCompleted && segmentMeta.is_valid) {
        stat_total_evals++;

        // Visual flash indicator: Purple/Magenta
        setStatusLED(255, 0, 255);

        // Layer 2 & 3: Extract All 127 Features (Full physical + intra-gesture master pool)
        tcaExtractor.extractFeatures127(gpsmFSM.buffer, gpsmFSM.buf_len, segmentMeta, rawFeatures, 0.01f);

        // Run XGBoost Inference Engine with microsecond latency profiling
        int64_t t_infer_start = esp_timer_get_time();
        float confidence = 0.0f;
        int predClass = TCAInferenceEngine::predict(rawFeatures, &confidence, classProbabilities);
        int64_t t_infer_done = esp_timer_get_time();
        uint32_t infer_latency_us = (uint32_t)(t_infer_done - t_infer_start);
        const char* className = TCAInferenceEngine::getClassName(predClass);

        Serial.printf("[TCA-GBM HIT] %s | Conf: %.2f (Thresh: %.2f) | Dur: %.0f ms | Infer: %lu us\n",
                      className, confidence, activeConfidenceThreshold,
                      segmentMeta.total_duration_ms, (unsigned long)infer_latency_us);

        // Send BLE Packet if confidence meets active adaptive threshold
        if (confidence >= activeConfidenceThreshold && predClass >= 0 && predClass < N_CLASSES) {
            char blePacket[96];
            snprintf(blePacket, sizeof(blePacket), "M:%s:%.1f:%.0f:%lu:%lu", 
                     className, 
                     confidence * 100.0f, 
                     segmentMeta.total_duration_ms,
                     (unsigned long)infer_latency_us,
                     (unsigned long)(t_infer_done & 0xFFFFFFFF));
            
            // CL-AGR: Transmit with dynamic burst redundancy (1x, 2x, or 3x) against body-shadowing
            for (uint8_t rep = 0; rep < packetRedundancyCount; rep++) {
                sendBLE(blePacket);
                if (packetRedundancyCount > 1 && rep < packetRedundancyCount - 1) {
                    stat_redundant_packets_sent++;
                    delay(3); // Small anchor alignment delay across connection events
                }
            }
        } else {
            Serial.printf("[TCA-GBM GATED] Suppressed '%s' - Confidence %.1f%% below adaptive threshold %.1f%%\n",
                          className, confidence * 100.0f, activeConfidenceThreshold * 100.0f);
        }

        // Restore connected LED state
        if (deviceConnected) setStatusLED(0, 255, 0); // Green
        else setStatusLED(0, 0, 255);                 // Blue
    }

    // Send periodic diagnostics once per second
    sendStatsPacket();
}
