// lib/Motor/motor.cpp
#include "motor.h"

Motor::Motor(int pinA, int pinB, int chA, int chB)
    : pinA_(pinA), pinB_(pinB), chA_(chA), chB_(chB) {}

void Motor::begin() {
    ledcSetup(chA_, PWM_FREQ, PWM_RES);   // 设置通道的频率和分辨率
    ledcSetup(chB_, PWM_FREQ, PWM_RES);
    ledcAttachPin(pinA_, chA_);           // 把引脚绑定到通道
    ledcAttachPin(pinB_, chB_);
    stop();
}

void Motor::setSpeed(float cmd) {
    // TODO 1: 把 cmd 限制在 -1.0 ~ 1.0
    cmd = constrain(cmd, -1.0f, 1.0f);
    // TODO 2: 算出占空比 duty = |cmd| × PWM_MAX，转成 int
    int duty = (int)(fabs(cmd)* PWM_MAX);
    // TODO 3: cmd > 0：ledcWrite(chA_, duty)，ledcWrite(chB_, 0)
    if(cmd>0)
    {
        ledcWrite(chA_, duty); 
        ledcWrite(chB_, 0);
    }
    //         cmd < 0：反过来
    else if (cmd<0)
    {
        ledcWrite(chA_, 0); 
        ledcWrite(chB_, duty);
    }
    else
    {
        stop();
    }
    
    //         cmd == 0：调用 stop()
}

void Motor::stop() {
    // TODO 4: 两个通道都写 0
    ledcWrite(chA_,0);
    ledcWrite(chB_,0);
}