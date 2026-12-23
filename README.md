# ESP32 Gas Leakage Detector
By **Harshad Jadhav**
## Features
- Detects LPG/smoke with MQ-2 or MQ-6 sensor
- Buzzer alarm and relay output for exhaust fan
- OLED status display, Serial Monitor RAW values
- Hysteresis so alarm does not flicker
## Hardware required
- ESP32 DevKit, MQ-2 or MQ-6 module, buzzer, 5V relay module, SSD1306 OLED (optional)
## Wiring
| Part | ESP32 pin |
|---|---|
| MQ sensor AO | GPIO34 |
| MQ sensor VCC | 5V (VIN) |
| MQ sensor GND | GND |
| Buzzer + | GPIO25 |
| Relay IN | GPIO26 |
| OLED SDA / SCL | GPIO21 / GPIO22 |
## Calibration (important)
1. Power the sensor and wait 2-3 minutes for warm-up.
2. Open Serial Monitor in clean air and note the RAW value.
3. Set `GAS_THRESHOLD` about 400-600 above the clean-air value.
4. Test safely with a small amount of gas near the sensor. Never test with a big leak or flame.
## Upload steps
1. Install libraries: Adafruit GFX, Adafruit SSD1306.
2. Board: ESP32 Dev Module. Select port and upload.
## Safety
This is a learning project, not a certified safety device. Keep mains wiring isolated; relay contact side must be wired by a qualified person.
