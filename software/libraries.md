# Software Libraries & Dependencies

## ESP8266 Firmware (`F22_NX4_EVO.ino`)

All `#include` directives in
[`software/esp8266/F22_NX4_EVO/F22_NX4_EVO.ino`](esp8266/F22_NX4_EVO/F22_NX4_EVO.ino)
come from the official **Arduino Core for ESP8266**
(`https://github.com/esp8266/Arduino`):

| Header | Purpose | Source / Typical License |
| --- | --- | --- |
| `<Arduino.h>` | Core Arduino APIs (`micros`, `pulseIn`, `constrain`, `Serial`) | Arduino ESP8266 Core (LGPL-2.1) |
| `<Wire.h>` | I²C master communication with MPU-6050 (`400 kHz`) | Arduino ESP8266 Core (LGPL-2.1) |
| `<Servo.h>` | `50 Hz` PWM control for left/right elevons and ESC | Arduino ESP8266 Core (LGPL-2.1) |
| `<ESP8266WiFi.h>` | SoftAP mode (`F22_NX4_EVO`, `192.168.4.1`) | Arduino ESP8266 Core (LGPL-2.1) |
| `<ESP8266WebServer.h>` | HTTP configuration server on port `80` | Arduino ESP8266 Core (LGPL-2.1) |
| `<EEPROM.h>` | 64-byte Flash-emulated settings storage | Arduino ESP8266 Core (LGPL-2.1) |

No external third-party Arduino libraries are required.

## Web Simulator (`website/index.html`)

Loaded at runtime via HTTPS CDNs (not bundled in this repository):

| Library / Asset | Version | Source | License |
| --- | --- | --- | --- |
| Three.js (`three.min.js`) | `r128` | `cdnjs.cloudflare.com` | MIT License |
| `STLLoader.js` | `0.128.0` | `cdn.jsdelivr.net` | MIT License |
| Google Fonts (`Rajdhani`, `Share Tech Mono`, `Exo 2`) | — | `fonts.googleapis.com` | SIL Open Font License 1.1 |
