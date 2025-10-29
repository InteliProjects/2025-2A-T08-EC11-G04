#include "power/power_manager.h"
#include "esp_sleep.h"

PowerManager::PowerManager() : currentState(POWER_ACTIVE), batteryVoltage(0.0), batteryLevel(0),
                               lastBatteryCheck(0), sleepDuration(600000), motionWakeEnabled(false) {
}

bool PowerManager::init() {
    configurePins();
    VextOn();
    delay(100);

    updateBatteryStatus();

    esp_sleep_enable_timer_wakeup(sleepDuration * 1000);

    return true;
}

void PowerManager::update() {
    unsigned long now = millis();

    if (now - lastBatteryCheck > BATTERY_CHECK_INTERVAL) {
        updateBatteryStatus();
        lastBatteryCheck = now;
    }

    if (batteryVoltage < MIN_VOLTAGE) {
        currentState = POWER_CRITICAL;
    } else if (batteryVoltage < MIN_VOLTAGE + 0.3) {
        currentState = POWER_LOW;
    } else {
        currentState = POWER_ACTIVE;
    }
}

bool PowerManager::shouldSleep() {
    #ifdef ENABLE_DEEP_SLEEP
    return (currentState == POWER_LOW || currentState == POWER_CRITICAL);
    #else
    return false;
    #endif
}

void PowerManager::enterDeepSleep() {
    Serial.println("Entering deep sleep...");

    VextOff();

    setUnusedPinsAnalog();

    if (motionWakeEnabled) {
        esp_sleep_enable_ext0_wakeup(GPIO_NUM_0, 0);
    }

    esp_sleep_enable_timer_wakeup(sleepDuration * 1000);

    delay(100);
    esp_deep_sleep_start();
}

void PowerManager::enterLightSleep(unsigned long duration) {
    Serial.println("Entering light sleep...");

    esp_sleep_enable_timer_wakeup(duration * 1000);
    esp_light_sleep_start();

    Serial.println("Woke up from light sleep");
}

PowerState PowerManager::getPowerState() {
    return currentState;
}

float PowerManager::getBatteryVoltage() {
    return batteryVoltage;
}

uint8_t PowerManager::getBatteryLevel() {
    return batteryLevel;
}

void PowerManager::enableMotionWake() {
    motionWakeEnabled = true;
}

void PowerManager::disableMotionWake() {
    motionWakeEnabled = false;
}

void PowerManager::setDeepSleepDuration(unsigned long duration) {
    sleepDuration = duration;
}

void PowerManager::VextOn() {
    pinMode(VEXT_PIN, OUTPUT);
    digitalWrite(VEXT_PIN, LOW);
}

void PowerManager::VextOff() {
    pinMode(VEXT_PIN, OUTPUT);
    digitalWrite(VEXT_PIN, HIGH);
}

void PowerManager::updateBatteryStatus() {
    int adcReading = analogRead(BATTERY_ADC_PIN);
    batteryVoltage = (adcReading / 4095.0) * 3.3 * 2.0;

    if (batteryVoltage > MAX_VOLTAGE) {
        batteryLevel = 100;
    } else if (batteryVoltage < MIN_VOLTAGE) {
        batteryLevel = 0;
    } else {
        batteryLevel = ((batteryVoltage - MIN_VOLTAGE) / (MAX_VOLTAGE - MIN_VOLTAGE)) * 100;
    }

    Serial.printf("Battery: %.2fV (%d%%)\n", batteryVoltage, batteryLevel);
}

void PowerManager::configurePins() {
    pinMode(BATTERY_ADC_PIN, INPUT);
    pinMode(VEXT_PIN, OUTPUT);
}

void PowerManager::setUnusedPinsAnalog() {
    pinMode(RADIO_DIO_1, ANALOG);
    pinMode(RADIO_NSS, ANALOG);
    pinMode(RADIO_RESET, ANALOG);
    pinMode(RADIO_DIO_0, ANALOG);
    pinMode(LORA_CLK, ANALOG);
    pinMode(LORA_MISO, ANALOG);
    pinMode(LORA_MOSI, ANALOG);
}