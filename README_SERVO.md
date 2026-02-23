# PCA9685 舵机测试程序

## 功能描述
这个程序用于在ESP32上通过PCA9685 PWM驱动板控制舵机。程序会在PCA9685的第一通道（Channel 0）上循环控制舵机，让它在以下三个角度之间移动：
- **0度**（最小角度）
- **90度**（中间位置）
- **180度**（最大角度）

每个角度持续2秒，然后切换到下一个角度。

## 硬件连接

### ESP32与PCA9685的I2C连接：
```
ESP32              PCA9685
GPIO21 (SDA)  -->  SDA
GPIO22 (SCL)  -->  SCL
GND           -->  GND
5V            -->  VCC
```

### PCA9685与舵机的连接：
```
PCA9685 Channel 0  -->  舵机信号线
PCA9685 GND        -->  舵机GND
PCA9685 5V/VCC     -->  舵机VCC
```

## PCA9685 I2C地址
- 默认地址：**0x40**
- 如需修改地址，编辑`src/main.cpp`中的此行：
  ```cpp
  PCA9685 pca(0x40);
  ```

## 编译和上传

### 编译项目：
```bash
pio run -e esp32dev
```

### 上传固件到ESP32：
```bash
pio run -e esp32dev --target upload
```

### 查看串口输出（调试信息）：
```bash
pio device monitor -e esp32dev
```

## 舵机脉宽计算
程序基于50Hz频率（20ms周期）：
- 0度对应脉宽：0.5ms，PWM值为102
- 180度对应脉宽：2.5ms，PWM值为512

## 串口调试输出示例
```
================================
PCA9685 Servo Test Started
================================
I2C initialized on GPIO21(SDA) and GPIO22(SCL)
PCA9685 initialized successfully
Frequency set to 50Hz

Testing servo on channel 0
Target angles: 0°, 90°, 180°
Each angle lasts for 2 seconds
================================

Step 1: Set servo to 0°
Step 2: Set servo to 90°
Step 3: Set servo to 180°
---
Step 1: Set servo to 0°
...
```

## 自定义角度
如需测试其他角度，修改`src/main.cpp`中的：
```cpp
uint16_t servoAngles[3] = {0, 90, 180};
```

## 常见问题

### PCA9685未找到
- 检查I2C连接是否正确
- 确认PCA9685的I2C地址（使用I2C扫描工具）
- 检查电源是否接好

### 舵机不动
- 确认舵机电源连接
- 检查PCA9685的VCC和GND连接
- 用万用表测量PCA9685输出的PWM信号

### 舵机抖动
- 检查电源稳定性
- 确认舵机连接牢固
- 检查I2C总线是否有干扰

## 扩展功能
可以修改程序以控制PCA9685的其他16个通道（0-15）：
```cpp
pca.setServo(channel, angle);  // channel: 0-15, angle: 0-180
```
