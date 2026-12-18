# Libraries and Setup

## Board platform
Install **esp32 by Espressif Systems** using Arduino IDE Boards Manager.

## External libraries
Install using Arduino IDE Library Manager:
- Adafruit GFX Library
- Adafruit SSD1306

## Included with the ESP32 Arduino core
- WiFi.h
- WebServer.h
- SPI.h
- SD.h
- Wire.h

This firmware uses the built-in `WebServer` library for a browser-based file manager. It does not require an FTP library.

## Suggested IDE settings
- Board: ESP32 Dev Module (or the exact matching board entry)
- Serial Monitor: 115200 baud
- Select the correct serial port before uploading.
