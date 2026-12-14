#include <Arduino.h>
#include "motor.h"
#include "encoder.h"
#include "pid.h"                                  

// ---------- Hardware ----------
Motor leftMotor(25, 26);    // Left motor:  GPIO 25/26 -> MDD3A M1A/M1B
Motor rightMotor(27, 14);   // Right motor: GPIO 27/14 -> MDD3A M2A/M2B

const float COUNTS_PER_REV = 11 * 4 * 56;   // TODO: verify gear ratio
Encoder leftEncoder(32, 33, COUNTS_PER_REV);
Encoder rightEncoder(18, 19, COUNTS_PER_REV);

// ---------- Control ----------                   
PID leftPID(0.5f, 2.5f, 0.0f);    // start values from the simulation
PID rightPID(0.5f, 2.5f, 0.0f);

bool usePID = false;                       // start in open loop, switch with "M,1"
const float MAX_SPEED_RPS      = 2.5f;     // V = 1.0 means 2.5 rev/s in PID mode
const float MAX_STEP_PER_CYCLE = 0.02f;    // ramp: 0 -> 1 takes 50 cycles = 0.5 s
const float STOP_SPEED_RPS     = 0.05f;    // below this the wheel counts as stopped

float rampLeft  = 0.0f;   // ramped command actually used
float rampRight = 0.0f;

// ---------- Timing ----------
const unsigned long CONTROL_PERIOD_MS   = 10;    // 100 Hz control loop
const unsigned long TELEMETRY_PERIOD_MS = 100;   // 10 Hz feedback to Pi
const unsigned long CMD_TIMEOUT_MS      = 500;   // watchdog

unsigned long lastControlTime   = 0;
unsigned long lastTelemetryTime = 0;
unsigned long lastCmdTime       = 0;

// ---------- Command state ----------
float cmdLeft  = 0.0f;
float cmdRight = 0.0f;

// ---------- Non-blocking serial ----------
const size_t RX_BUF_SIZE = 64;
char rxBuf[RX_BUF_SIZE];
size_t rxLen = 0;

// Reads available bytes without blocking.
// Returns true when a complete line is in rxBuf (null-terminated).
bool readLine() {
    while (Serial.available()) {
        char c = Serial.read();

        if (c == '\n') {               // end of line: terminate and reset
            rxBuf[rxLen] = '\0';
            rxLen = 0;
            return true;
        }
        if (c == '\r') {               // ignore carriage return
            continue;
        }
        if (rxLen < RX_BUF_SIZE - 1) { // keep 1 byte for '\0'
            rxBuf[rxLen] = c;
            rxLen += 1;
        } else {                       // line too long: discard
            rxLen = 0;
        }
    }
    return false;
}

// Move 'current' towards 'target' by at most 'maxStep'     
float rampTo(float current, float target, float maxStep) {
    if (target-current>maxStep){
        return current + maxStep;
    }
    else if(target - current < -maxStep){
        return current - maxStep;
    }
    else{
        return target;
    }
}

void handleCommand(const char* line) {
    float a, b, c;
    int mode;
    // input V,0.4,0.4 set speed of both motor
    if (sscanf(line, "V,%f,%f", &a, &b) == 2) {
        cmdLeft  = a;
        cmdRight = b;
        lastCmdTime = millis();
    }
    // input M,1 change Mode (PID active or not)
    else if (sscanf(line, "M,%d", &mode) == 1) {            
        usePID = (mode == 1);
        leftPID.reset();
        rightPID.reset();
        Serial.printf("Mode: %s\n", usePID ? "PID" : "open loop");
    }
    // input K,0.5,0.5,0.5 set gains of PID
    else if (sscanf(line, "K,%f,%f,%f", &a, &b, &c) == 3) {  
        leftPID.setGains(a,b,c);
        leftPID.reset();
        rightPID.setGains(a,b,c);
        rightPID.reset();
        Serial.printf("Gains: kp=%.3f ki=%.3f kd=%.3f\n", a, b, c);
    }
    else {
        Serial.printf("Unknown command: %s\n", line);
    }
}

void setup() {
    Serial.begin(115200);
    leftMotor.begin();
    rightMotor.begin();
    leftEncoder.begin();
    rightEncoder.begin();
    Serial.println("Ready");
}

void loop() {
    // 1) Serial: never blocks
    if (readLine()) {
        handleCommand(rxBuf);
    }

    unsigned long now = millis();

    // 2) Control loop every CONTROL_PERIOD_MS
    if (now - lastControlTime >= CONTROL_PERIOD_MS) {
        float dt = (now - lastControlTime) / 1000.0f;
        lastControlTime = now;

        leftEncoder.update(dt);
        rightEncoder.update(dt);

        // Watchdog: no command for too long -> target 0
        if (now - lastCmdTime > CMD_TIMEOUT_MS) {
            cmdLeft  = 0.0f;
            cmdRight = 0.0f;
        }

        // Ramp: limit how fast the command can change         
        rampLeft  = rampTo(rampLeft,  cmdLeft,  MAX_STEP_PER_CYCLE);
        rampRight = rampTo(rampRight, cmdRight, MAX_STEP_PER_CYCLE);

        if (usePID) {
            float targetLeft = rampLeft * MAX_SPEED_RPS;
            float targetRight = rampRight * MAX_SPEED_RPS;
            float speedLeft  = leftEncoder.getSpeed();
            float speedRight  = rightEncoder.getSpeed();
            if(targetLeft == 0 && fabs(speedLeft)<STOP_SPEED_RPS){
                leftPID.reset(); 
                leftMotor.stop();
            }
            else{
                leftMotor.setSpeed(leftPID.compute(targetLeft, speedLeft, dt));
            }
            if(targetRight == 0 && fabs(speedRight)<STOP_SPEED_RPS){
                rightPID.reset(); 
                rightMotor.stop();
            }
            else{
                rightMotor.setSpeed(rightPID.compute(targetRight, speedRight, dt));
            }
        } else {
            // Open loop: the ramped value is the PWM duty
            leftMotor.setSpeed(rampLeft);
            rightMotor.setSpeed(rampRight);
        }
    }

    // 3) Telemetry every TELEMETRY_PERIOD_MS
    if (now - lastTelemetryTime >= TELEMETRY_PERIOD_MS) {
        lastTelemetryTime = now;
        Serial.printf("E,%.3f,%.3f,%ld,%ld\n",
                      leftEncoder.getSpeed(),
                      rightEncoder.getSpeed(),
                      leftEncoder.getCount(),
                      rightEncoder.getCount());
    }
}