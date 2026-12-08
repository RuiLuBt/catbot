// lib/Motor/motor.h
#pragma once
#include <Arduino.h>

class Motor {
public:
    Motor(int pinA, int pinB);          
    void begin();
    void setSpeed(float cmd);
    void stop();

private:
    int pinA_, pinB_;                    
    static const int PWM_FREQ = 20000;
    static const int PWM_RES  = 10;
    static const int PWM_MAX  = 1023;
};