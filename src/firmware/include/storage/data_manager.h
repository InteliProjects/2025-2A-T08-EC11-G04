#pragma once

#include "Arduino.h"
#include "LittleFS.h"
#include "config.h"

class DataManager {
private:
    SensorReading buffer[MAX_SENSOR_READINGS];
    uint16_t bufferHead;
    uint16_t bufferTail;
    uint16_t bufferCount;
    uint32_t totalRecords;
    bool fsInitialized;

    const char* DATA_FILE = "/sensor_data.bin";
    const char* INDEX_FILE = "/data_index.txt";

    bool initFS();
    void saveIndexToFile();
    void loadIndexFromFile();
    void rotateBuffer();

public:
    DataManager();
    bool init();
    void storeReading(const SensorReading& reading);
    bool getReading(uint16_t index, SensorReading& reading);
    uint16_t getRecordCount();
    bool shouldTransmit();
    bool flushToStorage();
    bool loadFromStorage();
    void clearBuffer();
    void clearStorage();
    SensorReading* getBufferData();
    uint16_t getBufferSize();
};