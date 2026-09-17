// ==============================================================================
// serial_replay_mode.h - High-Speed 100Hz Serial Replay Engine for ESP32-S3
// ==============================================================================
// Enables realistic edge emulation by streaming recorded 100Hz IMU test data
// from PC to ESP32-S3 over USB-CDC Serial at 921,600 baud.
//
// Robustness Features:
// - Supports both USB CDC (native USB D+/D-) and Hardware UART0
// - Handles active PING / PONG / REPLAY_READY handshake
// - Non-blocking 10ms FIFO ring buffer (128 samples capacity)
// - Fast single-byte XOR checksum verification
// ==============================================================================

#ifndef SERIAL_REPLAY_MODE_H
#define SERIAL_REPLAY_MODE_H

#include <Arduino.h>
#include <stdint.h>
#include <string.h>
#include "feature_extraction_tca.h"

#if !ARDUINO_USB_CDC_ON_BOOT
#include "HWCDC.h"
#endif

#define REPLAY_BAUD_RATE      921600
#define REPLAY_SOF1           0xAA
#define REPLAY_SOF2           0xBB
#define REPLAY_PAYLOAD_LEN    41 // 10 floats (40 bytes) + 1 label byte
#define REPLAY_FRAME_LEN      44 // 2 SOF + 41 payload + 1 checksum
#define REPLAY_FIFO_CAPACITY  128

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
    // Circular FIFO buffer
    ReplayQueueItem fifo[REPLAY_FIFO_CAPACITY];
    volatile uint16_t head = 0;
    volatile uint16_t tail = 0;
    volatile uint16_t count = 0;

    // Parser State Machine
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

    // Statistics
    uint32_t totalFramesReceived = 0;
    uint32_t totalChecksumErrors = 0;
    uint32_t totalBufferOverruns = 0;

    void processByte(uint8_t b) {
        // Active Handshake: only check when idle (not inside binary frame)
        if (parserState == STATE_SEARCH_SOF1 && (b == 'P' || b == '?')) {
            respondReady();
            return;
        }

        switch (parserState) {
            case STATE_SEARCH_SOF1:
                if (b == REPLAY_SOF1) {
                    parserState = STATE_SEARCH_SOF2;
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
                    // Valid frame confirmed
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

public:
    void respondReady() {
        Serial.println("REPLAY_READY");
#if !ARDUINO_USB_CDC_ON_BOOT
        USBSerial.println("REPLAY_READY");
#endif
    }

    void begin() {
#if ARDUINO_USB_CDC_ON_BOOT
        Serial.setTxTimeoutMs(10);
        Serial.begin(REPLAY_BAUD_RATE);
        Serial.setRxBufferSize(4096);
#else
        USBSerial.setTxTimeoutMs(10);
        USBSerial.begin(REPLAY_BAUD_RATE);
        USBSerial.setRxBufferSize(4096);
        Serial.begin(REPLAY_BAUD_RATE);
        Serial.setRxBufferSize(4096);
#endif
        delay(150);

        head = 0;
        tail = 0;
        count = 0;
        parserState = STATE_SEARCH_SOF1;

        respondReady();
    }

    // Call frequently in loop() to drain incoming UART/USB bytes without blocking
    void service() {
#if !ARDUINO_USB_CDC_ON_BOOT
        while (USBSerial.available() > 0) {
            processByte((uint8_t)USBSerial.read());
        }
#endif
        while (Serial.available() > 0) {
            processByte((uint8_t)Serial.read());
        }
    }

    // Pop the next 10ms tick sample from the FIFO
    bool popSample(SensorSample &outSample, uint8_t &outLabel) {
        if (count == 0) {
            return false;
        }

        outSample = fifo[tail].sample;
        outLabel = fifo[tail].label;

        tail = (tail + 1) % REPLAY_FIFO_CAPACITY;
        count--;
        return true;
    }

    uint16_t getBufferedCount() const {
        return count;
    }

    uint32_t getFramesReceived() const {
        return totalFramesReceived;
    }

    uint32_t getChecksumErrors() const {
        return totalChecksumErrors;
    }

    uint32_t getBufferOverruns() const {
        return totalBufferOverruns;
    }

    void reset() {
        head = 0;
        tail = 0;
        count = 0;
        parserState = STATE_SEARCH_SOF1;
    }
};

#endif // SERIAL_REPLAY_MODE_H
