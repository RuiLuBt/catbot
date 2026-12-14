#include "encoder.h"

Encoder::Encoder(int pinA, int pinB, float countsPerRev)
    : pinA_(pinA), pinB_(pinB), countsPerRev_(countsPerRev) {}

void Encoder::begin() {
    ESP32Encoder::useInternalWeakPullResistors = puType::up;  // enable internal pull-ups
    enc_.attachFullQuad(pinA_, pinB_);  // 4x decoding: count rising and falling edges of A and B
    enc_.clearCount();
    lastCount_ = 0;
}

// Call once per control cycle. dt = time since the last call [s].
void Encoder::update(float dt) {
    long currentCount = enc_.getCount();
    long delta = currentCount - lastCount_;
    speed_ = delta / countsPerRev_ / dt;   // [rev/s]
    lastCount_ = currentCount;
}

float Encoder::getSpeed() const {
    return speed_;
}

// Count at the last update() call
long Encoder::getCount() const {
    return lastCount_;
}