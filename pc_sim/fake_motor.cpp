 #include "fake_motor.h"
 
 // 构造函数：设置 K 和 tau
FakeMotor::FakeMotor(float k, float tau) : k_(k), tau_(tau) {}

    // 给一个 PWM（-1.0 到 1.0），模拟经过 dt 秒后的速度
void FakeMotor::update(float pwm, float dt) {
    // 更新 speed_
    speed_ += (k_*pwm - speed_)*dt/tau_;
}

float FakeMotor::getSpeed() const {
    // 返回当前速度
    return speed_;
}