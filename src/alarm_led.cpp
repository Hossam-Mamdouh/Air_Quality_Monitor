#include "alarm_led.h"
#include "config.h"
#include <Arduino.h>

void alarmLed_init() {
  pinMode(PIN_ALARM_LED, OUTPUT);
  digitalWrite(PIN_ALARM_LED, LOW);
}

void alarmLed_setAlert(bool active) {
  digitalWrite(PIN_ALARM_LED, active ? HIGH : LOW);
}
