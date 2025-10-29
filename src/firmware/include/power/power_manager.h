#pragma once

#include "Arduino.h"
#include "config.h"

#define BATTERY_ADC_PIN A0
#define VEXT_PIN 21

enum PowerState
{
	POWER_ACTIVE,
	POWER_LOW,
	POWER_CRITICAL,
	POWER_DEEP_SLEEP
};

class PowerManager
{
private:
	PowerState currentState;
	float batteryVoltage;
	uint8_t batteryLevel;
	unsigned long lastBatteryCheck;
	unsigned long sleepDuration;
	bool motionWakeEnabled;

	const float MIN_VOLTAGE = 3.2;
	const float MAX_VOLTAGE = 4.2;
	const unsigned long BATTERY_CHECK_INTERVAL = 30000;

	void updateBatteryStatus();
	void configurePins();
	void setUnusedPinsAnalog();

public:
	PowerManager();
	bool init();
	void update();
	bool shouldSleep();
	void enterDeepSleep();
	void enterLightSleep(unsigned long duration);
	PowerState getPowerState();
	float getBatteryVoltage();
	uint8_t getBatteryLevel();
	void enableMotionWake();
	void disableMotionWake();
	void setDeepSleepDuration(unsigned long duration);
	void VextOn();
	void VextOff();
};