#pragma once

#include <stdint.h>

#define DEVICE_TRACKER 1
#define DEVICE_RECEIVER 2

#ifndef DEVICE_TYPE
#define DEVICE_TYPE DEVICE_TRACKER
#endif

#if DEVICE_TYPE == DEVICE_TRACKER
#ifndef ENABLE_MOCKUP_MODE
#define ENABLE_GPS
#define ENABLE_BME280
#define ENABLE_BMI160
#endif
#define ENABLE_DEEP_SLEEP
#define ENABLE_MOTION_WAKE
#elif DEVICE_TYPE == DEVICE_RECEIVER
#ifndef ENABLE_MOCKUP_MODE
#define ENABLE_WIFI
#define ENABLE_MQTT
#endif
#define ENABLE_DISPLAY_STATUS
#endif

#define ENABLE_LORA

#define LORA_FREQUENCY 915000000
#define TX_OUTPUT_POWER 10
#define LORA_BANDWIDTH 0
#define LORA_SPREADING_FACTOR 7
#define LORA_CODINGRATE 1
#define LORA_PREAMBLE_LENGTH 8
#define LORA_SYMBOL_TIMEOUT 0
#define LORA_FIX_LENGTH_PAYLOAD_ON false
#define LORA_IQ_INVERSION_ON false
#define RX_TIMEOUT_VALUE 1000

#define BUFFER_SIZE 256
#define GPS_BAUD 9600

#ifdef ENABLE_MOCKUP_MODE
#define SENSOR_READ_INTERVAL 5000
#define TRANSMISSION_INTERVAL 10000
#else
#define SENSOR_READ_INTERVAL 60000
#define TRANSMISSION_INTERVAL 300000
#endif

#define I2C_SDA 21
#define I2C_SCL 22
#define GPS_RXD 16
#define GPS_TXD 17

#define BME280_I2C_ADDR 0x76
#define BMI160_I2C_ADDR 0x69

#define RADIO_DIO_1 35
#define RADIO_NSS 18
#define RADIO_RESET 14
#define RADIO_DIO_0 26
#define LORA_CLK 5
#define LORA_MISO 19
#define LORA_MOSI 27

#define DEVICE_ID_LENGTH 16
#define MAX_SENSOR_READINGS 100

struct SensorReading {
	uint32_t timestamp;
	int32_t latitude;
	int32_t longitude;
	uint16_t altitude;
	int16_t temperature;
	uint16_t humidity;
	uint32_t pressure;
	int16_t accel_x;
	int16_t accel_y;
	int16_t accel_z;
	int16_t gyro_x;
	int16_t gyro_y;
	int16_t gyro_z;
	uint8_t battery_level;
	uint8_t gps_fix_quality;
	uint8_t satellites;
	uint8_t flags;
} __attribute__((packed));

//#define WIFI_SSID "Inteli.Iot"
//#define WIFI_PASSWORD "@Intelix10T#"
#define WIFI_SSID "Poco"
#define WIFI_PASSWORD "123456789"

// Temp
#define MQTT_SERVER "broker.hivemq.com"
#define MQTT_PORT 1883
#define MQTT_USER ""
#define MQTT_PASSWORD ""

#ifdef ENABLE_MOCKUP_MODE
#define MOCKUP_BASE_LATITUDE -23.550520
#define MOCKUP_BASE_LONGITUDE -46.633308
#define MOCKUP_BASE_ALTITUDE 760
#define MOCKUP_MOVEMENT_RADIUS 0.002
#define MOCKUP_BASE_TEMPERATURE 25.0
#define MOCKUP_BASE_HUMIDITY 60.0
#define MOCKUP_BASE_PRESSURE 1013.25
#endif