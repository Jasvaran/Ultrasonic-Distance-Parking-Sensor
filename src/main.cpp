#include <Arduino.h>
const int trigPin = 9;
const int echoPin = 10;

const int greenLED = 2;

long duration;
float distanceCm;

// forward declaration to ensure function is visible before use
float getDistance();

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(greenLED, OUTPUT);
  
}

void loop() {
  // put your main code here, to run repeatedly:

  distanceCm = getDistance();

  Serial.print("Distance: ");
  Serial.print(distanceCm);
  Serial.println(" cm");

  if (distanceCm > 30) {
    digitalWrite(greenLED, HIGH);
  } else {
    digitalWrite(greenLED, LOW);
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