# CatBot 🐱🤖

A small differential-drive robot that drives around my home, finds my four cats and streams video to my phone.

The robot itself is a learning vehicle: the goal is to build a complete robotics stack end to end — embedded firmware in C++, ROS 2 on a Raspberry Pi, a phone interface, and later on-board AI for detecting and identifying individual cats (two of them look almost identical).

> **Status:** early development (December 2026). Firmware for motor control, encoder feedback and the serial protocol is written and compiles; hardware bring-up of the drivetrain is next. See [Roadmap](#roadmap).

## System architecture

```mermaid
flowchart LR
    Phone["📱 Phone browser<br/>joystick + video"] -- "WiFi / rosbridge" --> Pi
    subgraph Pi["Raspberry Pi 5 · Ubuntu 24.04 · ROS 2 Jazzy"]
        Teleop["/cmd_vel"] --> Base["Base node<br/>diff-drive kinematics"]
        Base --> Odom["/odom"]
        Cam["Camera node"] --> Img["/image"]
    end
    Base -- "UART over USB<br/>V,left,right" --> ESP
    subgraph ESP["ESP32 · C++ firmware"]
        Ramp["Setpoint ramp"] --> PID["PI speed control<br/>(2 loops, 100 Hz)"] --> PWM["PWM 20 kHz"]
        Enc["Quadrature decoding<br/>(PCNT)"] --> PID
    end
    PWM --> Driver["Cytron MDD3A<br/>H-bridge"] --> Motors["2 × DC gear motor<br/>with Hall encoder"]
    Motors -- "encoder A/B" --> Enc
```

**Design principle:** hard real-time control runs on the microcontroller, everything else runs on Linux.

| Layer | Hardware | Responsibility |
|---|---|---|
| High level | Raspberry Pi 5 (4 GB) | ROS 2 nodes, camera, phone interface, odometry, later detection and navigation |
| Low level | ESP32 | Wheel speed control (PI), encoder reading, PWM, watchdog / fail-safe stop |
| Power stage | Cytron MDD3A | H-bridge for two brushed DC motors |
| Actuators | JGB37-520 12 V, 178 rpm, 11 PPR Hall encoder | Drive wheels (65 mm) |
| Power | 3S Li-ion pack (10.8 V, 5.1 Ah, with protection board) | Motors directly; Raspberry Pi via 12 V → 5 V buck converter |

## Serial protocol (ESP32 ↔ Raspberry Pi)

Plain-text, one message per line (`\n`-terminated), comma-separated fields, 115200 baud. Human-readable on purpose, so every layer can be tested with a serial monitor.

| Direction | Message | Example | Meaning |
|---|---|---|---|
| Pi → ESP32 | `V,left,right` | `V,0.3,-0.3` | Wheel command in [-1, 1]: PWM duty in open-loop mode, fraction of max wheel speed in PID mode. Must be repeated (≈20 Hz); after 500 ms without a valid command the robot ramps to a stop. |
| Pi → ESP32 | `M,mode` | `M,1` | 0 = open loop, 1 = PID speed control |
| Pi → ESP32 | `K,kp,ki,kd` | `K,0.4,2.0,0` | Set PID gains for both wheels (tuning without reflashing) |
| ESP32 → Pi | `E,vl,vr,cl,cr` | `E,1.024,0.998,2510,2470` | Wheel speeds [rev/s] and accumulated encoder counts, 10 Hz |

## Repository structure

```
catbot/
├── firmware/   ESP32 firmware (PlatformIO, Arduino framework, C++)
│   └── lib/    Reusable modules: Motor, Encoder, PID
├── pc_sim/     Desktop simulation of the speed controller (C++)
└── ros2_ws/    ROS 2 workspace (planned)
```

## Roadmap

- [ ] **v1 – Remote control + camera**
  - [x] PI speed controller designed and validated in a desktop simulation (open vs. closed loop under parameter variation)
  - [x] ESP32 `Motor` class: 20 kHz PWM, direction control, input saturation, fail-safe stop
  - [x] Raspberry Pi 5 set up headless with Ubuntu Server 24.04 and ROS 2 Jazzy
  - [x] Serial protocol ESP32 ↔ Raspberry Pi: non-blocking line parser, command watchdog (500 ms)
  - [x] Encoder reading (PCNT, 4× quadrature) and wheel speed telemetry at 10 Hz
  - [x] 100 Hz control loop with setpoint ramp; switchable open-loop / PID mode and PID gains at runtime over serial
  - [x] PID with anti-windup (conditional integration)
  - [ ] Hardware bring-up: motor/encoder direction check, gear ratio verification, PID tuning on the real motors
  - [ ] ROS 2 base node: `/cmd_vel` → wheel speeds, encoder ticks → `/odom`
  - [ ] Phone web interface (joystick + live video)
  - [ ] 3D-printed chassis (FreeCAD, PETG) — two-deck grid-plate design, component mounts in progress
- [ ] **v2 – Cat and person detection** (PyTorch, trained on a desktop GPU, inference on the robot)
- [ ] **v3 – Find and approach a cat** autonomously
- [ ] **v4 – Identify individual cats**
- [ ] **v5 – LiDAR SLAM and patrol** (SLAM Toolbox, Nav2)
- [ ] **v6 – Autonomous docking** to a contact-charging station

## Testing approach

Coming from automotive HIL testing, the plan is to validate each layer before integrating the next:

1. Controller logic in a desktop simulation (`pc_sim/`)
2. Firmware modules on the ESP32 in isolation (wheels lifted off the ground)
3. System identification of the real motors (step response → gain and time constant)
4. Odometry calibration (straight-line and rotation tests, UMBmark)
5. Integration with ROS 2, recorded with rosbag for repeatable analysis

## Author

Rui Lu — Software Engineer, automation & system validation
