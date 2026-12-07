#pragma once

class FakeMotor {
public:
    // 构造函数：设置 K 和 tau
    FakeMotor(float k, float tau);

    // 给一个 PWM（-1.0 到 1.0），模拟经过 dt 秒后的速度
    void update(float pwm, float dt);

    float getSpeed() const;

private:
    float k_;
    float tau_;
    float speed_ = 0.0f;
};
