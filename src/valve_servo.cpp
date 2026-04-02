#include "valve_servo.h"
#include "config.h"
#include <Arduino.h>
#include <Servo.h>

static Servo _servo;
static int _position = SERVO_CLOSED_ANGLE;
static bool _isOpen = false;

void valveServo_init() {
  _servo.attach(PIN_VALVE_SERVO);
  _servo.write(SERVO_CLOSED_ANGLE);
  _position = SERVO_CLOSED_ANGLE;
  _isOpen = false;
  delay(SERVO_STEP_DELAY_MS);
}

void valveServo_open() {
  if (_isOpen) {
    return;
  }

  Serial.println("\nOpening the O2 Valve...");
  for (_position = SERVO_CLOSED_ANGLE; _position <= SERVO_OPEN_ANGLE;
       _position++) {
    _servo.write(_position);
    delay(SERVO_STEP_DELAY_MS);
  }
  _isOpen = true;
  Serial.println("\nO2 Valve. is Open!");
}

void valveServo_close() {
  if (!_isOpen) {
    return;
  }

  Serial.println("\nClosing the O2 Valve...");
  for (_position = SERVO_OPEN_ANGLE; _position >= SERVO_CLOSED_ANGLE;
       _position--) {
    _servo.write(_position);
    delay(SERVO_STEP_DELAY_MS);
  }
  _isOpen = false;
  Serial.println("\nO2 Valve. is Closed!");
}

bool valveServo_isOpen() { return _isOpen; }
