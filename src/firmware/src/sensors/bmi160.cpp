#include "sensors/bmi160.h"

BMI160::BMI160() : i2cAddress(BMI160_I2C_ADDR), accelScale(16384.0), gyroScale(16.4) {
}

bool BMI160::init() {
    writeRegister(BMI160_CMD_REG, BMI160_CMD_SOFT_RESET);
    delay(100);

    if (readRegister(BMI160_REG_CHIPID) != 0xD1) {
        return false;
    }

    writeRegister(BMI160_CMD_REG, BMI160_CMD_ACC_MODE_NORMAL);
    delay(10);

    writeRegister(BMI160_CMD_REG, BMI160_CMD_GYR_MODE_NORMAL);
    delay(100);

    setAccelRange(BMI160_ACC_RANGE_2G);
    setGyroRange(BMI160_GYR_RANGE_250);

    writeRegister(BMI160_REG_ACC_CONF, 0x28);
    writeRegister(BMI160_REG_GYR_CONF, 0x28);

    delay(100);
    return true;
}

BMI160Data BMI160::read() {
    BMI160Data data = {0};

    data.accel_x = readSensorData(BMI160_REG_ACC_DATA_X_LSB);
    data.accel_y = readSensorData(BMI160_REG_ACC_DATA_Y_LSB);
    data.accel_z = readSensorData(BMI160_REG_ACC_DATA_Z_LSB);

    data.gyro_x = readSensorData(BMI160_REG_GYR_DATA_X_LSB);
    data.gyro_y = readSensorData(BMI160_REG_GYR_DATA_Y_LSB);
    data.gyro_z = readSensorData(BMI160_REG_GYR_DATA_Z_LSB);

    data.valid = true;
    return data;
}

bool BMI160::isDataReady() {
    uint8_t status = readRegister(0x1B);
    return (status & 0x80) && (status & 0x40);
}

void BMI160::enableMotionInterrupt() {
    writeRegister(0x50, 0x07);
    writeRegister(0x51, 0x0F);
    writeRegister(0x52, 0x14);
    writeRegister(0x53, 0x14);
}

void BMI160::disableMotionInterrupt() {
    writeRegister(0x50, 0x00);
}

uint8_t BMI160::readRegister(uint8_t reg) {
    Wire.beginTransmission(i2cAddress);
    Wire.write(reg);
    Wire.endTransmission();
    Wire.requestFrom(i2cAddress, (uint8_t)1);
    return Wire.read();
}

void BMI160::writeRegister(uint8_t reg, uint8_t value) {
    Wire.beginTransmission(i2cAddress);
    Wire.write(reg);
    Wire.write(value);
    Wire.endTransmission();
}

int16_t BMI160::readSensorData(uint8_t regLSB) {
    Wire.beginTransmission(i2cAddress);
    Wire.write(regLSB);
    Wire.endTransmission();
    Wire.requestFrom(i2cAddress, (uint8_t)2);

    int16_t value = Wire.read();
    value |= (int16_t)Wire.read() << 8;
    return value;
}

void BMI160::setAccelRange(uint8_t range) {
    writeRegister(BMI160_REG_ACC_RANGE, range);

    switch(range) {
        case BMI160_ACC_RANGE_2G:  accelScale = 16384.0; break;
        case BMI160_ACC_RANGE_4G:  accelScale = 8192.0;  break;
        case BMI160_ACC_RANGE_8G:  accelScale = 4096.0;  break;
        case BMI160_ACC_RANGE_16G: accelScale = 2048.0;  break;
        default: accelScale = 16384.0;
    }
}

void BMI160::setGyroRange(uint8_t range) {
    writeRegister(BMI160_REG_GYR_RANGE, range);

    switch(range) {
        case BMI160_GYR_RANGE_125:  gyroScale = 262.4;  break;
        case BMI160_GYR_RANGE_250:  gyroScale = 131.2;  break;
        case BMI160_GYR_RANGE_500:  gyroScale = 65.6;   break;
        case BMI160_GYR_RANGE_1000: gyroScale = 32.8;   break;
        case BMI160_GYR_RANGE_2000: gyroScale = 16.4;   break;
        default: gyroScale = 16.4;
    }
}