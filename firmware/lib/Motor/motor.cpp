// lib/Motor/motor.cpp
#include "motor.h"

Motor::Motor(int pinA, int pinB) : pinA_(pinA), pinB_(pinB) {}

void Motor::begin() {
    // Core 3.x API: set frequency, resolution and attach the pin in one call
    ledcAttach(pinA_, PWM_FREQ, PWM_RES);
    ledcAttach(pinB_, PWM_FREQ, PWM_RES);
    stop();
}

// cmd: -1.0 (full reverse) ... 1.0 (full forward)
void Motor::setSpeed(float cmd) {
    cmd = constrain(cmd, -1.0f, 1.0f);
    int duty = (int)(fabs(cmd) * PWM_MAX);

    if (cmd > 0) {
        ledcWrite(pinA_, duty);
        ledcWrite(pinB_, 0);
    } else if (cmd < 0) {
        ledcWrite(pinA_, 0);
        ledcWrite(pinB_, duty);
    } else {
        stop();   // also catches NaN: an invalid command stops the motor
    }
}

// Both driver inputs low
void Motor::stop() {
    ledcWrite(pinA_, 0);
    ledcWrite(pinB_, 0);
}