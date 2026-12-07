#include "pid.h"

PID::PID(float kp, float ki, float kd) : kp_(kp), ki_(ki), kd_(kd) {}

float PID::compute(float target, float measured, float dt) {
    float error = target - measured;
    integral_ += error * dt;
    float derivative = (error - prevError_) / dt;
    prevError_ = error;
    float output = kp_ * error + ki_ * integral_ + kd_ * derivative;
    if (output > 1.0f) { output = 1.0f; }
    if (output < -1.0f) { output = -1.0f; }
    return output;
}