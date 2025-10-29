#pragma once

#include "Arduino.h"

#ifndef LORA_MAC_PRIVATE_SYNCWORD
#define LORA_MAC_PRIVATE_SYNCWORD 0x12
#endif
#ifndef LORA_MAC_PUBLIC_SYNCWORD
#define LORA_MAC_PUBLIC_SYNCWORD 0x34
#endif

#include "LoRaWan_APP.h"
#include "config.h"
#include "storage/data_manager.h"

#define PACKET_TYPE_DATA 0x01
#define PACKET_TYPE_ACK 0x02

enum LoRaState {
    LORA_IDLE,
    LORA_TX,
    LORA_RX,
    LORA_LOWPOWER
};

struct LoRaPacket {
    uint8_t deviceId[DEVICE_ID_LENGTH];
    uint8_t packetType;
    uint8_t sequenceNumber;
    uint16_t dataLength;
    uint8_t data[BUFFER_SIZE - DEVICE_ID_LENGTH - 4];
    uint8_t checksum;
} __attribute__((packed));

class LoRaHandler {
private:
    LoRaState currentState;
    uint8_t sequenceNumber;
    char deviceId[DEVICE_ID_LENGTH];
    bool transmissionInProgress;
    unsigned long lastTransmissionTime;
    int16_t lastRssi;
    int8_t lastSnr;

    static RadioEvents_t RadioEvents;
    static LoRaHandler* instance;

    static void OnTxDone(void);
    static void OnTxTimeout(void);
    static void OnRxDone(uint8_t *payload, uint16_t size, int16_t rssi, int8_t snr);
    static void OnRxTimeout(void);

    uint8_t calculateChecksum(uint8_t* data, uint16_t length);
    bool validatePacket(LoRaPacket* packet, uint16_t packetSize);
    void processReceivedPacket(LoRaPacket* packet, uint16_t size);

public:
    LoRaHandler();
    bool init();
    bool transmitData(uint8_t* data, uint16_t length, uint8_t packetType);
    bool transmitSensorData(SensorReading* readings, uint16_t count);
    bool transmitStoredData(DataManager* storage);
    bool sendAckPacket(const char* targetDeviceId);
    void processIncoming(DataManager* storage);
    void setRxMode();
    void setTxMode();
    void enterLowPower();
    bool isTransmitting();
    int16_t getLastRSSI();
};