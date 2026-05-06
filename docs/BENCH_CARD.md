# Parking Sensor Bench Card (Printable)

Use this quick card while reassembling the circuit.

## 1) Wiring Map

### HC-SR04 → Arduino Uno

- VCC → 5V
- GND → GND
- TRIG → D9
- ECHO → D10

### Green LED → Arduino Uno

- D2 → 220Ω resistor → LED anode (+)
- LED cathode (-) → GND

### Yellow LED → Arduino Uno

- D3 → 220Ω resistor → LED anode (+)
- LED cathode (-) → GND

### Red LED → Arduino Uno

- D4 → 220Ω resistor → LED anode (+)
- LED cathode (-) → GND

### Buzzer → Arduino Uno

- D5 → Buzzer positive (+)
- Buzzer negative (-) → GND

## 2) Pre-Power Safety Check

- USB unplugged before touching wires
- No direct 5V ↔ GND short on rails
- LED polarity correct (+ to resistor/D2, - to GND)
- 220Ω resistor in series with LED
- HC-SR04 labels matched exactly (VCC/GND/TRIG/ECHO)
- All grounds common

## 3) First Power-Up Test (10 seconds)

1. Keep hand near USB to unplug quickly.
2. Plug in USB and check for heat in first 2–3 seconds.
3. Open Serial Monitor at 9600 baud and confirm distance updates.
4. Move hand in front of sensor:
   - distance > 30 cm → green LED ON (safe zone)
   - distance > 15 cm and <= 30 cm → yellow LED ON (warning zone)
   - distance <= 15 cm → red LED ON + buzzer beeping (danger zone)
5. If readings are stuck at 0 or noisy spikes, power off and re-check TRIG/ECHO.

## 4) Pin Summary from Code

- `trigPin = 9`
- `echoPin = 10`
- `greenLED = 2`
- `yellowLED = 3`
- `redLED = 4`
- `buzzerPin = 5`
- LED/Buzzer thresholds:
  - green: > 30 cm (safe zone)
  - yellow: > 15 cm and <= 30 cm (warning zone)
  - red + buzzer: <= 15 cm (danger zone)
