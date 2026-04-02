#include "air_quality_controller.h"
#include "alarm_led.h"
#include "config.h"
#include "gas_sensor.h"
#include "lcd_display.h"
#include "valve_servo.h"
#include <Arduino.h>

void airQualityController_init() {
  Serial.begin(SERIAL_BAUD_RATE);

  gasSensor_init();
  alarmLed_init();
  valveServo_init();
  lcdDisplay_init();
}

void airQualityController_update() {
  int sensorRead = gasSensor_readRaw();
  bool smokeDetected = gasSensor_isSmokeDetected(sensorRead);

  Serial.print("Sensor Reading: ");
  Serial.print(sensorRead);

  lcdDisplay_showAirStatus(sensorRead, smokeDetected);

  if (smokeDetected) {
    Serial.println(" ,Gas is detected");
    alarmLed_setAlert(true);
    valveServo_open();
  } else {
    Serial.println(" ,No gas detected");
    alarmLed_setAlert(false);
    valveServo_close();
  }

  delay(LOOP_DELAY_MS);
}
