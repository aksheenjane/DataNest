# Hardware Testing Checklist

Record the actual outcome after testing the assembled hardware. Do not mark a test as passed before performing it.

| Test | Procedure | Expected result | Result |
|---|---|---|---|
| OLED | Power on the ESP32 | Startup/device status appears | Not tested here |
| MicroSD | Insert supported FAT-formatted card and restart | Serial Monitor reports card ready | Not tested here |
| Hotspot | Scan Wi-Fi networks | `DataNest` appears | Not tested here |
| Web page | Connect and open `http://192.168.4.1` | File manager loads | Not tested here |
| Upload | Upload a small file | File appears in list | Not tested here |
| Download | Download that file | Download completes | Not tested here |
| Delete | Delete test file | File disappears | Not tested here |
| Storage | Refresh file list | Usage values update | Not tested here |

## Troubleshooting
- Hotspot missing: check power and Serial Monitor.
- SD initialization failure: check CS/SCK/MISO/MOSI, card format and module voltage.
- OLED blank: check I²C wiring and address (`0x3C`, sometimes `0x3D`).
- Upload failure: check card write support and available space.
