// ==============================================================================
// serial_replay_mode.h - 100Hz USB CDC Serial Replay Engine for ESP32-S3
// ==============================================================================
// Streams recorded 100Hz IMU test data from PC to ESP32-S3 over USB-CDC Serial
// at 921,600 baud for deterministic, repeatable hardware-in-the-loop emulation.
// ==============================================================================

#ifndef SERIAL_REPLAY_MODE_H
#define SERIAL_REPLAY_MODE_H

#include <Arduino.h>
#include <stdint.h>
#include <string.h>

#if !ARDUINO_USB_CDC_ON_BOOT
#include "HWCDC.h"
#endif

#define REPLAY_BAUD_RATE      921600
#define REPLAY_SOF1           0xAA
#define REPLAY_SOF2           0xBB
#define REPLAY_PAYLOAD_LEN    41 // 10 floats (40 bytes) + 1 label byte
#define REPLAY_FRAME_LEN      44 // 2 SOF + 41 payload + 1 checksum
#define REPLAY_FIFO_CAPACITY  128

// Sensor sample representation
struct SensorSample {
    float ax, ay, az;             // Accelerometer (m/s^2)
    float gx, gy, gz;             // Gyroscope (rad/s)
    float qw, qx, qy, qz;         // Quaternion
    uint32_t timestamp_ms;
};

#pragma pack(push, 1)
struct ReplayPayload {
    float ax, ay, az;
    float gx, gy, gz;
    float qw, qx, qy, qz;
    uint8_t label;
};
#pragma pack(pop)

struct ReplayQueueItem {
    SensorSample sample;
    uint8_t label;
};

class SerialReplayEngine {
private:
    ReplayQueueItem fifo[REPLAY_FIFO_CAPACITY];
    volatile uint16_t head = 0;
    volatile uint16_t tail = 0;
    volatile uint16_t count = 0;

    enum ParserState {
        STATE_SEARCH_SOF1,
        STATE_SEARCH_SOF2,
        STATE_READ_PAYLOAD,
        STATE_READ_CHECKSUM
    };

    ParserState parserState = STATE_SEARCH_SOF1;
    uint8_t payloadBuffer[REPLAY_PAYLOAD_LEN];
    uint8_t payloadBytesRead = 0;
    uint8_t calculatedChecksum = 0;

    uint32_t totalFramesReceived = 0;
    uint32_t totalChecksumErrors = 0;
    uint32_t totalBufferOverruns = 0;

    inline uint8_t computeChecksum(const uint8_t* data, size_t len) {
        uint8_t c = 0;
        for (size_t i = 0; i < len; i++) {
            c ^= data[i];
        }
        return c;
    }

    void handleTextCommand(const String& cmd) {
        String trimmed = cmd;
        trimmed.trim();
        if (trimmed == "PING") {
            Serial.println("PONG:REPLAY_READY");
        } else if (trimmed == "RESET" || trimmed == "STATUS") {
            Serial.printf("STATUS:FRAMES=%lu,ERRS=%lu,OVR=%lu,COUNT=%u\n",
                          (unsigned long)totalFramesReceived,
                          (unsigned long)totalChecksumErrors,
                          (unsigned long)totalBufferOverruns,
                          (unsigned int)count);
        }
    }

public:
    void begin() {
        Serial.begin(REPLAY_BAUD_RATE);
        delay(300);

        head = 0;
        tail = 0;
        count = 0;
        parserState = STATE_SEARCH_SOF1;
        payloadBytesRead = 0;

        Serial.println("\n=======================================================");
        Serial.println("  ESP32-S3 PURE THRESHOLD SERIAL REPLAY ENGINE READY");
        Serial.println("  Baud Rate: 921600 | Frame: 44 bytes | Rate: 100 Hz");
        Serial.println("=======================================================");
    }

    void service() {
        while (Serial.available() > 0) {
            uint8_t b = (uint8_t)Serial.read();

            switch (parserState) {
                case STATE_SEARCH_SOF1:
                    if (b == REPLAY_SOF1) {
                        parserState = STATE_SEARCH_SOF2;
                    } else if (b == 'P' || b == 'R' || b == 'S' || b == '?') {
                        String txtCmd = String((char)b) + Serial.readStringUntil('\n');
                        handleTextCommand(txtCmd);
                    }
                    break;

                case STATE_SEARCH_SOF2:
                    if (b == REPLAY_SOF2) {
                        parserState = STATE_READ_PAYLOAD;
                        payloadBytesRead = 0;
                        calculatedChecksum = 0;
                    } else if (b == REPLAY_SOF1) {
                        parserState = STATE_SEARCH_SOF2;
                    } else {
                        parserState = STATE_SEARCH_SOF1;
                    }
                    break;

                case STATE_READ_PAYLOAD:
                    payloadBuffer[payloadBytesRead++] = b;
                    calculatedChecksum ^= b;
                    if (payloadBytesRead >= REPLAY_PAYLOAD_LEN) {
                        parserState = STATE_READ_CHECKSUM;
                    }
                    break;

                case STATE_READ_CHECKSUM:
                    if (b == calculatedChecksum) {
                        ReplayPayload* p = (ReplayPayload*)payloadBuffer;
                        if (count < REPLAY_FIFO_CAPACITY) {
                            fifo[head].sample.ax = p->ax;
                            fifo[head].sample.ay = p->ay;
                            fifo[head].sample.az = p->az;
                            fifo[head].sample.gx = p->gx;
                            fifo[head].sample.gy = p->gy;
                            fifo[head].sample.gz = p->gz;
                            fifo[head].sample.qw = p->qw;
                            fifo[head].sample.qx = p->qx;
                            fifo[head].sample.qy = p->qy;
                            fifo[head].sample.qz = p->qz;
                            fifo[head].sample.timestamp_ms = millis();
                            fifo[head].label = p->label;

                            head = (head + 1) % REPLAY_FIFO_CAPACITY;
                            count++;
                            totalFramesReceived++;
                        } else {
                            totalBufferOverruns++;
                        }
                    } else {
                        totalChecksumErrors++;
                    }
                    parserState = STATE_SEARCH_SOF1;
                    break;
            }
        }
    }

    bool popSample(SensorSample &outSample, uint8_t &outLabel) {
        if (count == 0) return false;

        outSample = fifo[tail].sample;
        outLabel = fifo[tail].label;

        tail = (tail + 1) % REPLAY_FIFO_CAPACITY;
        count--;
        return true;
    }

    uint16_t available() const { return count; }
    uint32_t getFramesReceived() const { return totalFramesReceived; }
    uint32_t getChecksumErrors() const { return totalChecksumErrors; }
    uint32_t getBufferOverruns() const { return totalBufferOverruns; }
};

#endif // SERIAL_REPLAY_MODE_H
