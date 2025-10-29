#include "Arduino.h"
#include "WiFi.h"

#ifndef LORA_MAC_PRIVATE_SYNCWORD
#define LORA_MAC_PRIVATE_SYNCWORD 0x12
#endif
#ifndef LORA_MAC_PUBLIC_SYNCWORD
#define LORA_MAC_PUBLIC_SYNCWORD 0x34
#endif

#include "HT_SSD1306Wire.h"
#include "LoRaWan_APP.h"
#include "Wire.h"
#include "config.h"

#ifdef ENABLE_GPS
#include "sensors/gps.h"
#endif
#ifdef ENABLE_BME280
#include "sensors/bme280.h"
#endif
#ifdef ENABLE_BMI160
#include "sensors/bmi160.h"
#endif
#ifdef ENABLE_MQTT
#include "communication/mqtt_handler.h"
#endif

#include "communication/lora_handler.h"
#include "power/power_manager.h"
#include "storage/data_manager.h"

SSD1306Wire oledDisplay(0x3c, 500000, SDA_OLED, SCL_OLED, GEOMETRY_128_64, RST_OLED);
DataManager storage;
LoRaHandler lora;
PowerManager power;

#ifdef ENABLE_GPS
GPS gps;
#endif
#ifdef ENABLE_BME280
BME280 bme280;
#endif
#ifdef ENABLE_BMI160
BMI160 bmi160;
#endif
#ifdef ENABLE_MQTT
MQTTHandler mqtt;
#endif

String deviceId;
unsigned long lastSensorRead = 0;
unsigned long lastTransmission = 0;

bool ackReceived = false;
unsigned long ackReceivedTime = 0;

void blinkLED(int times = 1, int duration = 500) {
	for (int i = 0; i < times; i++) {
		digitalWrite(BUILTIN_LED, HIGH);
		delay(duration);
		digitalWrite(BUILTIN_LED, LOW);
		if (i < times - 1) delay(duration);
	}
}

void initializeDevice() {
	Serial.begin(115200);

	uint64_t chipid = ESP.getEfuseMac();
	deviceId = String((uint16_t)(chipid >> 32), HEX) + String((uint32_t)chipid, HEX);

	pinMode(BUILTIN_LED, OUTPUT);
	digitalWrite(BUILTIN_LED, LOW);

	power.init();
	oledDisplay.init();
	oledDisplay.clear();
	oledDisplay.display();

	Wire.begin(I2C_SDA, I2C_SCL);

	lora.init();
	storage.init();

#if DEVICE_TYPE == DEVICE_TRACKER
	Serial.println("Initializing Tracker Device");
	oledDisplay.drawString(0, 0, "Tracker Mode");

#ifdef ENABLE_GPS
	gps.init();
#endif
#ifdef ENABLE_BME280
	bme280.init();
#endif
#ifdef ENABLE_BMI160
	bmi160.init();
#endif

#elif DEVICE_TYPE == DEVICE_RECEIVER
	Serial.println("Initializing Receiver Device");
#ifdef ENABLE_MOCKUP_MODE
	oledDisplay.drawString(0, 0, "Receiver Mode");
	oledDisplay.drawString(0, 10, "Initializing...");
	Serial.println("Receiver Mockup Mode - LoRa Only");
#else
	oledDisplay.drawString(0, 0, "Receiver Mode");

	Serial.println("Connecting to WiFi...");
	oledDisplay.drawString(0, 10, "WiFi: Connecting");
	oledDisplay.display();
	delay(100);
	WiFi.mode(WIFI_STA);
	WiFi.setAutoReconnect(true);
	WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

	int wifiAttempts = 0;
	while (WiFi.status() != WL_CONNECTED && wifiAttempts < 20) {
		delay(500);
		wifiAttempts++;
		oledDisplay.drawString(0, 10, "WiFi: " + String(wifiAttempts));
		oledDisplay.display();
	}

	if (WiFi.status() == WL_CONNECTED) {
		oledDisplay.drawString(0, 20, "WiFi Connected");
#ifdef ENABLE_MQTT
		mqtt.init();
#endif
	} else {
		oledDisplay.drawString(0, 20, "WiFi Failed");
	}
#endif
#endif

	oledDisplay.display();
	delay(2000);
	oledDisplay.clear();
}

#ifdef ENABLE_MOCKUP_MODE
enum MockupActivityState { MOCKUP_RESTING, MOCKUP_GRAZING, MOCKUP_WALKING };

static MockupActivityState currentActivity = MOCKUP_RESTING;
static unsigned long lastActivityChange = 0;
static float currentDirection = 0.0;
static float currentLat = MOCKUP_BASE_LATITUDE;
static float currentLon = MOCKUP_BASE_LONGITUDE;

void updateMockupActivity() {
	unsigned long now = millis();

	if (now - lastActivityChange > 300000) {
		int newActivity = random(0, 3);
		currentActivity = (MockupActivityState)newActivity;
		currentDirection = random(0, 360) * PI / 180.0;
		lastActivityChange = now;
	}
}

void mockupGPSData(SensorReading& reading) {
	updateMockupActivity();

	float speed = 0.0;
	switch (currentActivity) {
		case MOCKUP_RESTING:
			speed = (random(1, 20) / 10000.0) * (random(-100, 101) / 100.0);
			currentDirection += (random(-5, 6) / 100.0);
			break;
		case MOCKUP_GRAZING:
			speed = (random(20, 80) / 10000.0);
			currentDirection += (random(-45, 46) / 10.0) * PI / 180.0;
			break;
		case MOCKUP_WALKING:
			speed = (random(80, 200) / 10000.0);
			currentDirection += (random(-15, 16) / 10.0) * PI / 180.0;
			break;
	}

	float noise_lat = (random(-50, 51) / 1000000.0);
	float noise_lon = (random(-50, 51) / 1000000.0);

	currentLat += speed * cos(currentDirection) + noise_lat;
	currentLon += speed * sin(currentDirection) + noise_lon;

	float maxRadius = MOCKUP_MOVEMENT_RADIUS;
	float distance = sqrt(pow(currentLat - MOCKUP_BASE_LATITUDE, 2) + pow(currentLon - MOCKUP_BASE_LONGITUDE, 2));

	if (distance > maxRadius) {
		currentDirection += PI + (random(-30, 31) / 10.0) * PI / 180.0;
		float backRadius = maxRadius * 0.8;
		currentLat = MOCKUP_BASE_LATITUDE + backRadius * cos(currentDirection);
		currentLon = MOCKUP_BASE_LONGITUDE + backRadius * sin(currentDirection);
	}

	reading.latitude = currentLat * 10000000;
	reading.longitude = currentLon * 10000000;
	reading.altitude = MOCKUP_BASE_ALTITUDE + random(-20, 21) + sin(millis() / 100000.0) * 5;

	int signalQuality = random(1, 101);
	if (signalQuality > 80) {
		reading.gps_fix_quality = 3;
		reading.satellites = random(8, 15);
	} else if (signalQuality > 50) {
		reading.gps_fix_quality = 2;
		reading.satellites = random(5, 10);
	} else {
		reading.gps_fix_quality = 1;
		reading.satellites = random(3, 8);
	}
}

void mockupEnvironmentalData(SensorReading& reading) {
	unsigned long timeOfDay = (millis() / 1000) % 86400;
	float hourOfDay = timeOfDay / 3600.0;

	float tempVariation = 10.0 * sin((hourOfDay - 6.0) * PI / 12.0);
	float temperature = MOCKUP_BASE_TEMPERATURE + tempVariation + random(-200, 201) / 100.0;
	temperature = constrain(temperature, 10.0, 40.0);

	float humidity = MOCKUP_BASE_HUMIDITY - (tempVariation * 2.0) + random(-500, 501) / 100.0;
	humidity = constrain(humidity, 30.0, 90.0);

	float pressure = MOCKUP_BASE_PRESSURE + sin(hourOfDay * PI / 6.0) * 5.0 + random(-100, 101) / 100.0;

	reading.temperature = temperature * 100;
	reading.humidity = humidity * 100;
	reading.pressure = pressure * 100;
}

void mockupMotionData(SensorReading& reading) {
	int16_t baseAccelX = 0, baseAccelY = 0, baseAccelZ = 1000;
	int16_t baseGyroX = 0, baseGyroY = 0, baseGyroZ = 0;

	switch (currentActivity) {
		case MOCKUP_RESTING:
			baseAccelX += random(-50, 51);
			baseAccelY += random(-50, 51);
			baseAccelZ += random(-50, 51);
			baseGyroX += random(-10, 11);
			baseGyroY += random(-10, 11);
			baseGyroZ += random(-10, 11);
			break;

		case MOCKUP_GRAZING:
			baseAccelX += random(-200, 201);
			baseAccelY += random(-200, 201);
			baseAccelZ += random(-100, 101);
			baseGyroX += random(-50, 51);
			baseGyroY += random(-50, 51);
			baseGyroZ += random(-30, 31);
			break;

		case MOCKUP_WALKING:
			unsigned long step = (millis() / 500) % 2;
			if (step) {
				baseAccelY += random(200, 500);
				baseAccelZ += random(100, 300);
			} else {
				baseAccelY += random(-500, -200);
				baseAccelZ += random(-300, -100);
			}
			baseAccelX += random(-100, 101);
			baseGyroX += random(-100, 101);
			baseGyroY += random(-80, 81);
			baseGyroZ += random(-60, 61);
			break;
	}

	reading.accel_x = baseAccelX;
	reading.accel_y = baseAccelY;
	reading.accel_z = baseAccelZ;
	reading.gyro_x = baseGyroX;
	reading.gyro_y = baseGyroY;
	reading.gyro_z = baseGyroZ;
}

void mockupStatusData(SensorReading& reading) {
	static unsigned long startTime = millis();
	float timeElapsed = (millis() - startTime) / 1000.0;

	float batteryDrain = timeElapsed / 86400.0 * 100.0;
	int batteryLevel = 100 - (int)batteryDrain;
	batteryLevel = constrain(batteryLevel, 0, 100);

	reading.battery_level = batteryLevel;
	reading.flags = (currentActivity << 4) | 0x01;
}

void generateMockupData(SensorReading& reading) {
	mockupGPSData(reading);
	mockupEnvironmentalData(reading);
	mockupMotionData(reading);
	mockupStatusData(reading);
}
#endif

SensorReading collectSensorData() {
	SensorReading reading = {0};
	reading.timestamp = millis();

#ifdef ENABLE_MOCKUP_MODE
	generateMockupData(reading);
#else
#ifdef ENABLE_GPS
	GPSData gpsData = gps.read();
	if (gpsData.valid) {
		reading.latitude = gpsData.latitude * 10000000;
		reading.longitude = gpsData.longitude * 10000000;
		reading.altitude = gpsData.altitude;
		reading.gps_fix_quality = gpsData.fix_quality;
		reading.satellites = gpsData.satellites;
	}
#endif

#ifdef ENABLE_BME280
	BME280Data envData = bme280.read();
	reading.temperature = envData.temperature * 100;
	reading.humidity = envData.humidity * 100;
	reading.pressure = envData.pressure;
#endif

#ifdef ENABLE_BMI160
	BMI160Data motionData = bmi160.read();
	reading.accel_x = motionData.accel_x;
	reading.accel_y = motionData.accel_y;
	reading.accel_z = motionData.accel_z;
	reading.gyro_x = motionData.gyro_x;
	reading.gyro_y = motionData.gyro_y;
	reading.gyro_z = motionData.gyro_z;
#endif

	reading.battery_level = power.getBatteryLevel();
#endif

	return reading;
}

void updateDisplay() {
	oledDisplay.clear();

#if DEVICE_TYPE == DEVICE_TRACKER
	oledDisplay.drawString(0, 0, "Tracker: " + deviceId.substring(8));
	oledDisplay.drawString(0, 12, "Batt: " + String(power.getBatteryLevel()) + "%");

	SensorReading reading = collectSensorData();
	oledDisplay.drawString(
		0, 24, "T:" + String(reading.temperature / 100.0, 1) + "C H:" + String(reading.humidity / 100.0, 1) + "%");
	oledDisplay.drawString(0, 36,
						   "GPS: " + String(reading.latitude / 10000000.0, 4) + " " + String(reading.satellites) + "sat");
	if (ackReceived && (millis() - ackReceivedTime < 1000)) {
		oledDisplay.drawString(0, 48, "*** DATA RECEIVED! ***");
	} else {
		if (ackReceived && (millis() - ackReceivedTime >= 1000)) {
			ackReceived = false;
		}
		oledDisplay.drawString(0, 48, "TX:" + String(storage.getRecordCount()) + " Up:" + String(millis() / 1000) + "s");
	}

#elif DEVICE_TYPE == DEVICE_RECEIVER
	oledDisplay.drawString(0, 0, "RX:" + deviceId.substring(8));

#ifdef ENABLE_MOCKUP_MODE
	oledDisplay.drawString(0, 10, "LoRa Mode Active");
	oledDisplay.drawString(0, 20, "RSSI:" + String(lora.getLastRSSI()) + "dBm");
	oledDisplay.drawString(0, 30, "Packets:" + String(storage.getRecordCount()));
	oledDisplay.drawString(0, 40, "Listening...");
	oledDisplay.drawString(0, 50, "Up:" + String(millis() / 1000) + "s");
#else
	if (WiFi.status() == WL_CONNECTED) {
		oledDisplay.drawString(0, 10, "IP:" + WiFi.localIP().toString());
		oledDisplay.drawString(0, 20, "RSSI:" + String(WiFi.RSSI()) + "dBm");
	} else {
		oledDisplay.drawString(0, 10, "WiFi: Connecting...");
		oledDisplay.drawString(0, 20, "Status:" + String(WiFi.status()));
	}

#ifdef ENABLE_MQTT
	if (mqtt.isConnected()) {
		oledDisplay.drawString(0, 30, "MQTT: Connected");
	} else {
		oledDisplay.drawString(0, 30, "MQTT: Disconnected");
	}
#endif

	oledDisplay.drawString(0, 40, "LoRa RSSI:" + String(lora.getLastRSSI()));
	oledDisplay.drawString(0, 50, "RX:" + String(storage.getRecordCount()) + " Up:" + String(millis() / 1000) + "s");
#endif
#endif

	oledDisplay.display();
}

void trackerLoop() {
	unsigned long currentTime = millis();

	if (currentTime - lastSensorRead >= SENSOR_READ_INTERVAL) {
		Serial.printf("\n--- Sensor Read Cycle (every %ds) ---\n", SENSOR_READ_INTERVAL / 1000);
		SensorReading reading = collectSensorData();
		storage.storeReading(reading);
		lastSensorRead = currentTime;
		Serial.printf("Next sensor read in %ds\n", SENSOR_READ_INTERVAL / 1000);
	}

	if (currentTime - lastTransmission >= TRANSMISSION_INTERVAL || storage.shouldTransmit()) {
		Serial.printf("\n=== LoRa Transmission Attempt ===\n");
		Serial.printf("Stored records: %d\n", storage.getRecordCount());
		Serial.printf("Time since last TX: %ds\n", (currentTime - lastTransmission) / 1000);

		if (lora.transmitStoredData(&storage)) {
			Serial.printf("✓ LoRa transmission SUCCESS - %d records sent\n", storage.getBufferSize());
			Serial.printf("Next transmission in %ds\n", TRANSMISSION_INTERVAL / 1000);
			blinkLED(2);
			lastTransmission = currentTime;
		} else {
			Serial.println("✗ LoRa transmission FAILED - retrying next cycle");
		}
	}

	updateDisplay();

#ifdef ENABLE_DEEP_SLEEP
	if (power.shouldSleep()) {
		power.enterDeepSleep();
	}
#endif

	delay(1000);
}

void receiverLoop() {
	lora.processIncoming(&storage);

#ifdef ENABLE_MQTT
	if (mqtt.isConnected()) {
		mqtt.processQueue(&storage);
	} else {
		mqtt.reconnect();
	}
#endif

	updateDisplay();
	delay(100);
}

void setup() { initializeDevice(); }

void loop() {
#if DEVICE_TYPE == DEVICE_TRACKER
	trackerLoop();
#elif DEVICE_TYPE == DEVICE_RECEIVER
	receiverLoop();
#endif
}