#include <SoftwareSerial.h>

const int trigPin = 6;
const int echoPin = 7;
const int greenLed = 5;
const int redLed = 4;

SoftwareSerial linkSerial(9, 8);

int spotStatus = 0;

// Hysteresis thresholds
const float OCCUPIED_IN = 28.0;
const float EMPTY_IN    = 34.0;

// 🔥 DIFFERENT TIMINGS (KEY CHANGE)
const unsigned long OCCUPIED_TIME = 200; // faster response
const unsigned long EMPTY_TIME    = 500; // slightly slower release

unsigned long changeStartTime = 0;
int pendingStatus = 0;

unsigned long lastSendTime = 0;
const int SEND_INTERVAL = 200;

float readDistanceCM() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(3);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);
  if (duration == 0) return -1;

  return duration * 0.0343 / 2.0;
}

void updateStatus() {
  float inches = readDistanceCM() / 2.54;
  if (inches <= 0) return;

  int newStatus = spotStatus;

  if (inches < OCCUPIED_IN) {
    newStatus = 1;
  }
  else if (inches > EMPTY_IN) {
    newStatus = 0;
  }

  if (newStatus != spotStatus) {

    if (newStatus != pendingStatus) {
      pendingStatus = newStatus;
      changeStartTime = millis();
    }

    // 🔥 SELECT TIME BASED ON DIRECTION
    unsigned long requiredTime =
      (pendingStatus == 1) ? OCCUPIED_TIME : EMPTY_TIME;

    if (millis() - changeStartTime >= requiredTime) {
      spotStatus = pendingStatus;
    }
  }
}

void updateLEDs() {
  digitalWrite(redLed, spotStatus);
  digitalWrite(greenLed, !spotStatus);
}

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(greenLed, OUTPUT);
  pinMode(redLed, OUTPUT);

  linkSerial.begin(9600);
}

void loop() {
  updateStatus();
  updateLEDs();

  if (millis() - lastSendTime >= SEND_INTERVAL) {
    lastSendTime = millis();
    linkSerial.println(spotStatus);
  }
}