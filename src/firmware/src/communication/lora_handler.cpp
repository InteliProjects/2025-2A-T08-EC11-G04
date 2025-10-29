#include "communication/lora_handler.h"

LoRaHandler* LoRaHandler::instance = nullptr;
RadioEvents_t LoRaHandler::RadioEvents;

LoRaHandler::LoRaHandler()
	: currentState(LORA_IDLE),
	  sequenceNumber(0),
	  transmissionInProgress(false),
	  lastTransmissionTime(0),
	  lastRssi(-100),
	  lastSnr(0) {
	instance = this;
	memset(deviceId, 0, DEVICE_ID_LENGTH);
}

bool LoRaHandler::init() {
	uint64_t chipid = ESP.getEfuseMac();
	sprintf(deviceId, "%04X%08X", (uint16_t)(chipid >> 32), (uint32_t)chipid);

	Mcu.begin(HELTEC_BOARD, SLOW_CLK_TPYE);

	RadioEvents.TxDone = OnTxDone;
	RadioEvents.TxTimeout = OnTxTimeout;
	RadioEvents.RxDone = OnRxDone;
	RadioEvents.RxTimeout = OnRxTimeout;

	Radio.Init(&RadioEvents);
	Radio.SetChannel(LORA_FREQUENCY);

	Radio.SetTxConfig(MODEM_LORA, TX_OUTPUT_POWER, 0, LORA_BANDWIDTH, LORA_SPREADING_FACTOR, LORA_CODINGRATE,
					  LORA_PREAMBLE_LENGTH, LORA_FIX_LENGTH_PAYLOAD_ON, true, 0, 0, LORA_IQ_INVERSION_ON, 3000);

	Radio.SetRxConfig(MODEM_LORA, LORA_BANDWIDTH, LORA_SPREADING_FACTOR, LORA_CODINGRATE, 0, LORA_PREAMBLE_LENGTH,
					  LORA_SYMBOL_TIMEOUT, LORA_FIX_LENGTH_PAYLOAD_ON, 0, true, 0, 0, LORA_IQ_INVERSION_ON, true);

	currentState = LORA_RX;
	setRxMode();

	return true;
}

bool LoRaHandler::transmitData(uint8_t* data, uint16_t length, uint8_t packetType) {
	if (transmissionInProgress) {
		Serial.println("TX blocked: transmission already in progress");
		return false;
	}
	if (length > sizeof(LoRaPacket) - DEVICE_ID_LENGTH - 4) {
		Serial.printf("TX blocked: data too large (%d bytes, max %d)\n",
					  length, sizeof(LoRaPacket) - DEVICE_ID_LENGTH - 4);
		return false;
	}

	LoRaPacket packet;
	memset(&packet, 0, sizeof(LoRaPacket));

	memcpy(packet.deviceId, deviceId, DEVICE_ID_LENGTH);
	packet.packetType = packetType;
	packet.sequenceNumber = sequenceNumber++;
	packet.dataLength = length;

	if (length > 0) {
		memcpy(packet.data, data, length);
	}

	packet.checksum = calculateChecksum((uint8_t*)&packet, sizeof(LoRaPacket) - 1);

	transmissionInProgress = true;
	currentState = LORA_TX;

	uint16_t packetSize = sizeof(LoRaPacket);
	Serial.printf("Sending LoRa packet: type=%d, seq=%d, size=%d bytes\n",
				  packetType, packet.sequenceNumber, packetSize);

	Radio.Send((uint8_t*)&packet, packetSize);
	lastTransmissionTime = millis();

	return true;
}

bool LoRaHandler::transmitSensorData(SensorReading* readings, uint16_t count) {
	uint16_t dataSize = count * sizeof(SensorReading);
	if (dataSize > sizeof(LoRaPacket) - DEVICE_ID_LENGTH - 4) {
		count = (sizeof(LoRaPacket) - DEVICE_ID_LENGTH - 4) / sizeof(SensorReading);
		dataSize = count * sizeof(SensorReading);
	}

	return transmitData((uint8_t*)readings, dataSize, PACKET_TYPE_DATA);
}

bool LoRaHandler::transmitStoredData(DataManager* storage) {
	if (!storage || storage->getRecordCount() == 0) {
		return false;
	}

	uint16_t recordCount = storage->getBufferSize();
	uint16_t maxRecords = (sizeof(LoRaPacket) - DEVICE_ID_LENGTH - 4) / sizeof(SensorReading);

	if (recordCount > maxRecords) {
		recordCount = maxRecords;
	}

	SensorReading* bufferData = storage->getBufferData();
	return transmitSensorData(bufferData, recordCount);
}

bool LoRaHandler::sendAckPacket(const char* targetDeviceId) {
	return transmitData((uint8_t*)targetDeviceId, DEVICE_ID_LENGTH, PACKET_TYPE_ACK);
}

void LoRaHandler::processIncoming(DataManager* storage) { Radio.IrqProcess(); }

void LoRaHandler::setRxMode() {
	if (currentState != LORA_RX && !transmissionInProgress) {
		currentState = LORA_RX;
		Radio.Rx(0);
	}
}

void LoRaHandler::setTxMode() { currentState = LORA_TX; }

void LoRaHandler::enterLowPower() {
	currentState = LORA_LOWPOWER;
	Radio.Sleep();
}

bool LoRaHandler::isTransmitting() { return transmissionInProgress; }

int16_t LoRaHandler::getLastRSSI() { return lastRssi; }

void LoRaHandler::OnTxDone(void) {
	if (instance) {
		instance->transmissionInProgress = false;
		instance->currentState = LORA_RX;
		instance->setRxMode();
		Serial.println("LoRa TX Done");
	}
}

void LoRaHandler::OnTxTimeout(void) {
	if (instance) {
		instance->transmissionInProgress = false;
		instance->currentState = LORA_RX;
		instance->setRxMode();
		Serial.println("LoRa TX Timeout");
	}
}

void LoRaHandler::OnRxDone(uint8_t* payload, uint16_t size, int16_t rssi, int8_t snr) {
	if (instance && size >= sizeof(LoRaPacket)) {
		instance->lastRssi = rssi;
		instance->lastSnr = snr;

		LoRaPacket* packet = (LoRaPacket*)payload;

		if (instance->validatePacket(packet, size)) {
			instance->processReceivedPacket(packet, size);
			Serial.printf("LoRa RX: Type=%d, RSSI=%d, SNR=%d\n", packet->packetType, rssi, snr);

			digitalWrite(BUILTIN_LED, HIGH);
			delay(100);
			digitalWrite(BUILTIN_LED, LOW);
			delay(100);
			digitalWrite(BUILTIN_LED, HIGH);
			delay(100);
			digitalWrite(BUILTIN_LED, LOW);
			delay(100);
			digitalWrite(BUILTIN_LED, HIGH);
			delay(100);
			digitalWrite(BUILTIN_LED, LOW);
		}
	}
}

void LoRaHandler::OnRxTimeout(void) {
	if (instance) {
		instance->setRxMode();
	}
}

uint8_t LoRaHandler::calculateChecksum(uint8_t* data, uint16_t length) {
	uint8_t checksum = 0;
	for (uint16_t i = 0; i < length; i++) {
		checksum ^= data[i];
	}
	return checksum;
}

bool LoRaHandler::validatePacket(LoRaPacket* packet, uint16_t packetSize) {
	if (packetSize < sizeof(LoRaPacket)) {
		return false;
	}

	uint8_t calculatedChecksum = calculateChecksum((uint8_t*)packet, sizeof(LoRaPacket) - 1);
	return (calculatedChecksum == packet->checksum);
}

void LoRaHandler::processReceivedPacket(LoRaPacket* packet, uint16_t size) {
	if (packet->packetType == PACKET_TYPE_DATA && packet->dataLength > 0) {
		uint16_t recordCount = packet->dataLength / sizeof(SensorReading);
		SensorReading* readings = (SensorReading*)packet->data;

		Serial.printf("Received %d sensor readings\n", recordCount);

#if DEVICE_TYPE == DEVICE_RECEIVER
		sendAckPacket((const char*)packet->deviceId);
#endif
	} else if (packet->packetType == PACKET_TYPE_ACK) {
#if DEVICE_TYPE == DEVICE_TRACKER
		extern bool ackReceived;
		extern unsigned long ackReceivedTime;
		ackReceived = true;
		ackReceivedTime = millis();
		Serial.println("ACK received from receiver");
#endif
	}
}