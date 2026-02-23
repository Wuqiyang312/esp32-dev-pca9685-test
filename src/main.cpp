#include <Arduino.h>
#include <Wire.h>
#include "PCA9685.h"

// PCA9685对象，地址为0x40（默认地址）
PCA9685 pca(0x40);

// I2C配置（ESP32）
#define SDA_PIN 21
#define SCL_PIN 22

// 舵机参数
#define SERVO_CHANNEL_1 0     // 第1个舵机 - 通道0
#define SERVO_CHANNEL_2 1     // 第2个舵机 - 通道1
#define SERVO_CHANNEL_3 2     // 第3个舵机 - 通道2
#define FREQUENCY 50          // 舵机频率50Hz

// 每个舵机的目标角度序列（所有舵机转动一致）
uint16_t servoAngles1[3] = {100, 40, 100};      // 舵机1的角度序列
uint16_t servoAngles2[3] = {100, 40, 100};      // 舵机2的角度序列（与舵机1相同）
uint16_t servoAngles3[3] = {100, 40, 100};      // 舵机3的角度序列（与舵机1相同）

int currentAngleIndex = 0;  // 当前角度索引

void setup() {
  // 初始化串口用于调试
  Serial.begin(115200);
  delay(100);
  Serial.println("\n\n================================");
  Serial.println("PCA9685 Servo Test Started");
  Serial.println("================================");

  // 初始化I2C
  Wire.begin(SDA_PIN, SCL_PIN);
  Serial.println("I2C initialized on GPIO21(SDA) and GPIO22(SCL)");
  delay(100);

  // 初始化PCA9685
  if (!pca.init()) {
    Serial.println("ERROR: PCA9685 not found!");
    Serial.println("Please check I2C connection and address (0x40)");
    while (1) {
      delay(1000);
    }
  }

  Serial.println("PCA9685 initialized successfully");
  Serial.println("Frequency set to 50Hz");
  Serial.println("\nTesting 3 servos (synchronized motion):");
  Serial.println("All servos: 0° → 90° → 180°");
  Serial.println("Each angle lasts for 2 seconds");
  Serial.println("================================\n");
}

void loop() {
  // 获取当前3个舵机的目标角度
  uint16_t targetAngle1 = servoAngles1[currentAngleIndex];
  uint16_t targetAngle2 = servoAngles2[currentAngleIndex];
  uint16_t targetAngle3 = servoAngles3[currentAngleIndex];

  // 同时设置3个舵机到指定角度
  pca.setServo(SERVO_CHANNEL_1, targetAngle1);
  pca.setServo(SERVO_CHANNEL_2, targetAngle2);
  pca.setServo(SERVO_CHANNEL_3, targetAngle3);

  // 打印调试信息
  Serial.printf("Step %d:\n", currentAngleIndex + 1);
  Serial.printf("  Servo 1 (CH0): %d°\n", targetAngle1);
  Serial.printf("  Servo 2 (CH1): %d°\n", targetAngle2);
  Serial.printf("  Servo 3 (CH2): %d°\n", targetAngle3);

  // 暂停2秒让舵机移动到目标位置
  delay(4000);

  // 切换到下一个角度步骤
  currentAngleIndex = (currentAngleIndex + 1) % 3;

  // 在新一轮前打印分隔线
  if (currentAngleIndex == 0) {
    Serial.println("---");
  }
}

