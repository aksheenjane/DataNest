# Working Principle

I use the ESP32 as the controller and wireless access point for DataNest.

1. On startup, the ESP32 initializes the OLED display and SPI interface.
2. It initializes the MicroSD card and creates a Wi-Fi hotspot named `DataNest`.
3. A phone or laptop connects directly to this hotspot. Internet access is not required.
4. The ESP32 hosts a local HTTP web server at `192.168.4.1`.
5. The browser interface displays stored files and estimated storage usage.
6. I can upload, download or delete files through the browser.
7. The files remain on the MicroSD card; they are not uploaded to a cloud service.
