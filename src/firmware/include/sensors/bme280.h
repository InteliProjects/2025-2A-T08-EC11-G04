#pragma once

#include "Arduino.h"
#include "Wire.h"
#include "config.h"

#define BME280_REG_CHIPID     0xD0
#define BME280_REG_VERSION    0xD1
#define BME280_REG_SOFTRESET  0xE0

#define BME280_REG_CTRL_HUM   0xF2
#define BME280_REG_STATUS     0xF3
#define BME280_REG_CTRL_MEAS  0xF4
#define BME280_REG_CONFIG     0xF5

#define BME280_REG_PRESSUREDATA   0xF7
#define BME280_REG_TEMPDATA       0xFA
#define BME280_REG_HUMIDDATA      0xFD

#define BME280_REG_DIG_T1    0x88
#define BME280_REG_DIG_H1    0xA1
#define BME280_REG_DIG_H2    0xE1

#define BME280_SAMPLING_X1   0x01
#define BME280_SAMPLING_X2   0x02
#define BME280_SAMPLING_X4   0x03
#define BME280_SAMPLING_X8   0x04
#define BME280_SAMPLING_X16  0x05

#define BME280_MODE_SLEEP   0x00
#define BME280_MODE_FORCED  0x01
#define BME280_MODE_NORMAL  0x03

struct BME280CalibData {
    uint16_t dig_T1;
    int16_t  dig_T2;
    int16_t  dig_T3;

    uint16_t dig_P1;
    int16_t  dig_P2, dig_P3, dig_P4, dig_P5;
    int16_t  dig_P6, dig_P7, dig_P8, dig_P9;

    uint8_t  dig_H1;
    int16_t  dig_H2;
    uint8_t  dig_H3;
    int16_t  dig_H4, dig_H5;
    int8_t   dig_H6;
};

struct BME280Data {
    float temperature;
    float humidity;
    float pressure;
    bool valid;
};

class BME280 {
private:
    BME280CalibData calib;
    int32_t t_fine;
    uint8_t i2cAddress;

    uint8_t readRegister(uint8_t reg);
    void writeRegister(uint8_t reg, uint8_t value);
    uint16_t read16_LE();
    int16_t readS16_LE();
    void readCalibrationData();
    int32_t compensateTemperature(int32_t adc_T);
    uint32_t compensatePressure(int32_t adc_P);
    uint32_t compensateHumidity(int32_t adc_H);

public:
    BME280();
    bool init();
    void forcedMeasurement();
    BME280Data read();
    bool isReady();
};