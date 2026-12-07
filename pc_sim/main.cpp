#include <iostream>
#include "fake_motor.h"
#include "pid.h"

using namespace std;

int main() {
    FakeMotor motor(2.4f, 0.2f);
    float dt = 0.01f;

    PID pid(0.5f, 2.5f, 0.0f);
    float target = 1.0f;   // 目标：1.0 rev/s


    for(int i=1; i<=100; i++){

        float pwm = pid.compute(target, motor.getSpeed(), dt);
        motor.update(pwm,dt);

        if(i%10 == 0){
            cout<<"time: "<<i*dt<<" second\n";
            cout<<"pwm: "<<pwm<<"\n";
            cout<<"speed:"<<motor.getSpeed()<<"rev/s\n";

        }
    }

    return 0;
}