# Arduino Obstacle Avoiding Robot

An autonomous obstacle-avoiding robot firmware developed for Arduino using an HC-SR04 ultrasonic distance sensor and a dual H-bridge motor driver (e.g., L298N) with PWM speed control.

## Features
- **Ultrasonic Distance Measurement:** Real-time obstacle detection using HC-SR04 with serial monitor telemetry (`9600 baud`).
- **PWM Speed Control:** Independent duty-cycle control for left and right DC motors (`0–255`).
- **Autonomous Avoidance Routine:** Automatically reverses (`400 ms`) and pivots right (`100 ms`) when an obstacle is detected within the configured threshold (`5 cm`).

## Hardware Requirements
- Arduino Uno / Nano
- HC-SR04 Ultrasonic Sensor
- Dual H-Bridge Motor Driver (L298N / L293D)
- 2x DC Gear Motors & Robot Chassis
- External Battery Pack

## Pin Configuration

| Component / Signal | Arduino Pin | Function |
| :--- | :---: | :--- |
| HC-SR04 `TRIG` | `D7` | Trigger Output |
| HC-SR04 `ECHO` | `D8` | Echo Input |
| Motor 1 `ENA` | `D6` (PWM) | Motor 1 Speed Control |
| Motor 2 `ENB` | `D5` (PWM) | Motor 2 Speed Control |
| Motor 1 `IN1 / IN2` | `A1 / A3` | Motor 1 Direction |
| Motor 2 `IN3 / IN4` | `A2 / A0` | Motor 2 Direction |

## Configuration Parameters
Key behavior values can be tuned directly at the top of `src/obstacle_avoiding_robot.ino`:
- `threshold`: Minimum obstacle distance in centimeters (default: `5` cm)
- `motorSpeed` / `motorSpeed2`: PWM duty cycle between `0` and `255` (default: `200`)

## Usage
1. Wire the ultrasonic sensor and motor driver according to the pin table above.
2. Open `src/obstacle_avoiding_robot.ino` in **Arduino IDE**.
3. Select your board and COM port, then upload the sketch.
4. Open the Serial Monitor at `9600` baud to view live distance measurements.