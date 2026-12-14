#pragma once

// PID controller with output limited to [-1, 1] and anti-windup.
class PID {
public:
    PID(float kp, float ki, float kd);
    float compute(float target, float measured, float dt);
    void reset();
    void setGains(float kp, float ki, float kd);

private:
    float kp_, ki_, kd_;
    float integral_ = 0.0f;
    float prevError_ = 0.0f;
};