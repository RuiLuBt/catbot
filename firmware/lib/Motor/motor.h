// lib/Motor/motor.h
#pragma once
#include <Arduino.h>

// DC motor driven by two PWM pins of an H-bridge (e.g. Cytron MDD3A).
class Motor {
public:
    Motor(int pinA, int pinB);
    void begin();
    void setSpeed(float cmd);   // -1.0 (full reverse) ... 1.0 (full forward)
    void stop();

private:
    int pinA_, pinB_;
    static const int PWM_FREQ = 20000;   // 20 kHz: above the audible range
    static const int PWM_RES  = 10;      // 10-bit resolution
    static const int PWM_MAX  = 1023;    // 2^10 - 1
};