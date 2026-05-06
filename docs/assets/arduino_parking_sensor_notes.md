# Arduino Parking Sensor Project Notes

## Project Goal

Build an ultrasonic parking sensor using the Elegoo Uno R3 Super Starter Kit.

The finished project will use:

- HC-SR04 ultrasonic distance sensor
- Green LED
- Yellow LED
- Red LED
- Buzzer
- Arduino Uno R3
- Breadboard
- Jumper wires
- Resistors

The behavior will eventually be:

| Distance | Output |
|---|---|
| Far away | Green LED on |
| Getting close | Yellow LED on |
| Too close | Red LED on + buzzer |

---

## Current Progress

Current checkpoint:

- Ultrasonic sensor is working.
- Distance readings are showing correctly in Serial Monitor.
- Green, yellow, and red LEDs are working.
- The LEDs switch based on distance zones.
- Buzzer is working and provides audio feedback in danger zone.
- Code is refactored into clean zone functions.

Next step:

- Add filtering/smoothing for stable readings.
- Add mounting and enclosure notes.
- Add calibration/testing notes for real parking scenarios.

---

# Part 1: Testing the Ultrasonic Sensor

## Sensor Pins

The HC-SR04 ultrasonic sensor has 4 pins:

```text
VCC   TRIG   ECHO   GND
```

| Sensor Pin | Meaning |
|---|---|
| VCC | Power |
| TRIG | Trigger signal from Arduino |
| ECHO | Return signal back to Arduino |
| GND | Ground |

---

## Direct Wiring Without Breadboard

For the first sensor test, the sensor can be connected directly to the Arduino using female-to-male jumper wires.

| HC-SR04 Sensor | Arduino Uno |
|---|---|
| VCC | 5V |
| TRIG | Digital pin 9 |
| ECHO | Digital pin 10 |
| GND | GND |

Diagram:

```text
HC-SR04                     Arduino Uno
-------                     -----------
VCC   -------------------->  5V
TRIG  -------------------->  D9
ECHO  -------------------->  D10
GND   -------------------->  GND
```

---

## Breadboard Wiring Option

The sensor can also be placed into the breadboard.

Each sensor pin should go into its own breadboard row.

Example:

```text
Row 10: VCC  → Arduino 5V
Row 11: TRIG → Arduino pin 9
Row 12: ECHO → Arduino pin 10
Row 13: GND  → Arduino GND
```

The breadboard does not automatically connect the sensor to the Arduino. Each sensor pin row still needs a jumper wire going to the correct Arduino pin.

---

# Sensor Test Code

```cpp
const int trigPin = 9;
const int echoPin = 10;

long duration;
float distanceCm;

void setup() {
  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
}

void loop() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);

  distanceCm = duration * 0.0343 / 2;

  Serial.print("Distance: ");
  Serial.print(distanceCm);
  Serial.println(" cm");

  delay(500);
}
```

---

# Sensor Code Explanation

## Pin Constants

```cpp
const int trigPin = 9;
const int echoPin = 10;
```

These lines create names for the Arduino pins.

Instead of using pin numbers directly throughout the code, we use names like `trigPin` and `echoPin`.

`const` means the value should not change.

---

## Variables

```cpp
long duration;
float distanceCm;
```

`duration` stores the amount of time the echo signal stays HIGH.

`long` is used because the number can be larger than a normal `int`.

`distanceCm` stores the calculated distance in centimeters.

`float` is used because the distance can have decimals.

Example:

```text
24.56 cm
```

---

## setup()

```cpp
void setup() {
  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
}
```

`setup()` runs one time when the Arduino starts.

```cpp
Serial.begin(9600);
```

starts communication between the Arduino and the computer.

This allows distance readings to show in the Serial Monitor.

```cpp
pinMode(trigPin, OUTPUT);
```

sets the trigger pin as an output because Arduino sends a signal to the sensor.

```cpp
pinMode(echoPin, INPUT);
```

sets the echo pin as an input because Arduino listens for the signal coming back from the sensor.

---

## LOW and HIGH

When an Arduino output pin is LOW, it is outputting about 0 volts.

When an Arduino output pin is HIGH, it is outputting about 5 volts.

So:

```cpp
digitalWrite(trigPin, LOW);
```

means the trigger pin is at about 0V.

```cpp
digitalWrite(trigPin, HIGH);
```

means the trigger pin is at about 5V.

For the ultrasonic sensor, this sequence:

```cpp
digitalWrite(trigPin, LOW);
delayMicroseconds(2);

digitalWrite(trigPin, HIGH);
delayMicroseconds(10);
digitalWrite(trigPin, LOW);
```

means:

1. Make sure the trigger pin starts LOW.
2. Send a short HIGH pulse for 10 microseconds.
3. Return the trigger pin back to LOW.

That short HIGH pulse tells the ultrasonic sensor to take a measurement.

---

## Reading the Echo

```cpp
duration = pulseIn(echoPin, HIGH);
```

`pulseIn()` measures how long a pin stays HIGH.

In this project, it measures how long the ECHO pin stays HIGH after the sound wave bounces back.

That time is stored in the variable `duration`.

---

## Converting Time to Distance

```cpp
distanceCm = duration * 0.0343 / 2;
```

Sound travels about:

```text
0.0343 cm per microsecond
```

The sound travels from the sensor to the object, then back to the sensor.

Because it travels both directions, we divide by 2.

Formula:

```text
distance = duration × speed of sound / 2
```

---

# Part 2: Adding the Distance Zones

After confirming the ultrasonic sensor worked, the next step was adding LED feedback for three distance zones.

Behavior:

| Distance | Output |
|---|---|
| More than 30 cm | Green LED on |
| More than 15 cm and up to 30 cm | Yellow LED on |
| 15 cm or less | Red LED on |

---

## LED Basics

An LED has two legs:

```text
Long leg  = positive side
Short leg = negative side
```

The positive side connects toward the Arduino output pin.

The negative side connects toward GND.

A resistor is needed to protect the LED from too much current.

---

## LED Wiring

Use one Arduino pin for each LED:

- Green LED → pin 2
- Yellow LED → pin 3
- Red LED → pin 4

Each LED should be wired through a resistor in series:

```text
Arduino pin 2 → resistor → green LED long leg
Arduino pin 3 → resistor → yellow LED long leg
Arduino pin 4 → resistor → red LED long leg
LED short leg → Arduino GND
```

The resistor can go before or after the LED as long as it is in series.

---

# Sensor + Three-LED Code

```cpp
#include <Arduino.h>

const int trigPin = 9;
const int echoPin = 10;

const int greenLED = 2;
const int yellowLED = 3;
const int redLED = 4;

long duration;
float distanceCm;

float getDistance();

void setup() {
  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(greenLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(redLED, OUTPUT);
}

void loop() {
  distanceCm = getDistance();

  Serial.print("Distance: ");
  Serial.print(distanceCm);
  Serial.println(" cm");

  if (distanceCm > 30) {
    digitalWrite(greenLED, HIGH);
    digitalWrite(yellowLED, LOW);
    digitalWrite(redLED, LOW);
  } else if (distanceCm > 15 && distanceCm <= 30) {
    digitalWrite(greenLED, LOW);
    digitalWrite(yellowLED, HIGH);
    digitalWrite(redLED, LOW);
  } else {
    digitalWrite(greenLED, LOW);
    digitalWrite(yellowLED, LOW);
    digitalWrite(redLED, HIGH);
  }

  delay(200);
}

float getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);

  float distance = duration * 0.0343 / 2;

  return distance;
}
```

---

# Distance Zone Code Explanation

## LED Pin Constants

```cpp
const int greenLED = 2;
const int yellowLED = 3;
const int redLED = 4;
```

These create names for the three LED pins.

Now the code can use meaningful names instead of raw pin numbers.

This makes the code easier to read.

---

## Setting the LEDs as Outputs

```cpp
pinMode(greenLED, OUTPUT);
pinMode(yellowLED, OUTPUT);
pinMode(redLED, OUTPUT);
```

This tells the Arduino that the LED pins will send voltage out.

Since the Arduino controls the LEDs, the LED pins must be outputs.

---

## Calling getDistance()

```cpp
distanceCm = getDistance();
```

This runs the custom function named `getDistance()`.

The function measures the distance and returns the answer.

The returned value gets stored in the variable `distanceCm`.

---

## If/Else Logic

```cpp
if (distanceCm > 30) {
  digitalWrite(greenLED, HIGH);
  digitalWrite(yellowLED, LOW);
  digitalWrite(redLED, LOW);
} else if (distanceCm > 15 && distanceCm <= 30) {
  digitalWrite(greenLED, LOW);
  digitalWrite(yellowLED, HIGH);
  digitalWrite(redLED, LOW);
} else {
  digitalWrite(greenLED, LOW);
  digitalWrite(yellowLED, LOW);
  digitalWrite(redLED, HIGH);
}
```

Plain English:

```text
If the distance is greater than 30 cm, turn the green LED on.
If the distance is between 15 cm and 30 cm, turn the yellow LED on.
If the distance is 15 cm or less, turn the red LED on.
```

`HIGH` sends about 5V to the LED pin.

`LOW` sends about 0V to the LED pin.

---

## Custom Function: getDistance()

```cpp
float getDistance() {
```

This creates a custom function.

The word `float` means the function returns a decimal number.

Inside the function, the Arduino triggers the ultrasonic sensor, reads the echo pulse, converts the time into centimeters, then returns the distance.

```cpp
return distance;
```

This sends the calculated distance back to the part of the code that called the function.

---

# C/C++ Concepts Practiced So Far

## Constants

```cpp
const int trigPin = 9;
```

A constant stores a value that should not change.

---

## Variables

```cpp
float distanceCm;
```

A variable stores data that can change while the program runs.

---

## Functions

```cpp
float getDistance()
```

A function is a reusable block of code.

Functions help keep programs organized.

---

## Conditional Statements

```cpp
if
else
```

Conditional statements let the program make decisions.

---

## Comparison Operators

```cpp
>
<=
==
```

Example:

```cpp
distanceCm > 30
```

This checks if the distance is greater than 30.

---

## Arduino Output

```cpp
digitalWrite(greenLED, HIGH);
```

This sends voltage from an Arduino output pin.

---

# Troubleshooting Notes

## If the sensor does not work

Check:

- VCC goes to 5V
- GND goes to GND
- TRIG goes to pin 9
- ECHO goes to pin 10
- Serial Monitor is set to 9600 baud

---

## If the LED does not work

Check:

- Long LED leg faces the Arduino pin side
- Short LED leg goes toward GND
- Resistor is in series with the LED
- Wire is connected to the correct Arduino pin:
  - green LED on pin 2
  - yellow LED on pin 3
  - red LED on pin 4
- Arduino GND is connected to the breadboard GND rail if using the breadboard

---

# Part 3: Adding the Buzzer and Refactoring

The buzzer provides audio feedback when the sensor detects an object in the danger zone (≤15 cm).

## Buzzer Basics

A piezo buzzer has two leads:
- Positive (+) side connects toward the Arduino output pin
- Negative (-) side connects to GND

## Buzzer Wiring

Use Arduino digital pin 5 for the buzzer.

Wire it like this:

```text
Arduino pin 5 → Buzzer positive (+)
Buzzer negative (-) → GND
```

## Zone Functions

The code is now organized into three zone functions for cleaner logic:

### safeZone()
- Green LED ON
- Yellow and red LEDs OFF
- Buzzer OFF
- Distance: > 30 cm

### warningZone()
- Yellow LED ON
- Green and red LEDs OFF
- Buzzer OFF
- Distance: > 15 cm and ≤ 30 cm

### dangerZone()
- Red LED ON
- Green and yellow LEDs OFF
- Buzzer ON with 100ms on/off beep pattern
- Distance: ≤ 15 cm

## Zone Function Example Code

```cpp
void safeZone() {
  digitalWrite(greenLED, HIGH);
  digitalWrite(yellowLED, LOW);
  digitalWrite(redLED, LOW);
  digitalWrite(buzzerPin, LOW);
}

void warningZone() {
  digitalWrite(greenLED, LOW);
  digitalWrite(yellowLED, HIGH);
  digitalWrite(redLED, LOW);
  digitalWrite(buzzerPin, LOW);
}

void dangerZone() {
  digitalWrite(greenLED, LOW);
  digitalWrite(yellowLED, LOW);
  digitalWrite(redLED, HIGH);

  digitalWrite(buzzerPin, HIGH);
  delay(100);
  digitalWrite(buzzerPin, LOW);
  delay(100);
}
```

The main `loop()` now simply checks the distance and calls the appropriate zone function:

```cpp
if (distanceCm > 30) {
  safeZone();
} else if (distanceCm > 15 && distanceCm <= 30) {
  warningZone();
} else {
  dangerZone();
}
```

---

# Next Steps

Continue from this point:

1. Keep the ultrasonic sensor, LEDs, and buzzer wired.
2. Add filtering/smoothing for stable readings.
3. Add mounting and enclosure notes.
4. Add calibration/testing notes for real parking scenarios.
5. Consider adjusting distance thresholds based on real-world testing.
