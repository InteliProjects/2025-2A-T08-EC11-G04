#pragma once

#include "config.h"

#ifdef ENABLE_MQTT

#include "Arduino.h"
#include "WiFi.h"
#include "PubSubClient.h"
#include "ArduinoJson.h"
#include "config.h"
#include "storage/data_manager.h"

class MQTTHandler {
private:
    WiFiClient wifiClient;
    PubSubClient mqttClient;
    String clientId;
    unsigned long lastReconnectAttempt;
    unsigned long lastHeartbeat;
    bool connected;

    const unsigned long reconnectInterval = 5000;
    const unsigned long heartbeatInterval = 30000;

    void callback(char* topic, byte* payload, unsigned int length);
    static void staticCallback(char* topic, byte* payload, unsigned int length);
    static MQTTHandler* instance;

    String createSensorDataJSON(const SensorReading& reading);
    String createBatchDataJSON(SensorReading* readings, uint16_t count);
    String getTopicBase();

public:
    MQTTHandler();
    bool init();
    bool connect();
    void reconnect();
    bool isConnected();
    void loop();
    void processQueue(DataManager* storage);
    bool publishSensorData(const SensorReading& reading);
    bool publishBatchData(SensorReading* readings, uint16_t count);
    bool publishStatus(const String& status);
    void sendHeartbeat();
};

#endif