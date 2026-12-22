# Smart Waste Segregator ♻️

An automated IoT-based waste segregation system built with Arduino that identifies and sorts waste into **Wet**, **Dry**, and **Metal** compartments using sensors and servo motors.

## Features
- **Automatic Waste Detection:** Uses an IR sensor to trigger the sorting mechanism when waste is placed on the tray.
- **Metal Detection:** Uses an inductive proximity sensor to separate metallic items.
- **Moisture Detection:** Uses a raindrop/soil moisture sensor to distinguish wet/organic waste from dry waste.
- **Bin Level Monitoring:** Includes an HC-SR04 ultrasonic sensor to check if the bin is full via Serial output.

## Hardware Required
- Arduino Uno (or Nano)
- Inductive Proximity Sensor (LJ12A3-4-Z/BX or similar)
- Soil Moisture Sensor / Raindrop Sensor Module
- IR Obstacle Avoidance Sensor
- Ultrasonic Sensor (HC-SR04)
- 2x Servo Motors (SG90 or MG995)
- Jumper Wires & 5V External Power Supply (recommended for servos)

## Pinout / Wiring
| Component | Arduino Pin |
| :--- | :--- |
| IR Sensor | `D2` |
| Inductive Proximity Sensor | `D3` |
| Servo (Lid/Tray) | `D5` |
| Servo (Base/Chute) | `D6` |
| Ultrasonic Trig | `D9` |
| Ultrasonic Echo | `D10` |
| Moisture Sensor | `A0` |

## Setup & Calibration
1. Open `src/smart_waste_segregator.ino` in the **Arduino IDE**.
2. Connect your Arduino board and select the correct COM port.
3. Upload the code and open the **Serial Monitor** at `9600` baud.
4. Place a damp object on the moisture sensor and adjust `MOISTURE_THRESHOLD` (default `600`) in the code if needed.
5. Check whether your inductive proximity sensor outputs `LOW` or `HIGH` when metal is near, and update `metalState == LOW` accordingly.

## License
This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.
