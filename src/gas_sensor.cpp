#include "gas_sensor.h"
#include "config.h"
#include <Arduino.h>

void gasSensor_init() { pinMode(PIN_GAS_SENSOR, INPUT); }

int gasSensor_readRaw() { return analogRead(PIN_GAS_SENSOR); }

bool gasSensor_isSmokeDetected(int reading) {
  return reading > STANDARD_AIR_THRESHOLD;
}
