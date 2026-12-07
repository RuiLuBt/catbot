#pragma once

class PID {
public:
    PID(float kp, float ki, float kd);
    float compute(float target, float measured, float dt);

private:
    float kp_, ki_, kd_;
    float integral_ = 0.0f;
    float prevError_ = 0.0f;
};