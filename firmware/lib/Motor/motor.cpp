// lib/Motor/motor.cpp
#include "motor.h"

Motor::Motor(int pinA, int pinB) : pinA_(pinA), pinB_(pinB) {}

void Motor::begin() {
    ledcAttach(pinA_, PWM_FREQ, PWM_RES);   // 一步完成：设置频率、分辨率，并绑定引脚
    ledcAttach(pinB_, PWM_FREQ, PWM_RES);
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
        ledcWrite(pinA_, duty); 
        ledcWrite(pinB_, 0);
    }
    //         cmd < 0：反过来
    else if (cmd<0)
    {
        ledcWrite(pinA_, 0); 
        ledcWrite(pinB_, duty);
    }
    else
    {
        stop();
    }
    
    //         cmd == 0：调用 stop()
}

void Motor::stop() {
    // TODO 4: 两个通道都写 0
    ledcWrite(pinA_,0);
    ledcWrite(pinB_,0);
}