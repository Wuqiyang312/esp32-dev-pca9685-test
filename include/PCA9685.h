#ifndef PCA9685_H
#define PCA9685_H

#include <Arduino.h>
#include <Wire.h>

class PCA9685 {
private:
    uint8_t address;
    uint8_t mode1_value;

    // PCA9685寄存器定义
    static const uint8_t PCA9685_MODE1 = 0x00;
    static const uint8_t PCA9685_MODE2 = 0x01;
    static const uint8_t PCA9685_LED0_ON_L = 0x06;
    static const uint8_t PCA9685_LED0_ON_H = 0x07;
    static const uint8_t PCA9685_LED0_OFF_L = 0x08;
    static const uint8_t PCA9685_LED0_OFF_H = 0x09;
    static const uint8_t PCA9685_PRESCALE = 0xFE;

    void writeReg(uint8_t reg, uint8_t value);
    uint8_t readReg(uint8_t reg);

public:
    PCA9685(uint8_t addr = 0x40);
    bool init();
    void setPWMFreq(uint16_t freq);
    void setPWM(uint8_t channel, uint16_t on, uint16_t off);
    void setServo(uint8_t channel, uint16_t angle);
    void reset();
};

#endif
