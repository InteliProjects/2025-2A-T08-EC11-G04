#pragma once

#include "Arduino.h"
#include "Wire.h"
#include "config.h"

#define BMI160_REG_CHIPID          0x00
#define BMI160_REG_ACC_DATA_X_LSB  0x12
#define BMI160_REG_ACC_DATA_X_MSB  0x13
#define BMI160_REG_ACC_DATA_Y_LSB  0x14
#define BMI160_REG_ACC_DATA_Y_MSB  0x15
#define BMI160_REG_ACC_DATA_Z_LSB  0x16
#define BMI160_REG_ACC_DATA_Z_MSB  0x17

#define BMI160_REG_GYR_DATA_X_LSB  0x0C
#define BMI160_REG_GYR_DATA_X_MSB  0x0D
#define BMI160_REG_GYR_DATA_Y_LSB  0x0E
#define BMI160_REG_GYR_DATA_Y_MSB  0x0F
#define BMI160_REG_GYR_DATA_Z_LSB  0x10
#define BMI160_REG_GYR_DATA_Z_MSB  0x11

#define BMI160_REG_ACC_CONF        0x40
#define BMI160_REG_ACC_RANGE       0x41
#define BMI160_REG_GYR_CONF        0x42
#define BMI160_REG_GYR_RANGE       0x43

#define BMI160_CMD_REG             0x7E
#define BMI160_CMD_ACC_MODE_NORMAL 0x11
#define BMI160_CMD_GYR_MODE_NORMAL 0x15
#define BMI160_CMD_SOFT_RESET      0xB6

#define BMI160_ACC_RANGE_2G        0x03
#define BMI160_ACC_RANGE_4G        0x05
#define BMI160_ACC_RANGE_8G        0x08
#define BMI160_ACC_RANGE_16G       0x0C

#define BMI160_GYR_RANGE_125       0x04
#define BMI160_GYR_RANGE_250       0x03
#define BMI160_GYR_RANGE_500       0x02
#define BMI160_GYR_RANGE_1000      0x01
#define BMI160_GYR_RANGE_2000      0x00

struct BMI160Data {
    int16_t accel_x;
    int16_t accel_y;
    int16_t accel_z;
    int16_t gyro_x;
    int16_t gyro_y;
    int16_t gyro_z;
    bool valid;
};

class BMI160 {
private:
    uint8_t i2cAddress;
    float accelScale;
    float gyroScale;

    uint8_t readRegister(uint8_t reg);
    void writeRegister(uint8_t reg, uint8_t value);
    int16_t readSensorData(uint8_t regLSB);
    void setAccelRange(uint8_t range);
    void setGyroRange(uint8_t range);

public:
    BMI160();
    bool init();
    BMI160Data read();
    bool isDataReady();
    void enableMotionInterrupt();
    void disableMotionInterrupt();
};