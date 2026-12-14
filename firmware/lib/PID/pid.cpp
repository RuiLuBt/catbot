#include "pid.h"

PID::PID(float kp, float ki, float kd) : kp_(kp), ki_(ki), kd_(kd) {}

// Clear the controller state, e.g. when stopping or switching modes
void PID::reset() {
    integral_ = 0.0f;
    prevError_ = 0.0f;
}

void PID::setGains(float kp, float ki, float kd) {
    kp_ = kp;
    ki_ = ki;
    kd_ = kd;
}

// Returns the control output, limited to [-1, 1]
float PID::compute(float target, float measured, float dt) {
    float error = target - measured;
    float derivative = (error - prevError_) / dt;
    prevError_ = error;

    float newIntegral = integral_ + error * dt;
    float output = kp_ * error + ki_ * newIntegral + kd_ * derivative;

    // Anti-windup: only accept the new integral if the output is not saturated
    if (output >= -1.0f && output <= 1.0f) {
        integral_ = newIntegral;
    } else {
        if (output > 1.0f)  { output = 1.0f; }
        if (output < -1.0f) { output = -1.0f; }
    }

    return output;
}