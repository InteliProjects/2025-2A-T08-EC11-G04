#include "storage/data_manager.h"
#include "LittleFS.h"

DataManager::DataManager() : bufferHead(0), bufferTail(0), bufferCount(0), totalRecords(0), fsInitialized(false) {
    memset(buffer, 0, sizeof(buffer));
}

bool DataManager::init() {
    Serial.println("=== Initializing Data Manager ===");
    fsInitialized = initFS();
    if (fsInitialized) {
        Serial.println("File system initialized successfully");
        loadIndexFromFile();
        Serial.printf("Buffer initialized: %d records loaded\n", bufferCount);
    } else {
        Serial.println("ERROR: File system initialization failed");
    }
    return fsInitialized;
}

void DataManager::storeReading(const SensorReading& reading) {
    Serial.printf("Storing sensor reading #%lu (T:%.1fC, GPS:%.6f,%.6f)\n",
                  totalRecords + 1,
                  reading.temperature/100.0,
                  reading.latitude/10000000.0,
                  reading.longitude/10000000.0);

    buffer[bufferHead] = reading;
    bufferHead = (bufferHead + 1) % MAX_SENSOR_READINGS;

    if (bufferCount < MAX_SENSOR_READINGS) {
        bufferCount++;
    } else {
        bufferTail = (bufferTail + 1) % MAX_SENSOR_READINGS;
    }

    totalRecords++;

    if (bufferCount >= MAX_SENSOR_READINGS / 2) {
        Serial.printf("Buffer threshold reached (%d/%d), flushing to storage\n",
                      bufferCount, MAX_SENSOR_READINGS);
        flushToStorage();
    }
}

bool DataManager::getReading(uint16_t index, SensorReading& reading) {
    if (index >= bufferCount) {
        return false;
    }

    uint16_t actualIndex = (bufferTail + index) % MAX_SENSOR_READINGS;
    reading = buffer[actualIndex];
    return true;
}

uint16_t DataManager::getRecordCount() {
    return bufferCount;
}

bool DataManager::shouldTransmit() {
    return bufferCount >= MAX_SENSOR_READINGS / 4;
}

bool DataManager::flushToStorage() {
    if (!fsInitialized || bufferCount == 0) {
        return false;
    }

    File file = LittleFS.open(DATA_FILE, "ab");
    if (!file) {
        return false;
    }

    for (uint16_t i = 0; i < bufferCount; i++) {
        uint16_t index = (bufferTail + i) % MAX_SENSOR_READINGS;
        file.write((uint8_t*)&buffer[index], sizeof(SensorReading));
    }

    file.close();
    saveIndexToFile();
    clearBuffer();
    return true;
}

bool DataManager::loadFromStorage() {
    if (!fsInitialized) {
        return false;
    }

    File file = LittleFS.open(DATA_FILE, "r");
    if (!file) {
        return true;
    }

    file.seek(file.size() - (MAX_SENSOR_READINGS * sizeof(SensorReading)));

    bufferCount = 0;
    bufferHead = 0;
    bufferTail = 0;

    while (file.available() && bufferCount < MAX_SENSOR_READINGS) {
        SensorReading reading;
        size_t bytesRead = file.read((uint8_t*)&reading, sizeof(SensorReading));

        if (bytesRead == sizeof(SensorReading)) {
            buffer[bufferHead] = reading;
            bufferHead = (bufferHead + 1) % MAX_SENSOR_READINGS;
            bufferCount++;
        }
    }

    file.close();
    return true;
}

void DataManager::clearBuffer() {
    bufferHead = 0;
    bufferTail = 0;
    bufferCount = 0;
    memset(buffer, 0, sizeof(buffer));
}

void DataManager::clearStorage() {
    if (fsInitialized) {
        LittleFS.remove(DATA_FILE);
        LittleFS.remove(INDEX_FILE);
        totalRecords = 0;
        clearBuffer();
    }
}

SensorReading* DataManager::getBufferData() {
    return buffer;
}

uint16_t DataManager::getBufferSize() {
    return bufferCount;
}

bool DataManager::initFS() {
    if (!LittleFS.begin(true)) {
        Serial.println("LittleFS mount failed");
        return false;
    }

    Serial.println("LittleFS mounted successfully");
    return true;
}

void DataManager::saveIndexToFile() {
    File file = LittleFS.open(INDEX_FILE, "w");
    if (file) {
        file.println(totalRecords);
        file.close();
    }
}

void DataManager::loadIndexFromFile() {
    File file = LittleFS.open(INDEX_FILE, "r");
    if (file) {
        totalRecords = file.parseInt();
        file.close();
    } else {
        totalRecords = 0;
    }
}

void DataManager::rotateBuffer() {
    if (bufferCount >= MAX_SENSOR_READINGS) {
        bufferTail = (bufferTail + 1) % MAX_SENSOR_READINGS;
        bufferCount--;
    }
}