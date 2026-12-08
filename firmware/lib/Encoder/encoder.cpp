#include "encoder.h"

Encoder::Encoder(int pinA, int pinB, float countsPerRev)
    : pinA_(pinA), pinB_(pinB), countsPerRev_(countsPerRev) {}

void Encoder::begin() {
    ESP32Encoder::useInternalWeakPullResistors = puType::up;  // 打开内部上拉电阻
    enc_.attachFullQuad(pinA_, pinB_);   // 四倍频：A、B 的上升沿和下降沿都计数
    enc_.clearCount();
    lastCount_ = 0;
}

void Encoder::update(float dt) {
    // TODO 1: 用 enc_.getCount() 读当前计数，存到一个 long 变量里
    long currentCount = enc_.getCount();
    // TODO 2: 算出和 lastCount_ 的差值 delta
    long delta = currentCount - lastCount_;
    // TODO 3: speed_ = delta / countsPerRev_ / dt
    speed_ = delta / countsPerRev_ / dt;
    // TODO 4: 把当前计数存到 lastCount_，留给下一次用
    lastCount_ = currentCount;
}

float Encoder::getSpeed() const {
    return speed_;
}

long Encoder::getCount() const {
    // TODO 5: 返回当前计数
    return lastCount_;
}