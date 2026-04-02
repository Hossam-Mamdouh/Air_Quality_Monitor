#include "lcd_display.h"
#include "config.h"
#include <LiquidCrystal_I2C.h>

static LiquidCrystal_I2C _lcd(LCD_I2C_ADDR, LCD_COLS, LCD_ROWS);

void lcdDisplay_init() {
  _lcd.init();
  _lcd.backlight();
}

void lcdDisplay_showAirStatus(int sensorReading, bool smokeDetected) {
  _lcd.clear();
  _lcd.setCursor(0, 0);
  _lcd.print("Air Quailty:");
  _lcd.print(sensorReading);

  _lcd.setCursor(smokeDetected ? 0 : 4, 1);
  _lcd.print(smokeDetected ? "Smoke Detected" : "No Smoke");
}
