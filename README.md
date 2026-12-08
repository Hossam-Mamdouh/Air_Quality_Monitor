# Air Quality Monitor

Modular Arduino Uno project that monitors air quality using an MQ135 gas sensor, shows readings on a 16x2 I2C LCD, controls an alarm LED, and opens or closes an oxygen valve via servo.

![Air Quality Monitor](photos/Air_Quality_Monitor.png)

---

## Features

- Real-time MQ135 analog reading
- Threshold-based smoke/gas detection (default threshold: 200)
- LCD status output with live reading and detection message
- Alarm LED control when gas is detected
- Servo-driven oxygen valve control
- Serial logs for monitoring and debugging
- Modular codebase (separate modules per hardware component)

---

## Hardware

| Component | Qty | Notes |
|-----------|-----|-------|
| Arduino Uno | 1 | ATmega328P |
| MQ135 Gas Sensor | 1 | Analog output used |
| 16x2 LCD with I2C backpack | 1 | Address 0x27 |
| Servo Motor | 1 | Valve actuator |
| Red LED | 1 | Alarm indicator |
| 220 ohm resistor | 1 | LED current limiting |
| Breadboard + jumper wires | 1 set | Wiring |

---

## Wiring / Pinout

| Signal | Arduino Pin | Notes |
|--------|-------------|-------|
| MQ135 analog output | A0 | Sensor read input |
| Alarm LED | D5 | HIGH when gas detected |
| Servo signal | D3 | PWM control line |
| LCD SDA | A4 | I2C data |
| LCD SCL | A5 | I2C clock |
| LCD VCC / GND | 5V / GND | Power |
| MQ135 VCC / GND | 5V / GND | Power |
| Servo VCC / GND | 5V / GND | Power (external 5V recommended if needed) |

---

## Software Dependencies

| Library | Version | Purpose |
|---------|---------|---------|
| LiquidCrystal_I2C | ^1.1.4 | LCD driver |
| Servo | ^1.2.2 | Servo motor control |

Dependencies are declared in platformio.ini.

---

## Build & Upload

```bash
# Build
pio run

# Upload
pio run --target upload

# Serial monitor (9600 baud)
pio device monitor --baud 9600
```

---

## Usage

1. Wire the components according to the pinout table.
2. Build and upload the firmware to Arduino Uno.
3. Open Serial Monitor at 9600 baud.
4. LCD first line shows Air Quailty and current reading.
5. If reading exceeds the threshold, LCD shows Smoke Detected, LED turns on, and the valve opens.
6. When reading returns below threshold, LED turns off and the valve closes.

To adjust sensitivity, change STANDARD_AIR_THRESHOLD in include/config.h.

---

## File Structure

```
Air_Quality_Monitor/
├── .github/
│   └── skills/
│       └── arduino-from-schematic/
│           ├── SKILL.md
│           └── references/
│               ├── module-template.md
│               └── readme-template.md
├── .gitignore
├── .vscode/
│   ├── extensions.json
│   └── settings.json
├── LICENSE
├── photos/
│   ├── .gitkeep
│   └── Air_Quality_Monitor.png
├── schematic/
│   ├── .gitkeep
│   └── schematic.jpg
├── include/
│   ├── alarm_led.h
│   ├── air_quality_controller.h
│   ├── config.h
│   ├── gas_sensor.h
│   ├── lcd_display.h
│   └── valve_servo.h
├── src/
│   ├── alarm_led.cpp
│   ├── air_quality_controller.cpp
│   ├── gas_sensor.cpp
│   ├── lcd_display.cpp
│   ├── main.cpp
│   └── valve_servo.cpp
├── platformio.ini
└── README.md
```

---

## License

See LICENSE.
