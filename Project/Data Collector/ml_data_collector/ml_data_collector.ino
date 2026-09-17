// ============================================================
// ML GESTURE DATA COLLECTOR - CONTINUOUS STREAMING MODE
// ESP32 + BNO085 + BLE
// ============================================================
// Purpose: Stream raw IMU data for ML training data collection
// Data Format: ax,ay,az,gx,gy,gz,mx,my,mz,qi,qj,qk,qw,timestamp_ms,fresh_flags
// fresh_flags: 4-bit field (bit3=accel, bit2=gyro, bit1=mag, bit0=quat)
//              All bits = 1 (value 15) means ALL channels freshly updated this packet.
//              Any bit = 0 means that channel is carrying a repeated (stale) value.
// ============================================================

#include <Wire.h>
#include <Adafruit_BNO08x.h>
#include <nvs_flash.h>
#include <Adafruit_NeoPixel.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

// ============================================================
// LED CONFIGURATION
// ============================================================
#define LED_PIN 21
#define LED_COUNT 1
Adafruit_NeoPixel statusLED(LED_COUNT, LED_PIN, NEO_RGB + NEO_KHZ800);

// ============================================================
// BLE CONFIGURATION
// ============================================================
#define SERVICE_UUID        "12345678-1234-1234-1234-123456789012"
#define DATA_CHAR_UUID      "0000181A-0000-1000-8000-00805F9B34FB"  // Data streaming
#define CMD_CHAR_UUID       "0000181B-0000-1000-8000-00805F9B34FB"  // Commands
#define STATS_CHAR_UUID     "0000181C-0000-1000-8000-00805F9B34FB"  // Stats / diagnostics

BLEServer* pServer = NULL;
BLECharacteristic* pDataCharacteristic = NULL;
BLECharacteristic* pCmdCharacteristic  = NULL;
BLECharacteristic* pStatsCharacteristic = NULL;
bool deviceConnected = false;

// ============================================================
// IMU SENSOR
// ============================================================
#define BNO08X_RESET -1
Adafruit_BNO08x bno08x(BNO08X_RESET);
sh2_SensorValue_t sensorValue;

// ============================================================
// SAMPLING CONFIGURATION - FIXED FOR STABLE 100Hz
// ============================================================
const int    IMU_REPORT_INTERVAL_US = 10000;   // 10ms = 100Hz
const unsigned long SEND_INTERVAL_US = 10000;  // 10000 us = 100Hz (micros precision)
unsigned long lastSendTime = 0;

// ============================================================
// DATA BUFFERS
// ============================================================
float accel_x = 0, accel_y = 0, accel_z = 0;
float gyro_x  = 0, gyro_y  = 0, gyro_z  = 0;
float mag_x   = 0, mag_y   = 0, mag_z   = 0;
float quat_i  = 0, quat_j  = 0, quat_k  = 0, quat_w = 1.0;

// ============================================================
// STALE DATA DETECTION
// Each flag is SET (1) when the BNO085 delivers a new event,
// and CLEARED (0) after the value is included in a sent packet.
// fresh_flags bits: bit3=accel  bit2=gyro  bit1=mag  bit0=quat
// ============================================================
uint8_t fresh_accel = 0;
uint8_t fresh_gyro  = 0;
uint8_t fresh_mag   = 0;
uint8_t fresh_quat  = 0;

// ============================================================
// PACKET STATISTICS
// Sent to Python so the GUI can display total sent, stale count,
// and compute % packet quality without any extra Python logic.
// ============================================================
uint32_t stat_total_sent  = 0;  // All packets sent (fresh + stale)
uint32_t stat_stale_sent  = 0;  // Packets where ANY channel was stale
uint32_t stat_fully_fresh = 0;  // Packets where ALL channels were fresh

// Stats broadcast interval: once per second
unsigned long lastStatTime = 0;
const unsigned long STAT_INTERVAL_MS = 1000;

// BLE Connection State & Disconnect Delay Guard
bool needReadvertise = false;
uint32_t disconnectTime = 0;

// ============================================================
// BLE CALLBACKS
// ============================================================
class ServerCallbacks: public BLEServerCallbacks {
    void onConnect(BLEServer* pServer, esp_ble_gatts_cb_param_t *param) {
        deviceConnected = true;
        needReadvertise = false;
        BLEDevice::stopAdvertising(); // Stop advertising on connect to prevent Windows OS multi-socket lock

        statusLED.setPixelColor(0, statusLED.Color(0, 255, 0));  // Green = Connected
        statusLED.show();

        // Request low latency connection (7.5ms interval)
        pServer->updateConnParams(
            param->connect.remote_bda,
            6,    // 7.5ms min interval
            6,    // 7.5ms max interval
            0,    // no slave latency
            400   // 4s supervision timeout
        );

        // Reset statistics on each new connection
        stat_total_sent  = 0;
        stat_stale_sent  = 0;
        stat_fully_fresh = 0;

        Serial.println("[BLE] Client connected cleanly!");
    }

    void onDisconnect(BLEServer* pServer) {
        deviceConnected = false;
        needReadvertise = true;
        disconnectTime = millis();
        statusLED.setPixelColor(0, statusLED.Color(0, 0, 255));  // Blue = Disconnected
        statusLED.show();
        Serial.println("[BLE] Client disconnected cleanly!");
    }
};

// Command characteristic callback
class CmdCallbacks: public BLECharacteristicCallbacks {
    void onWrite(BLECharacteristic *pCharacteristic) {
        std::string value = pCharacteristic->getValue();
        if (value.length() > 0) {
            Serial.print("[CMD] Received: ");
            Serial.println(value.c_str());

            if (value == "CAL") {
                // Calibration acknowledge
                statusLED.setPixelColor(0, statusLED.Color(255, 255, 0));  // Yellow
                statusLED.show();
                delay(100);
                statusLED.setPixelColor(0, statusLED.Color(0, 255, 0));
                statusLED.show();
                Serial.println("[IMU] Calibration acknowledged");
            }

            if (value == "RESET_STATS") {
                // Python can request a stats reset mid-session
                stat_total_sent  = 0;
                stat_stale_sent  = 0;
                stat_fully_fresh = 0;
                Serial.println("[STATS] Counters reset by host");
            }
        }
    }
};

// ============================================================
// SETUP
// ============================================================
void setup() {
    Serial.begin(115200);

    // Initialize LED
    statusLED.begin();
    statusLED.setBrightness(32);
    statusLED.setPixelColor(0, statusLED.Color(0, 0, 255));  // Blue = Starting
    statusLED.show();

    Serial.println("========================================");
    Serial.println("ML GESTURE DATA COLLECTOR v2");
    Serial.println("Changes: stale-data flags, stats char");
    Serial.println("========================================");

    // Initialize NVS
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        nvs_flash_erase();
        nvs_flash_init();
    }

    // Initialize BLE
    BLEDevice::init("HAT-ML-COLLECTOR");
    BLEDevice::setMTU(247);

    pServer = BLEDevice::createServer();
    pServer->setCallbacks(new ServerCallbacks());

    // Create BLE Service
    BLEService *pService = pServer->createService(BLEUUID(SERVICE_UUID), 30);

    // Data characteristic — sensor stream
    pDataCharacteristic = pService->createCharacteristic(
        DATA_CHAR_UUID,
        BLECharacteristic::PROPERTY_READ |
        BLECharacteristic::PROPERTY_NOTIFY
    );
    pDataCharacteristic->addDescriptor(new BLE2902());

    // Command characteristic — receive commands from host
    pCmdCharacteristic = pService->createCharacteristic(
        CMD_CHAR_UUID,
        BLECharacteristic::PROPERTY_WRITE
    );
    pCmdCharacteristic->setCallbacks(new CmdCallbacks());

    // Stats characteristic — periodic quality diagnostics (notifiable)
    pStatsCharacteristic = pService->createCharacteristic(
        STATS_CHAR_UUID,
        BLECharacteristic::PROPERTY_READ |
        BLECharacteristic::PROPERTY_NOTIFY
    );
    pStatsCharacteristic->addDescriptor(new BLE2902());

    pService->start();

    // Setup advertising
    BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
    pAdvertising->addServiceUUID(SERVICE_UUID);
    pAdvertising->setScanResponse(true);

    BLEAdvertisementData advertisementData;
    advertisementData.setName("HAT-ML-COLLECTOR");
    advertisementData.setCompleteServices(BLEUUID(SERVICE_UUID));
    pAdvertising->setAdvertisementData(advertisementData);

    BLEDevice::startAdvertising();
    Serial.println("[BLE] Advertising as: HAT-ML-COLLECTOR");

    // Initialize I2C
    Wire.begin();
    Wire.setClock(400000);

    // Initialize IMU
    if (!bno08x.begin_I2C()) {
        Serial.println("[ERROR] BNO085 NOT FOUND!");
        statusLED.setPixelColor(0, statusLED.Color(255, 0, 0));  // Red = Error
        statusLED.show();
        while (1) delay(10);
    }

    enableIMUReports();

    Serial.println("[IMU] BNO085 initialized — Streaming mode active");
    Serial.println("[SYSTEM] Ready for data collection!");
    Serial.println("Data format: ax,ay,az,gx,gy,gz,qi,qj,qk,qw,ts_ms,fresh_flags");
    Serial.println("fresh_flags: 7=all motion fresh (Accel+Gyro+Quat), <7=some channels stale");
    Serial.println("========================================");
}

// ============================================================
// ENABLE IMU REPORTS (called at init and after sensor reset)
// ============================================================
void enableIMUReports() {
    bno08x.enableReport(SH2_ACCELEROMETER,        IMU_REPORT_INTERVAL_US);
    bno08x.enableReport(SH2_GYROSCOPE_CALIBRATED, IMU_REPORT_INTERVAL_US);
    bno08x.enableReport(SH2_GAME_ROTATION_VECTOR, IMU_REPORT_INTERVAL_US);
    // Magnetometer disabled to maximize I2C bandwidth and Quaternion 100Hz output
}

// ============================================================
// UPDATE IMU DATA
// Each sensor type sets its own fresh flag when updated.
// ============================================================
void updateIMUData() {
    if (bno08x.wasReset()) {
        Serial.println("[IMU] Sensor reset detected — reinitializing...");
        enableIMUReports();
        fresh_accel = fresh_gyro = fresh_quat = 0;
    }

    // Drain all available events this loop cycle (non-blocking)
    while (bno08x.getSensorEvent(&sensorValue)) {
        switch (sensorValue.sensorId) {
            case SH2_ACCELEROMETER:
                accel_x = sensorValue.un.accelerometer.x;
                accel_y = sensorValue.un.accelerometer.y;
                accel_z = sensorValue.un.accelerometer.z;
                fresh_accel = 1;  // Mark as freshly updated
                break;

            case SH2_GYROSCOPE_CALIBRATED:
                gyro_x = sensorValue.un.gyroscope.x;
                gyro_y = sensorValue.un.gyroscope.y;
                gyro_z = sensorValue.un.gyroscope.z;
                fresh_gyro = 1;
                break;

            case SH2_GAME_ROTATION_VECTOR:
                quat_i = sensorValue.un.gameRotationVector.i;
                quat_j = sensorValue.un.gameRotationVector.j;
                quat_k = sensorValue.un.gameRotationVector.k;
                quat_w = sensorValue.un.gameRotationVector.real;
                fresh_quat = 1;
                break;
        }
    }
}

// ============================================================
// SEND DATA PACKET — precise 100Hz + stale detection
// ============================================================
void sendDataPacket() {
    if (!deviceConnected || !pDataCharacteristic) return;

    unsigned long currentTime = micros();
    if (currentTime - lastSendTime < SEND_INTERVAL_US) return;
    lastSendTime = currentTime;

    // Build fresh_flags field: bit2=accel, bit1=gyro, bit0=quat (7 = all motion fresh)
    uint8_t fresh_flags = (fresh_accel << 2) | (fresh_gyro << 1) | (fresh_quat);

    // Update statistics
    stat_total_sent++;
    if (fresh_flags == 0x07) {
        stat_fully_fresh++;  // All 3 motion channels updated this cycle
    } else {
        stat_stale_sent++;   // At least one motion channel is repeating old data
    }

    // Format: ax,ay,az,gx,gy,gz,qi,qj,qk,qw,timestamp_ms,fresh_flags
    char dataBuffer[256];
    snprintf(dataBuffer, sizeof(dataBuffer),
             "%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.5f,%.5f,%.5f,%.5f,%lu,%u\n",
             accel_x, accel_y, accel_z,
             gyro_x,  gyro_y,  gyro_z,
             quat_i,  quat_j,  quat_k, quat_w,
             millis(),
             fresh_flags);

    pDataCharacteristic->setValue((uint8_t*)dataBuffer, strlen(dataBuffer));
    pDataCharacteristic->notify();

    // Clear fresh flags — values have been consumed by this packet.
    fresh_accel = fresh_gyro = fresh_quat = 0;
}

// ============================================================
// SEND STATS PACKET — once per second
// Format: total,fully_fresh,stale,quality_pct
// quality_pct = (fully_fresh / total) * 100
// ============================================================
void sendStatsPacket() {
    if (!deviceConnected || !pStatsCharacteristic) return;

    unsigned long now = millis();
    if (now - lastStatTime < STAT_INTERVAL_MS) return;
    lastStatTime = now;

    float quality_pct = 0.0f;
    if (stat_total_sent > 0) {
        quality_pct = (float)stat_fully_fresh / (float)stat_total_sent * 100.0f;
    }

    char statBuffer[128];
    snprintf(statBuffer, sizeof(statBuffer),
             "STATS:%lu,%lu,%lu,%.1f\n",
             stat_total_sent,
             stat_fully_fresh,
             stat_stale_sent,
             quality_pct);

    pStatsCharacteristic->setValue((uint8_t*)statBuffer, strlen(statBuffer));
    pStatsCharacteristic->notify();

    // Also log to Serial for debugging
    Serial.printf("[STATS] total=%lu fresh=%lu stale=%lu quality=%.1f%%\n",
                  stat_total_sent, stat_fully_fresh, stat_stale_sent, quality_pct);
}

// ============================================================
// MAIN LOOP — no delays for maximum performance
// ============================================================
void loop() {
    // Check if readvertising is needed after 1.5s disconnect guard
    if (needReadvertise && !deviceConnected) {
        if (millis() - disconnectTime >= 1500) {
            needReadvertise = false;
            if (!deviceConnected) {
                BLEDevice::startAdvertising();
                Serial.println("[BLE] Re-advertising started cleanly after 1.5s delay!");
            }
        }
    }

    // Drain all sensor events as fast as possible (non-blocking)
    updateIMUData();

    // Send data packet at precise 100Hz
    sendDataPacket();

    // Broadcast statistics once per second
    sendStatsPacket();
}
