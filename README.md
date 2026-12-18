# Intelligent Railway Track Obstacle Detection

An ultrasonic sensor scans the track ahead of a model train every 100 ms.
Signal LEDs and a buzzer warn the driver when an obstacle is detected.

## Hardware / Simulator
Arduino Uno (Wokwi), HC-SR04, buzzer, red + green LED, 2 x 220 Ω

## Wiring
![Wiring diagram](docs/wiring-diagram.png)
(include the pin table from Step 3)

## How it works
| Distance | State | Output |
|---|---|---|
| > 100 cm | Clear | Green LED |
| 40–100 cm | Caution | Green LED + slow beep |
| < 40 cm | Danger | Red LED + continuous buzzer |

## How to run
Open <Wokwi link>, press Play, move the sensor distance slider.

## Decisions
- 100 ms read interval: fast enough for a moving train, safe for the HC-SR04.
- millis() instead of delay(): the buzzer pattern never blocks sensor reads.
- No echo is treated as "clear" (999 cm).
- Thresholds are constants at the top, so they are easy to tune.

## Limitations / future work
- Ultrasonic range is short, so a real railway would need LiDAR/camera.
- Could add a servo-based brake or GSM alert.
