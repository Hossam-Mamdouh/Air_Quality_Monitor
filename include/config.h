#pragma once

// Pin Assignments
#define PIN_GAS_SENSOR A0
#define PIN_ALARM_LED 5
#define PIN_VALVE_SERVO 3

// LCD Configuration
#define LCD_I2C_ADDR 0x27
#define LCD_COLS 16
#define LCD_ROWS 2

// Monitoring Constants
#define SERIAL_BAUD_RATE 9600
#define STANDARD_AIR_THRESHOLD 200
#define LOOP_DELAY_MS 200

// Servo Motion Profile
#define SERVO_CLOSED_ANGLE 0
#define SERVO_OPEN_ANGLE 180
#define SERVO_STEP_DELAY_MS 15
