# Hardware Components

| Component | Purpose |
|---|---|
| ESP32 DevKit V1 | Controller and Wi-Fi access point |
| SPI MicroSD module | Removable storage interface |
| microSD card | Stores uploaded files |
| SSD1306 128×64 OLED | Displays device status and IP address |
| Jumper wires | Electrical connections |
| USB supply | Powers the ESP32 during development |

Firmware pin map:
- MicroSD: CS GPIO 5, SCK GPIO 18, MISO GPIO 19, MOSI GPIO 23
- OLED: SDA GPIO 21, SCL GPIO 22

Check actual module pin labels and voltage requirements before powering the circuit.
