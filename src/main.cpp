#include "air_quality_controller.h" // Pull in the air quality controller public API (init + update)
#include <Arduino.h> // Arduino core framework: setup(), loop(), Serial, etc.

void setup() {
  // Called once at power-on; initialise all hardware modules and the air
  // quality controller
  airQualityController_init();
}

void loop() {
  // Called repeatedly; read sensor, update LCD/LED/valve states, and print
  // debug info
  airQualityController_update();
}
