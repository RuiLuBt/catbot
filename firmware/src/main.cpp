#include <Arduino.h>
#include "motor.h"

Motor leftMotor(25, 26);   // 引脚 25、26，PWM 通道 0、1

void setup() {
    Serial.begin(115200);
    leftMotor.begin();
    Serial.println("Ready. Type a number between -1 and 1:");
}

void loop() {
    if (Serial.available()) {
        String line = Serial.readStringUntil('\n');  // 读一整行
        line.trim();                                 // 去掉首尾的空格和 \r
        if (line.length() == 0) return;              // 空行就忽略

        float cmd = line.toFloat();
        leftMotor.setSpeed(cmd);
    }
}