#include <Servo.h>

Servo myServo;

const int trigPin = 7;
const int echoPin = 6;
const int servoPin = 5;

long duration;
int distance;

int currentAngle = 0;
bool gateOpen = false;

unsigned long noObjectStart = 0;
bool waitingToClose = false;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  myServo.attach(servoPin);
  myServo.write(currentAngle);

  Serial.begin(9600);
}

void loop() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0) {
    distance = 999;
  } else {
    distance = duration * 0.034 / 2;
  }

  Serial.println(distance);

  if (distance > 0 && distance <= 10) {
    waitingToClose = false;

    if (!gateOpen) {
      for (int angle = currentAngle; angle <= 90; angle++) {
        myServo.write(angle);
        delay(20);
      }

      currentAngle = 90;
      gateOpen = true;
    }
  } else if (gateOpen) {
    if (!waitingToClose) {
      noObjectStart = millis();
      waitingToClose = true;
    }

    if (millis() - noObjectStart >= 2000) {
      for (int angle = currentAngle; angle >= 0; angle--) {
        myServo.write(angle);
        delay(20);
      }

      currentAngle = 0;
      gateOpen = false;
      waitingToClose = false;
    }
  }

  delay(100);
}