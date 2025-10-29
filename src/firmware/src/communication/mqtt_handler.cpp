#include "config.h"

#ifdef ENABLE_MQTT
#include "communication/mqtt_handler.h"

MQTTHandler* MQTTHandler::instance = nullptr;

MQTTHandler::MQTTHandler() : mqttClient(wifiClient), lastReconnectAttempt(0), lastHeartbeat(0), connected(false) {
	instance = this;
}

bool MQTTHandler::init() {
	uint64_t chipid = ESP.getEfuseMac();
	clientId = "receiver_" + String((uint16_t)(chipid >> 32), HEX) + String((uint32_t)chipid, HEX);

	mqttClient.setServer(MQTT_SERVER, MQTT_PORT);
	mqttClient.setCallback(staticCallback);
	mqttClient.setBufferSize(1024);

	return connect();
}

bool MQTTHandler::connect() {
	if (WiFi.status() != WL_CONNECTED) {
		return false;
	}

	String statusTopic = getTopicBase() + "/status";

	if (mqttClient.connect(clientId.c_str(), MQTT_USER, MQTT_PASSWORD, statusTopic.c_str(), 1, true, "offline")) {
		String configTopic = getTopicBase() + "/config";
		String cmdTopic = getTopicBase() + "/cmd";

		mqttClient.subscribe(configTopic.c_str());
		mqttClient.subscribe(cmdTopic.c_str());
		mqttClient.subscribe("fleet/all/broadcast");

		publishStatus("online");
		connected = true;

		Serial.println("MQTT Connected: " + clientId);
		return true;
	}

	Serial.print("MQTT connection failed, rc=");
	Serial.println(mqttClient.state());
	connected = false;
	return false;
}

void MQTTHandler::reconnect() {
	unsigned long now = millis();

	if (now - lastReconnectAttempt > reconnectInterval) {
		lastReconnectAttempt = now;

		if (connect()) {
			lastReconnectAttempt = 0;
		}
	}
}

bool MQTTHandler::isConnected() { return mqttClient.connected() && connected; }

void MQTTHandler::loop() {
	if (mqttClient.connected()) {
		mqttClient.loop();

		unsigned long now = millis();
		if (now - lastHeartbeat > heartbeatInterval) {
			sendHeartbeat();
			lastHeartbeat = now;
		}
	} else {
		connected = false;
		reconnect();
	}
}

void MQTTHandler::processQueue(DataManager* storage) {
	if (!isConnected() || !storage) {
		return;
	}

	uint16_t recordCount = storage->getBufferSize();
	if (recordCount > 0) {
		SensorReading* readings = storage->getBufferData();

		if (recordCount == 1) {
			publishSensorData(readings[0]);
		} else {
			publishBatchData(readings, recordCount);
		}

		storage->clearBuffer();
	}
}

bool MQTTHandler::publishSensorData(const SensorReading& reading) {
	if (!isConnected()) {
		return false;
	}

	String topic = getTopicBase() + "/data";
	String payload = createSensorDataJSON(reading);

	return mqttClient.publish(topic.c_str(), payload.c_str());
}

bool MQTTHandler::publishBatchData(SensorReading* readings, uint16_t count) {
	if (!isConnected() || count == 0) {
		return false;
	}

	String topic = getTopicBase() + "/batch";
	String payload = createBatchDataJSON(readings, count);

	return mqttClient.publish(topic.c_str(), payload.c_str());
}

bool MQTTHandler::publishStatus(const String& status) {
	if (!mqttClient.connected()) {
		return false;
	}

	String topic = getTopicBase() + "/status";

	DynamicJsonDocument doc(256);
	doc["device_id"] = clientId;
	doc["status"] = status;
	doc["timestamp"] = millis();
	doc["ip"] = WiFi.localIP().toString();
	doc["rssi"] = WiFi.RSSI();
	doc["free_heap"] = ESP.getFreeHeap();

	String payload;
	serializeJson(doc, payload);

	return mqttClient.publish(topic.c_str(), payload.c_str(), true);
}

void MQTTHandler::sendHeartbeat() {
	if (isConnected()) {
		String topic = getTopicBase() + "/heartbeat";

		DynamicJsonDocument doc(128);
		doc["device_id"] = clientId;
		doc["uptime"] = millis();
		doc["free_heap"] = ESP.getFreeHeap();
		doc["wifi_rssi"] = WiFi.RSSI();

		String payload;
		serializeJson(doc, payload);

		mqttClient.publish(topic.c_str(), payload.c_str());
	}
}

void MQTTHandler::staticCallback(char* topic, byte* payload, unsigned int length) {
	if (instance) {
		instance->callback(topic, payload, length);
	}
}

void MQTTHandler::callback(char* topic, byte* payload, unsigned int length) {
	String message;
	for (unsigned int i = 0; i < length; i++) {
		message += (char)payload[i];
	}

	Serial.printf("MQTT message received on topic: %s\n", topic);
	Serial.printf("Message: %s\n", message.c_str());

	String topicStr = String(topic);
	String topicBase = getTopicBase();

	if (topicStr == topicBase + "/config") {
		DynamicJsonDocument doc(256);
		deserializeJson(doc, message);

		if (doc.containsKey("reporting_interval")) {
			Serial.println("Config update received");
		}
	} else if (topicStr == topicBase + "/cmd") {
		DynamicJsonDocument doc(256);
		deserializeJson(doc, message);

		if (doc.containsKey("command")) {
			String cmd = doc["command"];
			Serial.println("Command received: " + cmd);
		}
	}
}

String MQTTHandler::createSensorDataJSON(const SensorReading& reading) {
	DynamicJsonDocument doc(512);

	doc["device_id"] = clientId;
	doc["timestamp"] = reading.timestamp;

	JsonObject location = doc.createNestedObject("location");
	location["lat"] = reading.latitude / 10000000.0;
	location["lng"] = reading.longitude / 10000000.0;
	location["alt"] = reading.altitude;
	location["fix_quality"] = reading.gps_fix_quality;
	location["satellites"] = reading.satellites;

	JsonObject environment = doc.createNestedObject("environment");
	environment["temperature"] = reading.temperature / 100.0;
	environment["humidity"] = reading.humidity / 100.0;
	environment["pressure"] = reading.pressure;

	JsonObject motion = doc.createNestedObject("motion");
	motion["accel_x"] = reading.accel_x;
	motion["accel_y"] = reading.accel_y;
	motion["accel_z"] = reading.accel_z;
	motion["gyro_x"] = reading.gyro_x;
	motion["gyro_y"] = reading.gyro_y;
	motion["gyro_z"] = reading.gyro_z;

	JsonObject status = doc.createNestedObject("status");
	status["battery"] = reading.battery_level;
	status["flags"] = reading.flags;

	String result;
	serializeJson(doc, result);
	return result;
}

String MQTTHandler::createBatchDataJSON(SensorReading* readings, uint16_t count) {
	DynamicJsonDocument doc(2048);

	doc["device_id"] = clientId;
	doc["batch_timestamp"] = millis();
	doc["count"] = count;

	JsonArray dataArray = doc.createNestedArray("data");

	for (uint16_t i = 0; i < count && i < 10; i++) {
		JsonObject item = dataArray.createNestedObject();
		item["ts"] = readings[i].timestamp;
		item["lat"] = readings[i].latitude / 10000000.0;
		item["lng"] = readings[i].longitude / 10000000.0;
		item["alt"] = readings[i].altitude;
		item["temp"] = readings[i].temperature / 100.0;
		item["hum"] = readings[i].humidity / 100.0;
		item["pres"] = readings[i].pressure;
		item["bat"] = readings[i].battery_level;
	}

	String result;
	serializeJson(doc, result);
	return result;
}

String MQTTHandler::getTopicBase() { return "trackers/" + clientId; }

#endif