# Ultrasonic Distance Parking Sensor (Arduino)

A simple Arduino-based ultrasonic parking sensor project using an **HC-SR04** sensor.

Right now, this repository contains the initial sensor test firmware that reads distance and prints values to Serial Monitor. The full parking sensor production features will be added next.

## Current Status

- ✅ Sensor test code is working
- ✅ Distance is measured in centimeters
- ✅ Output is printed to Serial Monitor every 500ms
- ⏳ Production features (alerts, enclosure, tuning, etc.) are planned next

## Hardware Used

- Arduino Uno
- HC-SR04 Ultrasonic Sensor
- Jumper wires
- USB cable

## Wiring

Current pin mapping in code:

- `trigPin` → Arduino digital pin `9`
- `echoPin` → Arduino digital pin `10`

Typical HC-SR04 wiring:

- VCC → 5V
- GND → GND
- TRIG → D9
- ECHO → D10

### Wiring Diagram (Placeholder)

```text
HC-SR04              Arduino Uno
--------             -----------
VCC      ----------> 5V
GND      ----------> GND
TRIG     ----------> D9
ECHO     ----------> D10
```

Add a real diagram image later at `docs/assets/wiring-diagram.png` and link it here:

![Wiring Diagram](docs/assets/wiring-diagram.png)

## Software Setup

This project uses **PlatformIO** with the `uno` environment.

From `platformio.ini`:

- Platform: `atmelavr`
- Board: `uno`
- Framework: `arduino`

## Run the Sensor Test

1. Connect the Arduino Uno and sensor with the wiring above.
2. Open this folder in VS Code with PlatformIO installed.
3. Build and upload the project.
4. Open Serial Monitor at **9600 baud**.
5. Move an object in front of the sensor and observe distance output like:
   - `Distance: 24.57 cm`

## Demo Output (Placeholder)

Add a Serial Monitor screenshot later at `docs/assets/demo-serial-output.png`:

![Serial Monitor Demo Output](docs/assets/demo-serial-output.png)

## How It Works (Current Firmware)

The firmware in `src/main.cpp`:

- Sends a 10µs trigger pulse on pin 9
- Measures echo pulse duration on pin 10 using `pulseIn()`
- Converts duration to centimeters using:
  - `distanceCm = duration * 0.0343 / 2`
- Prints the distance to Serial Monitor

## Roadmap / Next Steps

Planned improvements after repo setup:

- Add threshold-based proximity levels (safe / warning / stop)
- Add buzzer and/or LED feedback
- Add basic filtering/smoothing for stable readings
- Add mounting and enclosure notes
- Add calibration/testing notes for real parking scenarios

## Repository Notes

This is the initial milestone commit for validating ultrasonic sensor functionality before adding full parking-assist features.
