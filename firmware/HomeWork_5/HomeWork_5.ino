#include <Servo.h>

const int trigPin = 8;
const int echoPin = 9;
const int ldrPin = A0;
const int redLed = 2;
const int yellowLed = 3;
const int greenLed = 4;
const int servoPin = 5;

const int distanceThreshold = 20;
const int lightThreshold = 500;

Servo myServo;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  
  pinMode(redLed, OUTPUT);
  pinMode(yellowLed, OUTPUT);
  pinMode(greenLed, OUTPUT);
  
  myServo.attach(servoPin);
  
  Serial.begin(9600);
}

long readDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  long duration = pulseIn(echoPin, HIGH);
  long distance = duration * 0.034 / 2;
  return distance;
}

int readLight() {
  return analogRead(ldrPin);
}

void loop() {
  long distance = readDistance();
  int light = readLight();
  
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.print(" cm, Light: ");
  Serial.println(light);
  
  bool distanceCondition = distance < distanceThreshold;
  bool lightCondition = light > lightThreshold;
  
  if (distanceCondition && lightCondition) {
    digitalWrite(redLed, LOW);
    digitalWrite(yellowLed, LOW);
    digitalWrite(greenLed, HIGH);
    myServo.write(180);
  } else if (distanceCondition || lightCondition) {
    digitalWrite(redLed, LOW);
    digitalWrite(yellowLed, HIGH);
    digitalWrite(greenLed, LOW);
    myServo.write(90);
  } else {
    digitalWrite(redLed, HIGH);
    digitalWrite(yellowLed, LOW);
    digitalWrite(greenLed, LOW);
    myServo.write(0);
  }
  
  delay(500);
}