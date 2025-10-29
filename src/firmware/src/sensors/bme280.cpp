#include "sensors/bme280.h"

BME280::BME280() : t_fine(0), i2cAddress(BME280_I2C_ADDR) {
    memset(&calib, 0, sizeof(BME280CalibData));
}

bool BME280::init() {
    writeRegister(BME280_REG_SOFTRESET, 0xB6);
    delay(10);

    if (readRegister(BME280_REG_CHIPID) != 0x60) {
        return false;
    }

    readCalibrationData();

    writeRegister(BME280_REG_CTRL_HUM, BME280_SAMPLING_X1);
    writeRegister(BME280_REG_CONFIG, 0x00);
    writeRegister(BME280_REG_CTRL_MEAS, (BME280_SAMPLING_X1 << 5) | (BME280_SAMPLING_X1 << 2) | BME280_MODE_NORMAL);

    return true;
}

void BME280::forcedMeasurement() {
    uint8_t ctrl_meas = (BME280_SAMPLING_X1 << 5) | (BME280_SAMPLING_X1 << 2) | BME280_MODE_FORCED;
    writeRegister(BME280_REG_CTRL_MEAS, ctrl_meas);

    while (readRegister(BME280_REG_STATUS) & 0x08) {
        delay(1);
    }
}

BME280Data BME280::read() {
    BME280Data data = {0};

    Wire.beginTransmission(i2cAddress);
    Wire.write(BME280_REG_PRESSUREDATA);
    Wire.endTransmission();
    Wire.requestFrom(i2cAddress, (uint8_t)8);

    if (Wire.available() < 8) {
        data.valid = false;
        return data;
    }

    int32_t adc_P = ((uint32_t)Wire.read() << 16) | ((uint32_t)Wire.read() << 8) | Wire.read();
    adc_P >>= 4;

    int32_t adc_T = ((uint32_t)Wire.read() << 16) | ((uint32_t)Wire.read() << 8) | Wire.read();
    adc_T >>= 4;

    int32_t adc_H = ((uint32_t)Wire.read() << 8) | Wire.read();

    int32_t temp_int = compensateTemperature(adc_T);
    uint32_t press_int = compensatePressure(adc_P);
    uint32_t hum_int = compensateHumidity(adc_H);

    data.temperature = temp_int / 100.0f;
    data.pressure = press_int / 256.0f;
    data.humidity = hum_int / 1024.0f;
    data.valid = true;

    return data;
}

bool BME280::isReady() {
    return (readRegister(BME280_REG_STATUS) & 0x08) == 0;
}

uint8_t BME280::readRegister(uint8_t reg) {
    Wire.beginTransmission(i2cAddress);
    Wire.write(reg);
    Wire.endTransmission();
    Wire.requestFrom(i2cAddress, (uint8_t)1);
    return Wire.read();
}

void BME280::writeRegister(uint8_t reg, uint8_t value) {
    Wire.beginTransmission(i2cAddress);
    Wire.write(reg);
    Wire.write(value);
    Wire.endTransmission();
}

uint16_t BME280::read16_LE() {
    uint16_t value = Wire.read();
    value |= (uint16_t)Wire.read() << 8;
    return value;
}

int16_t BME280::readS16_LE() {
    return (int16_t)read16_LE();
}

void BME280::readCalibrationData() {
    Wire.beginTransmission(i2cAddress);
    Wire.write(BME280_REG_DIG_T1);
    Wire.endTransmission();
    Wire.requestFrom(i2cAddress, (uint8_t)26);

    calib.dig_T1 = read16_LE();
    calib.dig_T2 = readS16_LE();
    calib.dig_T3 = readS16_LE();

    calib.dig_P1 = read16_LE();
    calib.dig_P2 = readS16_LE();
    calib.dig_P3 = readS16_LE();
    calib.dig_P4 = readS16_LE();
    calib.dig_P5 = readS16_LE();
    calib.dig_P6 = readS16_LE();
    calib.dig_P7 = readS16_LE();
    calib.dig_P8 = readS16_LE();
    calib.dig_P9 = readS16_LE();

    Wire.read();
    calib.dig_H1 = Wire.read();

    Wire.beginTransmission(i2cAddress);
    Wire.write(BME280_REG_DIG_H2);
    Wire.endTransmission();
    Wire.requestFrom(i2cAddress, (uint8_t)7);

    calib.dig_H2 = readS16_LE();
    calib.dig_H3 = Wire.read();

    uint8_t e4 = Wire.read();
    uint8_t e5 = Wire.read();
    uint8_t e6 = Wire.read();

    calib.dig_H4 = (e4 << 4) | (e5 & 0x0F);
    calib.dig_H5 = (e6 << 4) | (e5 >> 4);
    calib.dig_H6 = (int8_t)Wire.read();
}

int32_t BME280::compensateTemperature(int32_t adc_T) {
    int32_t var1, var2, T;
    var1 = ((((adc_T >> 3) - ((int32_t)calib.dig_T1 << 1))) * ((int32_t)calib.dig_T2)) >> 11;
    var2 = (((((adc_T >> 4) - ((int32_t)calib.dig_T1)) * ((adc_T >> 4) - ((int32_t)calib.dig_T1))) >> 12) *
            ((int32_t)calib.dig_T3)) >> 14;
    t_fine = var1 + var2;
    T = (t_fine * 5 + 128) >> 8;
    return T;
}

uint32_t BME280::compensatePressure(int32_t adc_P) {
    int64_t var1, var2, p;
    var1 = ((int64_t)t_fine) - 128000;
    var2 = var1 * var1 * (int64_t)calib.dig_P6;
    var2 = var2 + ((var1 * (int64_t)calib.dig_P5) << 17);
    var2 = var2 + (((int64_t)calib.dig_P4) << 35);
    var1 = ((var1 * var1 * (int64_t)calib.dig_P3) >> 8) + ((var1 * (int64_t)calib.dig_P2) << 12);
    var1 = (((((int64_t)1) << 47) + var1)) * ((int64_t)calib.dig_P1) >> 33;

    if (var1 == 0) return 0;

    p = 1048576 - adc_P;
    p = (((p << 31) - var2) * 3125) / var1;
    var1 = (((int64_t)calib.dig_P9) * (p >> 13) * (p >> 13)) >> 25;
    var2 = (((int64_t)calib.dig_P8) * p) >> 19;
    p = ((p + var1 + var2) >> 8) + (((int64_t)calib.dig_P7) << 4);

    return (uint32_t)p;
}

uint32_t BME280::compensateHumidity(int32_t adc_H) {
    int32_t v_x1_u32r;
    v_x1_u32r = (t_fine - ((int32_t)76800));
    v_x1_u32r = (((((adc_H << 14) - (((int32_t)calib.dig_H4) << 20) -
                   (((int32_t)calib.dig_H5) * v_x1_u32r)) + ((int32_t)16384)) >> 15) *
                 (((((((v_x1_u32r * ((int32_t)calib.dig_H6)) >> 10) *
                     (((v_x1_u32r * ((int32_t)calib.dig_H3)) >> 11) + ((int32_t)32768))) >> 10) +
                    ((int32_t)2097152)) * ((int32_t)calib.dig_H2) + 8192) >> 14));

    v_x1_u32r = (v_x1_u32r - (((((v_x1_u32r >> 15) * (v_x1_u32r >> 15)) >> 7) *
                               ((int32_t)calib.dig_H1)) >> 4));
    v_x1_u32r = (v_x1_u32r < 0) ? 0 : v_x1_u32r;
    v_x1_u32r = (v_x1_u32r > 419430400) ? 419430400 : v_x1_u32r;

    return (uint32_t)(v_x1_u32r >> 12);
}