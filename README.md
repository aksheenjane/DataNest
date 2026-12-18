# DataNest – ESP32 Wireless Storage

I built DataNest as a portable wireless storage device using an ESP32, a MicroSD card and an OLED display. The ESP32 creates its own Wi-Fi hotspot, so I can connect a phone or laptop directly and transfer files through a browser without an internet connection or cloud storage.

## Features I implemented
- ESP32 Wi-Fi hotspot (access point).
- Local browser-based file manager.
- Upload, download and delete files on the MicroSD card.
- Storage usage display.
- SSD1306 OLED status display.
- Local operation without cloud dependency.

## Hardware
- ESP32 DevKit V1 / ESP32-WROOM-32
- SPI MicroSD module and microSD card
- SSD1306 128×64 I²C OLED
- Jumper wires and USB power

## Wiring

| Module | ESP32 GPIO |
|---|---:|
| MicroSD CS | 5 |
| MicroSD SCK | 18 |
| MicroSD MISO | 19 |
| MicroSD MOSI | 23 |
| OLED SDA | 21 |
| OLED SCL | 22 |

Connect grounds together. Check the actual module labels and voltage requirements before powering the circuit. Some SD breakout boards accept 5 V and include regulation/level shifting; others are 3.3 V only.

The wiring reference supplied with my project is in `Hardware/wiring-diagram.webp`.

## Libraries and software
Install the Espressif **esp32** board platform in Arduino IDE Boards Manager.

Install these libraries using Library Manager:
- Adafruit GFX Library
- Adafruit SSD1306

`WiFi.h`, `WebServer.h`, `SPI.h`, `SD.h` and `Wire.h` are included with the ESP32 Arduino core. This firmware uses HTTP, not FTP, so no separate FTP library is needed.

## Upload and use
1. Open `Code/DataNest/DataNest.ino` in Arduino IDE.
2. Select the matching ESP32 board (commonly **ESP32 Dev Module**) and serial port.
3. Change `AP_SSID` and `AP_PASSWORD` near the top of the sketch if required.
4. Upload the sketch.
5. Open Serial Monitor at **115200 baud**.
6. Connect a phone or laptop to the `DataNest` Wi-Fi network.
7. Open `http://192.168.4.1` in a browser.
8. Use the page to upload, download, delete and list files.

Default demonstration hotspot:
- SSID: `DataNest`
- Password: `DataNest123`
- Web address: `http://192.168.4.1`

Change the default password before use beyond a classroom demonstration.

## Project contents
- `Code/DataNest/DataNest.ino` – complete firmware.
- `Hardware/` – wiring reference and component list.
- `Documentation/` – working principle, setup and test checklist.
- `Images/project-poster.pdf` – my project poster.

## Limitations
This is a local prototype, not an encrypted cloud service. HTTP traffic is unencrypted and the web interface does not implement user accounts. Use it only on a trusted local connection and do not expose it to the public internet. Actual performance depends on the ESP32, SD card, power supply and Wi-Fi environment. Test each function on the assembled hardware before claiming it as verified.

## Future scope
- Add user authentication and access permissions.
- Add end-to-end encryption.
- Develop a mobile application.
- Add scheduled backups and larger storage support.
- Integrate IoT data logging.
