#pragma once
#include <Arduino.h>
#include <ESP32Encoder.h>

class Encoder {
public:
    Encoder(int pinA, int pinB, float countsPerRev);
    void begin();
    void update(float dt);        // 每个控制周期调用一次
    float getSpeed() const;       // 轮子转速 rev/s
    long getCount() const;        // 累计计数

private:
    int pinA_, pinB_;
    float countsPerRev_;
    ESP32Encoder enc_;
    long lastCount_ = 0;
    float speed_ = 0.0f;
};