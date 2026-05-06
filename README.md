# Ultrasonic Distance Parking Sensor (Arduino)

A simple Arduino-based ultrasonic parking sensor project using an **HC-SR04** sensor.

Right now, this repository contains the ultrasonic distance test firmware plus three LED distance zones. The sensor reads distance, prints values to Serial Monitor, and drives green, yellow, and red LEDs based on range.

## Current Status

- ✅ Sensor test code is working
- ✅ Distance is measured in centimeters
- ✅ Output is printed to Serial Monitor every 200ms
- ✅ Green, yellow, and red LED distance zones are implemented
- ✅ Buzzer feedback in danger zone (≤15 cm)
- ✅ Code refactored into clean zone functions
- ⏳ Smoothing, enclosure, and calibration notes are planned next

## Hardware Used

- Arduino Uno
- HC-SR04 Ultrasonic Sensor
- 1x Green LED
- 1x Yellow LED
- 1x Red LED
- 1x Buzzer (piezo)
- 4x 220Ω resistors (for LEDs)
- Jumper wires
- USB cable

## Wiring

Current pin mapping in code:

- `trigPin` → Arduino digital pin `9`
- `echoPin` → Arduino digital pin `10`
- `greenLED` → Arduino digital pin `2`
- `yellowLED` → Arduino digital pin `3`
- `redLED` → Arduino digital pin `4`
- `buzzerPin` → Arduino digital pin `5`

HC-SR04 wiring:

- VCC → 5V
- GND → GND
- TRIG → D9
- ECHO → D10

Green LED wiring (distance indicator):

- D2 → 220Ω resistor → LED anode (+)
- LED cathode (-) → GND

Yellow LED wiring (warning zone):

- D3 → 220Ω resistor → LED anode (+)
- LED cathode (-) → GND

Red LED wiring (stop zone):

- D4 → 220Ω resistor → LED anode (+)
- LED cathode (-) → GND

Buzzer wiring (danger zone alert):

- D5 → Buzzer positive (+)
- Buzzer negative (-) → GND

Behavior in current code:

- Green LED turns **ON** when distance is greater than `30 cm` (safe zone)
- Yellow LED turns **ON** when distance is greater than `15 cm` and less than or equal to `30 cm` (warning zone)
- Red LED turns **ON** when distance is `15 cm` or less (danger zone)
- Buzzer beeps (100ms on/off pattern) when in danger zone

### Wiring Diagram (Placeholder)

```text
HC-SR04                      Arduino Uno
--------                     -----------
VCC                 -------> 5V
GND                 -------> GND
TRIG                -------> D9
ECHO                -------> D10

Green LED circuit             Arduino Uno
-----------------            -----------
D2 -> 220Ω resistor -> LED +
LED -                -------> GND

Yellow LED circuit            Arduino Uno
------------------           -----------
D3 -> 220Ω resistor -> LED +
LED -                -------> GND

Red LED circuit               Arduino Uno
----------------             -----------
D4 -> 220Ω resistor -> LED +
LED -                -------> GND
```

### Quick Reassembly Checklist

- Arduino `5V` connected to HC-SR04 `VCC`
- Arduino `GND` connected to HC-SR04 `GND`
- Arduino `D9` connected to HC-SR04 `TRIG`
- Arduino `D10` connected to HC-SR04 `ECHO`
- Arduino `D2` connected to LED anode (+) through `220Ω` resistor
- Arduino `D3` connected to LED anode (+) through `220Ω` resistor
- Arduino `D4` connected to LED anode (+) through `220Ω` resistor
- LED cathode (-) connected to Arduino `GND`

### Pre-Power Safety Check (to avoid frying components)

- Unplug USB power before changing any wires
- Confirm there is no direct `5V` to `GND` short on the breadboard rails
- Verify LED polarity: anode (+) to resistor/D2, cathode (-) to GND
- Verify resistor is in series with the LED (not bypassed)
- Verify HC-SR04 pin labels match exactly: `VCC`, `GND`, `TRIG`, `ECHO`
- Re-check all `GND` connections are common before powering on
- Power on, then watch first Serial readings to confirm normal behavior

### First Power-Up Test Sequence (10 seconds)

1. Keep one hand near the USB cable so you can unplug quickly if needed.
2. Plug in USB power and check that no component gets hot in the first 2–3 seconds.
3. Open Serial Monitor at `9600` baud and confirm distance values are updating.
4. Move your hand in front of the sensor:
  - `> 30 cm` → green LED should turn ON
  - `> 15 cm` and `<= 30 cm` → yellow LED should turn ON
  - `<= 15 cm` → red LED should turn ON
5. If readings are stuck at `0` or random spikes, power off and re-check `TRIG`/`ECHO` wiring.

Add a real diagram image later at `docs/assets/wiring-diagram.png` and link it here:

![Wiring Diagram](docs/assets/wiring-diagram.png)

### Printable Quick Card

Use this one-page checklist during teardown/rebuild:

- [Parking Sensor Bench Card](docs/BENCH_CARD.md)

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
- Uses three range checks to control the green, yellow, and red LEDs

Range logic:

- `> 30 cm` → green LED on, yellow/red off
- `> 15 cm` and `<= 30 cm` → yellow LED on, green/red off
- `<= 15 cm` → red LED on, green/yellow off

## Roadmap / Next Steps

Planned improvements after repo setup:

- Add buzzer and/or LED feedback
- Add basic filtering/smoothing for stable readings
- Add mounting and enclosure notes
- Add calibration/testing notes for real parking scenarios

## Repository Notes

This is the initial milestone commit for validating ultrasonic sensor functionality before adding full parking-assist features.
