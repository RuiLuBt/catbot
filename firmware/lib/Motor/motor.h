// lib/Motor/motor.h
#pragma once
#include <Arduino.h>

class Motor {
public:
    // pinA/pinB: 接 MDD3A 的两个输入；chA/chB: ESP32 的 PWM 通道号（0~15，每个引脚一个）
    Motor(int pinA, int pinB, int chA, int chB);
    void begin();
    void setSpeed(float cmd);   // cmd: -1.0 ~ 1.0
    void stop();

private:
    int pinA_, pinB_, chA_, chB_;
    static const int PWM_FREQ = 20000;  // 20 kHz，听不到电机啸叫
    static const int PWM_RES  = 10;     // 10 位：占空比 0~1023
    static const int PWM_MAX  = 1023;
};