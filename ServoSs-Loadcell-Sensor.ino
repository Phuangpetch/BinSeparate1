#include <Servo.h>
#include <Arduino.h>
#include "HX711.h"
#include <math.h>

#define calibration_factor -380000
#define DOUT  D1
#define CLK   D2
#define Photoelectric D7
#define Proximity D4

int ProximityValue;
int PhotoelectricValue;
float w;
HX711 scale(DOUT, CLK);

Servo myservo;
Servo myservo2;

bool check = false;
void setup() {
  Serial.begin(9600);
  pinMode(Photoelectric, INPUT);
  pinMode(Proximity, INPUT);
  Serial.println("ArduinoAll Calibrating...");
  scale.set_scale(calibration_factor);
  scale.tare();
  Serial.println("OK Start :");
  myservo.attach(D5);
  myservo.write(85);
  myservo2.attach(D6);
  myservo2.write(60);
  Serial.println("ArduinoAll Calibrating...");
  scale.set_scale(calibration_factor);
  scale.tare();
}

void loop() {
  delay(500);
  ProximityValue = digitalRead(Proximity);
  PhotoelectricValue = digitalRead(Photoelectric);

  Serial.println("ProximityValue : " + String(ProximityValue));
  Serial.println("PhotoelectricValue : " + String(PhotoelectricValue));

  w = scale.get_units(2);   // read with 2 decimals
  w = fabs(w);                   // absolute value only

  Serial.print("Reading: ");
  Serial.print(w, 2);
  Serial.println(" kg");

  if (PhotoelectricValue == 0 ) {
    check = true;
    delay(2000);
  }
  if (check == true) {
    ProximityValue = digitalRead(Proximity);
    PhotoelectricValue = digitalRead(Photoelectric);

    Serial.println("ProximityValue : " + String(ProximityValue));
    Serial.println("PhotoelectricValue : " + String(PhotoelectricValue));
    w = scale.get_units(2);   // read with 2 decimals
    w = fabs(w);                   // absolute value only

    Serial.print("Reading: ");
    Serial.print(w, 2);
    Serial.println(" kg");
    delay(500);
    if (PhotoelectricValue == 0 && ProximityValue == 1 && w >= 0.08) {
      Serial.println("Active glass");
      delay(2000);
      for (int Pour = 60; Pour <= 85; Pour++) {
        myservo2.write(Pour);
        delay(50);
      }
      delay(1000);
      for (int Pour = 85; Pour >= 60; Pour--) {
        myservo2.write(Pour);
        delay(50);
      }
    }
    if (PhotoelectricValue == 0 && ProximityValue == 0 && w <= 0.08) {
      Serial.println("Active Proximity");
      for (int Move = 85; Move >= 0; Move--) {
        myservo.write(Move);
        delay(50);
      }
      delay(1000);
      for (int Pour = 60; Pour <= 85; Pour++) {
        myservo2.write(Pour);
        delay(50);
      }
      delay(1000);
      for (int Pour = 85; Pour >= 60; Pour--) {
        myservo2.write(Pour);
        delay(50);
      }
      delay(1000);
      for (int Move = 0; Move <= 85; Move++) {
        myservo.write(Move);
        delay(50);
      }
    }
    if (PhotoelectricValue == 0 && ProximityValue == 1 && w <= 0.08) {
      Serial.println("Active Photoelectric");
      for (int Move = 85; Move <= 180; Move++) {
        myservo.write(Move);
        delay(50);
      }
      delay(1000);
      for (int Pour = 60; Pour <= 85; Pour++) {
        myservo2.write(Pour);
        delay(50);
      }
      delay(1000);
      for (int Pour = 85; Pour >= 60; Pour--) {
        myservo2.write(Pour);
        delay(50);
      }
      delay(1000);
      for (int Move = 180; Move >= 85; Move--) {
        myservo.write(Move);
        delay(50);
      }
    }
    if (PhotoelectricValue == 1 && ProximityValue == 0 && w <= 0.08) {
      Serial.println("Active Proximity");
      for (int Move = 85; Move >= 0; Move--) {
        myservo.write(Move);
        delay(50);
      }
      delay(1000);
      for (int Pour = 60; Pour <= 85; Pour++) {
        myservo2.write(Pour);
        delay(50);
      }
      delay(1000);
      for (int Pour = 85; Pour >= 60; Pour--) {
        myservo2.write(Pour);
        delay(50);
      }
      delay(1000);
      for (int Move = 0; Move <= 85; Move++) {
        myservo.write(Move);
        delay(50);
      }
    }
    check = false;
  }
}
