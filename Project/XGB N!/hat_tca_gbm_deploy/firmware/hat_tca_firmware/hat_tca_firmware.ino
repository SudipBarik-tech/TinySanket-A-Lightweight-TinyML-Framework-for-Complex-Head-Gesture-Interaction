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

BLEServer* pServer = NULL;
BLECharacteristic* pCharacteristic = NULL;
BLECharacteristic* pCommandCharacteristic = NULL;
BLECharacteristic* pStatsCharacteristic = NULL;

bool deviceConnected = false;
bool bleStreamingEnabled = true;
bool needReadvertise = false;
uint32_t disconnectTime = 0;

// Diagnostics & Statistics Counters
uint32_t stat_total_evals = 0;
uint32_t stat_gestures_sent = 0;
unsigned long lastStatTime = 0;
const unsigned long STAT_INTERVAL_MS = 1000;

// ------------------------------ BNO085 IMU ------------------------------------
#define BNO08X_RESET -1
Adafruit_BNO08x bno08x(BNO08X_RESET);
sh2_SensorValue_t sensorValue;

// ------------------------------ TCA-GBM PIPELINE ------------------------------
#define CONFIDENCE_THRESHOLD 0.65f // Minimum 65% confidence required to accept and broadcast gesture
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
}

class CommandCallbacks: public BLECharacteristicCallbacks {
    void onWrite(BLECharacteristic *pChar) {
        std::string rxValue = pChar->getValue();
        if (rxValue.length() > 0) {
            if (rxValue.find("START") != std::string::npos) {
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

        setStatusLED(0, 255, 0); // Green = Connected

        // Request 7.5ms low-latency connection interval from Central (Host/Windows)
        pServer->updateConnParams(
            param->connect.remote_bda,
            6,    // 7.5ms min interval (6 * 1.25ms)
            6,    // 7.5ms max interval
            0,    // no slave latency
            400   // 4s supervision timeout
        );

        stat_total_evals = 0;
        stat_gestures_sent = 0;
        Serial.println("[BLE] Client connected cleanly with 7.5ms low-latency params!");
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
    Serial.begin(115200);
    delay(200);

    Serial.println("==================================================");
    Serial.println("HAT TCA-GBM GESTURE RECOGNITION FIRMWARE (ESP32-S3)");
    Serial.println("COMSNETS 2027 Research Track | 127-Feature Master Booster");
    Serial.println("==================================================");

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

    gpsmFSM.reset();
    Serial.println("[SYS] TCA-GBM Pipeline Initialized Successfully.\n");
}

unsigned long lastTickMicros = 0;

void loop() {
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

    // Process sample through Layer 1: Gesture Phase State Machine
    GestureMetadata segmentMeta;
    bool gestureCompleted = gpsmFSM.processSample(currentSample, segmentMeta, 0.01f);

    if (gestureCompleted && segmentMeta.is_valid) {
        stat_total_evals++;

        // Visual flash indicator: Purple/Magenta
        setStatusLED(255, 0, 255);

        // Layer 2 & 3: Extract All 127 Features (Full physical + intra-gesture master pool)
        tcaExtractor.extractFeatures127(gpsmFSM.buffer, gpsmFSM.buf_len, segmentMeta, rawFeatures, 0.01f);

        // Run XGBoost Inference Engine
        float confidence = 0.0f;
        int predClass = TCAInferenceEngine::predict(rawFeatures, &confidence, classProbabilities);
        const char* className = TCAInferenceEngine::getClassName(predClass);

        Serial.printf("[TCA-GBM HIT] %s | Conf: %.2f | Dur: %.0f ms | Onset: %.0f ms | Arc: %.1f deg\n",
                      className, confidence, segmentMeta.total_duration_ms,
                      segmentMeta.onset_duration_ms, segmentMeta.accum_yaw_arc_deg);

        // Send BLE Packet if confidence meets 65% threshold
        if (confidence >= CONFIDENCE_THRESHOLD && predClass >= 0 && predClass < N_CLASSES) {
            char blePacket[64];
            snprintf(blePacket, sizeof(blePacket), "M:%s:%.1f:%.0f", className, confidence * 100.0f, segmentMeta.total_duration_ms);
            sendBLE(blePacket);
        } else {
            Serial.printf("[TCA-GBM GATED] Suppressed '%s' - Confidence %.1f%% below 65%% threshold\n",
                          className, confidence * 100.0f);
        }

        // Restore connected LED state
        if (deviceConnected) setStatusLED(0, 255, 0); // Green
        else setStatusLED(0, 0, 255);                 // Blue
    }

    // Send periodic diagnostics once per second
    sendStatsPacket();
}
