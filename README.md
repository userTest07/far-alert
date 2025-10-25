# Fire Alert System - ESP32

This is an Arduino/ESP32 project for a fire alert system using:

- DHT11 temperature and humidity sensor
- PIR motion sensor
- Buzzer and LED for alerts

## Hardware Setup

- DHT11 data pin → GPIO4
- PIR sensor → GPIO15
- Buzzer → GPIO13
- LED → GPIO2

## Build & Upload

### Using PlatformIO (Recommended)

1. Install PlatformIO:

   ```bash
   pip install platformio
   ```

2. Build the project:

   ```bash
   pio run
   ```

3. Upload to ESP32:

   ```bash
   pio run --target upload
   ```

4. Monitor serial output:
   ```bash
   pio device monitor
   ```

### Using Arduino IDE

1. Install the DHT sensor library from Library Manager:

   - DHT sensor library by Adafruit
   - Adafruit Unified Sensor

2. Copy `main.cpp` content to a new Arduino sketch

3. Select your ESP32 board and upload

## Alert Conditions

- Temperature > 50°C triggers alarm
- Motion detection triggers alarm
- Buzzer and LED activate when alert is triggered
