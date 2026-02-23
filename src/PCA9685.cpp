#include "PCA9685.h"

PCA9685::PCA9685(uint8_t addr) {
    address = addr;
    mode1_value = 0x01;
}

bool PCA9685::init() {
    Wire.beginTransmission(address);
    Wire.write(PCA9685_MODE1);
    if (Wire.endTransmission() != 0) {
        return false;
    }

    // 重置设备
    reset();

    // 设置MODE1寄存器：禁用自动增量
    writeReg(PCA9685_MODE1, 0x00);
    delay(50);

    // 设置MODE2寄存器：输出驱动为推挽
    writeReg(PCA9685_MODE2, 0x04);

    // 设置默认频率为50Hz（舵机频率）
    setPWMFreq(50);

    return true;
}

void PCA9685::writeReg(uint8_t reg, uint8_t value) {
    Wire.beginTransmission(address);
    Wire.write(reg);
    Wire.write(value);
    Wire.endTransmission();
}

uint8_t PCA9685::readReg(uint8_t reg) {
    Wire.beginTransmission(address);
    Wire.write(reg);
    Wire.endTransmission();

    Wire.requestFrom(address, (uint8_t)1);
    uint8_t value = Wire.read();
    return value;
}

void PCA9685::setPWMFreq(uint16_t freq) {
    float prescale = (25000000.0 / (4096 * freq)) - 1;
    uint8_t prescaleValue = (uint8_t)floor(prescale + 0.5);

    uint8_t oldMode = readReg(PCA9685_MODE1);
    uint8_t newMode = (oldMode & 0x7F) | 0x10;  // 设置SLEEP位

    writeReg(PCA9685_MODE1, newMode);
    writeReg(PCA9685_PRESCALE, prescaleValue);
    writeReg(PCA9685_MODE1, oldMode);

    delay(5);
    writeReg(PCA9685_MODE1, oldMode | 0x80);  // 清除SLEEP位，启用输出
}

void PCA9685::setPWM(uint8_t channel, uint16_t on, uint16_t off) {
    if (channel > 15) return;

    uint8_t led_on_l = PCA9685_LED0_ON_L + 4 * channel;
    uint8_t led_on_h = PCA9685_LED0_ON_H + 4 * channel;
    uint8_t led_off_l = PCA9685_LED0_OFF_L + 4 * channel;
    uint8_t led_off_h = PCA9685_LED0_OFF_H + 4 * channel;

    writeReg(led_on_l, on & 0xFF);
    writeReg(led_on_h, (on >> 8) & 0x1F);
    writeReg(led_off_l, off & 0xFF);
    writeReg(led_off_h, (off >> 8) & 0x1F);
}

void PCA9685::setServo(uint8_t channel, uint16_t angle) {
    // 舵机脉冲宽度范围：0.5ms - 2.5ms
    // 对应角度范围：0 - 180度
    // 在50Hz (20ms周期) 下：
    // 0度：0.5ms * 4096 / 20ms = 102
    // 180度：2.5ms * 4096 / 20ms = 512

    uint16_t pulseLength = map(angle, 0, 180, 102, 512);
    setPWM(channel, 0, pulseLength);
}

void PCA9685::reset() {
    // 发送软件重置命令
    Wire.beginTransmission(0x00);
    Wire.write(0x06);
    Wire.endTransmission();
    delay(10);
}
