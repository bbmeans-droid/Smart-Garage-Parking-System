// =====================
// UNO MAIN CONTROLLER
// =====================

#include <LiquidCrystal.h>
#include <SoftwareSerial.h>

// LCD
LiquidCrystal lcd(A0, A1, A2, A3, A4, A5);

// Node serials
SoftwareSerial node1(2, 10); // RX, TX (TX unused)
SoftwareSerial node2(3, 11);

// Ultrasonic (UNO)
int trigPin = 6;
int echoPin = 7;

// LEDs
int greenLed = 12;
int redLed = 13;

// States
int node1Status = 0;
int node2Status = 0;
int mainStatus = 0;

unsigned long lastRead = 0;

void setup() {

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(greenLed, OUTPUT);
  pinMode(redLed, OUTPUT);

  node1.begin(9600);
  node2.begin(9600);

  Serial.begin(9600);

  lcd.begin(16, 2);
  lcd.clear();
}

// --- Distance ---
float readDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);
  if (duration == 0) return 999;

  return duration * 0.034 / 2;
}

void loop() {

  // -------- READ NODES --------
  if (node1.available()) {
    char c = node1.read();
    if (c == '1') node1Status = 1;
    if (c == '0') node1Status = 0;
  }

  if (node2.available()) {
    char c = node2.read();
    if (c == '1') node2Status = 1;
    if (c == '0') node2Status = 0;
  }

  // -------- MAIN SENSOR --------
  if (millis() - lastRead > 150) {
    lastRead = millis();

    float d = readDistance();

    if (d < 70) mainStatus = 1;
    else if (d > 90) mainStatus = 0;
  }

  // -------- LED OUTPUT --------
  digitalWrite(greenLed, mainStatus == 0);
  digitalWrite(redLed, mainStatus == 1);

  // -------- LCD UPDATE (NO FLICKER) --------
  static unsigned long lastLCD = 0;

  if (millis() - lastLCD > 300) {
    lastLCD = millis();

    lcd.setCursor(0, 0);
    lcd.print("N1:");
    lcd.print(node1Status);
    lcd.print(" N2:");
    lcd.print(node2Status);

    lcd.setCursor(0, 1);
    lcd.print("Main:");
    lcd.print(mainStatus);
    lcd.print("     "); // clear tail
  }
}