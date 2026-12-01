# Head-Operated Wheelchair

![Arduino Uno](https://img.shields.io/badge/-Arduino%20Uno-2b2b2b?style=flat-square) ![C++](https://img.shields.io/badge/-C++-2b2b2b?style=flat-square) ![MPU6050](https://img.shields.io/badge/-MPU6050-2b2b2b?style=flat-square) ![Assistive tech](https://img.shields.io/badge/-Assistive%20tech-2b2b2b?style=flat-square)

Hands-free wheelchair control: tilt your head to drive. An MPU6050 tracks head angle and an Arduino drives high-current BTS7960 motor drivers.

<p align="center">
  <img src="https://raw.githubusercontent.com/mubinzz/Muhammod-Mubin/main/projects/wc.jpeg" width="32%" alt="photo">
  <img src="https://raw.githubusercontent.com/mubinzz/Muhammod-Mubin/main/projects/wc1.jpeg" width="32%" alt="photo">
  <img src="https://raw.githubusercontent.com/mubinzz/Muhammod-Mubin/main/projects/wc2.jpeg" width="32%" alt="photo">
</p>

## Features
- Gyro readings integrated into head tilt angles
- Tilt forward/back to drive, left/right to turn
- Configurable dead-zone (`threshold`, default 30°) to ignore small movements
- Adjustable motor speed (`motorSpeed`, PWM 0–255)

## Hardware
| Part | Details |
|---|---|
| Controller | Arduino Uno R3 |
| Sensor | MPU6050 (I²C) mounted on headgear |
| Motor drivers | 2× BTS7960 (Left: RPWM 3 / LPWM 9, Right: RPWM 5 / LPWM 6) |

## Repository layout
| File | Purpose |
|---|---|
| `Head_Operated_Wheel_Chair.ino` | Sensor fusion, tilt detection and motor control |

## Build & upload
1. Open the `.ino` file in the Arduino IDE (or PlatformIO).
2. Install the board package for your controller and these libraries: **TinyMPU6050**.
3. Check the pin definitions at the top of the sketch against your wiring.
4. Select the board and port, then upload.

> ⚠️ This is a prototype. A real wheelchair needs an emergency stop, speed limiting and fail-safe behaviour before anyone rides it.

---
Built by [Muhammod Mubin](https://github.com/mubinzz) · Mechatronics Engineering, KUET
