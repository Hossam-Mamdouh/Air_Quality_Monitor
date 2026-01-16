# Air Quality Monitor

An Arduino-based air quality monitoring system that detects smoke/gas and automatically controls an oxygen valve system with LCD display and LED indicators.

## Overview

This project uses an MQ135 gas sensor to monitor air quality levels. When smoke or harmful gases are detected above the threshold, the system:
- Displays warnings on an LCD screen
- Activates an LED alarm
- Automatically opens an oxygen valve using a servo motor
- Provides real-time feedback via serial monitor

## Features

- **Real-time Air Quality Monitoring**: Continuous monitoring using MQ135 gas sensor
- **LCD Display**: 16x2 I2C LCD shows current air quality readings and status
- **Visual Alarm**: LED indicator for gas detection alerts
- **Automatic Valve Control**: Servo-controlled oxygen valve that opens when gas is detected
- **Serial Output**: Real-time sensor readings and system status via serial monitor
- **Threshold-based Detection**: Configurable air quality threshold (default: 200)

## Hardware Requirements

### Components
- Arduino Uno
- MQ135 Gas Sensor
- 16x2 LCD Display with I2C backpack
- Servo Motor (for valve control)
- LED (alarm indicator)
- Jumper wires
- Breadboard or PCB

### Pin Connections

| Component | Arduino Pin | Notes |
|-----------|-------------|-------|
| MQ135 Sensor | A0 | Analog input |
| Alarm LED | Pin 5 | Digital output |
| Servo Motor | Pin 3 | PWM output |
| LCD (I2C) | SDA/SCL | I2C communication (A4/A5 on Uno) |

### I2C LCD Address
- Default LCD I2C address: `0x27`
- If your LCD uses a different address, modify the address in the code

## Software Requirements

- **Platform**: PlatformIO
- **Framework**: Arduino
- **Board**: Arduino Uno
- **Libraries**: 
  - LiquidCrystal_I2C (for LCD control)
  - Servo (for motor control)
  - Arduino.h (core framework)

## Installation

### Using PlatformIO

1. Clone this repository or download the source code
2. Open the project folder in VS Code with PlatformIO extension
3. The required libraries are already specified in `platformio.ini`
4. Build and upload to your Arduino Uno

### Manual Library Installation

If using Arduino IDE:
```
Install the following libraries:
- LiquidCrystal I2C by Frank de Brabander
- Servo (usually pre-installed)
```

## Configuration

### Air Quality Threshold
The default threshold is set to 200. To modify:
```cpp
int standardAir = 200;  // Change this value as needed
```

### Servo Range
The oxygen valve servo operates from 0° (closed) to 180° (open):
- Modify the range in `Open_Valve()` and `Close_Valve()` functions if needed

## Usage

1. **Power on** the system
2. **Monitor readings** on the LCD display and serial monitor (9600 baud)
3. **Normal operation**: Shows "Air Quality: [value]" and "No Smoke"
4. **Gas detected**: Shows "Air Quality: [value]" and "Smoke Detected"
   - LED alarm activates
   - Oxygen valve opens automatically
   - Serial monitor shows valve status
5. **System recovery**: When air quality returns to normal, valve closes automatically

## System Operation

### Normal Mode
- Displays current air quality reading
- Shows "No Smoke" status
- LED alarm is off
- Oxygen valve remains closed

### Alert Mode (Gas Detected)
- Displays "Smoke Detected" warning
- LED alarm activates (Pin 5 HIGH)
- Oxygen valve opens (servo moves to 180°)
- Serial monitor logs valve operation

## Troubleshooting

### Common Issues

**LCD not displaying:**
- Check I2C connections (SDA/SCL)
- Verify I2C address (try I2C scanner if needed)
- Ensure LCD backpack is properly connected

**Sensor readings seem incorrect:**
- Allow 24-48 hours for MQ135 sensor to stabilize
- Calibrate in clean air environment
- Check analog pin connections

**Servo not responding:**
- Verify power supply (servos need adequate current)
- Check PWM pin connection (Pin 3)
- Ensure servo is not mechanically stuck

**Gas always detected:**
- Sensor may need calibration
- Adjust `standardAir` threshold value
- Check for sensor drift over time

## Circuit Diagram

```
Arduino Uno Connections:
┌─────────────┐
│  Arduino    │
│    Uno      │
├─────────────┤
│ A0    ←──── MQ135 Signal
│ A4    ←──── LCD SDA
│ A5    ←──── LCD SCL
│ Pin 3 ───→  Servo Signal
│ Pin 5 ───→  LED (+)
│ 5V    ───→  Power Rails
│ GND   ───→  Ground Rails
└─────────────┘
```

## Contributing

1. Fork the repository
2. Create your feature branch (`git checkout -b feature/AmazingFeature`)
3. Commit your changes (`git commit -m 'Add some AmazingFeature'`)
4. Push to the branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

## License

This project is licensed under the terms specified in the LICENSE file.