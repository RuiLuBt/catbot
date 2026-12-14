#pragma once
#include <Arduino.h>
#include <ESP32Encoder.h>

// Quadrature wheel encoder: counts pulses and computes wheel speed.
class Encoder {
public:
    Encoder(int pinA, int pinB, float countsPerRev);
    void begin();
    void update(float dt);        // call once per control cycle, dt in seconds
    float getSpeed() const;       // wheel speed [rev/s]
    long getCount() const;        // accumulated count since begin()

private:
    int pinA_, pinB_;
    float countsPerRev_;          // counts per wheel revolution
    ESP32Encoder enc_;
    long lastCount_ = 0;
    float speed_ = 0.0f;
};