#include <Arduino.h>
#include "motor.h"

Motor leftMotor(25, 26);   // Left motor: ESP32 GPIO 25/26 -> MDD3A inputs M1A/M1B
Motor rightMotor(27, 14);  // Right motor: ESP32 GPIO 27/14 -> MDD3A inputs M2A/M2B
unsigned long lastCmdTime = 0;
const unsigned long CMD_TIMEOUT = 500;   // ms

void setup() {
    Serial.begin(115200);
    leftMotor.begin();
    rightMotor.begin();
    Serial.println("Ready. Type a number between -1 and 1:");
}

void loop() {
    if (Serial.available()) {
        String line = Serial.readStringUntil('\n');
        line.trim();
        if (line.length() == 0) return;

        float left, right;
        int n = sscanf(line.c_str(), "V,%f,%f", &left, &right);

        if (n == 2) {
            leftMotor.setSpeed(left);
            rightMotor.setSpeed(right);
            lastCmdTime = millis();
        } else {
            Serial.printf("Unknown command: %s\n", line.c_str());
        }
    }

    if (millis() - lastCmdTime > CMD_TIMEOUT) {
        leftMotor.stop();
        rightMotor.stop();
    }
}