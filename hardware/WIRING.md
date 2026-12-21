# CatBot wiring sheet

Last updated: 2026-12-17

## 1. Power

The 12 V battery feeds the motor driver and the buck converter through the fuse and switch; the buck’s 5 V powers the Raspberry Pi and the servos; the ESP32 is powered over USB from the Pi.

| From | To | Note |
| --- | --- | --- |
| Battery + | Fuse 7.5 A → switch → Wago (+12 V) | Charge port sits before the switch, directly on the battery |
| Wago (+12 V) | MDD3A **VB+**, buck **IN+** |  |
| Battery − | Wago (−) → MDD3A **VB−**, buck **IN−** |  |
| Buck USB-A | Raspberry Pi 5 USB-C | Short, thick cable |
| Buck 5 V terminal + / − | 5 V Wago / GND Wago | Servo power, never from ESP32 3V3 |
| Raspberry Pi USB | ESP32 USB | Power + serial |

## 2. MDD3A motor driver

Left screw terminals go to the motors, the right header goes to the ESP32; **5VO is an output: leave it unconnected**.

| MDD3A pin | ESP32 | Wire colour |
| --- | --- | --- |
| M1A | GPIO 25 | Yellow |
| M1B | GPIO 26 | Orange |
| M2A | GPIO 27 | Green |
| M2B | GPIO 14 | Blue |
| GND | GND Wago | Black |
| 5VO | Not connected | — |

## 3. Motors (JGB37-520, 6 wires)

Count from the N1 end of the connector: red/white = motor power, black/blue = encoder power, yellow/green = encoder signals.

| Colour | Label | Left motor | Right motor |
| --- | --- | --- | --- |
| Red | N1 (motor) | MDD3A M1A terminal | MDD3A M2A terminal |
| Black | GND | GND Wago | GND Wago |
| Yellow | C1 (phase A) | GPIO 32 | GPIO 18 |
| Green | C2 (phase B) | GPIO 33 | GPIO 19 |
| Blue | VCC | 3V3 Wago | 3V3 Wago |
| White | N2 (motor) | MDD3A M1B terminal | MDD3A M2B terminal |

Red/white swapped = reversed direction; yellow/green swapped = reversed count sign; **never swap black and blue**.

## 4. Servos (MG90S × 2)

| Colour | Function | Pan servo | Tilt servo |
| --- | --- | --- | --- |
| Yellow | Signal | GPIO 13 | GPIO 23 |
| Red | +5 V | 5 V Wago | 5 V Wago |
| Brown | GND | GND Wago | GND Wago |

## 5. Wago distribution points

| Wago | Wires in it |
| --- | --- |
| 3V3 | ESP32 3V3, both encoder blue wires |
| 5 V | Buck 5 V +, both servo red wires |
| GND | ESP32 GND, MDD3A GND pin, both encoder black wires, both servo brown wires, buck 5 V − |

The whole system shares one ground; motor current returns from MDD3A VB− straight to the battery.

## 6. ESP32 pin map

| GPIO | Use | Status |
| --- | --- | --- |
| 25, 26 | Left motor PWM (M1A, M1B) | Used |
| 27, 14 | Right motor PWM (M2A, M2B) | Used |
| 32, 33 | Left encoder A, B | Used |
| 18, 19 | Right encoder A, B | Used |
| 13, 23 | Pan / tilt servo | Used |
| 21, 22 | I²C, reserved for ToF sensor | Free |
| 34 | Battery voltage ADC (input only) | Free |
| 35, 36, 39 | Input only, ADC | Free |
| 4, 16, 17 | General IO (e.g. LED strip on 16) | Free |

Avoid strapping pins 0, 2, 12, 15; pins 6–11 are reserved for flash.

## 7. First power-on

1. Wheels off the ground; Raspberry Pi unplugged.
2. Switch on and measure the buck output: about 5 V.
3. Switch off, plug in the Pi, switch on again.
4. Check motor direction with the MDD3A test buttons (M1A, M1B, M2A, M2B).
5. Flash the firmware and test with serial commands.

Smoke, heat or a burning smell: switch off immediately.
