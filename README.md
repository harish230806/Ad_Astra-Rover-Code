# 🚀 AD ASTRA ROVER

### Advanced Robotics | Embedded Systems | Motor Control

## Project Overview

Ad Astra Rover is an embedded robotics development project designed to integrate a multi-motor drivetrain and robotic arm control system. The platform combines embedded hardware, motor control electronics, and Arduino-based firmware to achieve coordinated rover movement and robotic manipulation.

## System Architecture

The rover is divided into two primary control subsystems.

### 1. Robotic Arm Control System
- Dual actuator motor control
- Robotic arm base rotation
- Dual BLDC wrist motor control
- Dual-servo end-effector mechanism
- Joystick-based operation

### 2. Drivetrain Control System
- Six-motor drive configuration
- Independent left and right motor control
- PWM-based speed regulation
- Forward and reverse direction control
- Serial command-based operation

## Technologies & Tools

- Arduino C++
- Embedded Systems
- PWM Motor Control
- BLDC Motor Control
- Servo Motor Control
- Serial Communication
- Robotics and Mechatronics

## Repository Structure

```text
Ad_Astra-Rover-Code/
│
├── firmware/
│   ├── arm_controller/
│   │   └── arm_controller.ino
│   │
│   └── drivetrain_controller/
│       └── drivetrain_controller.ino
│
├── docs/
│   ├── hardware.md
│   ├── pinout.md
│   └── serial-protocol.md
│
├── media/
│
├── .gitignore
└── README.md
```

## Communication Configuration

| Controller | Baud Rate |
|---|---:|
| Arm Controller | 9600 |
| Drivetrain Controller | 115200 |

## Project Goals

- Develop an integrated rover control platform.
- Implement coordinated multi-motor operation.
- Integrate robotic arm manipulation.
- Develop modular and reusable embedded firmware.
- Build a reliable robotics hardware and software architecture.

## Project Information

**Project:** Ad Astra Rover

**Domain:** Robotics & Embedded Systems

**Programming Language:** Arduino C++

**Development Platform:** Arduino

---

*Engineering beyond boundaries. Exploring beyond limits.* 🚀
