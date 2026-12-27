# Security Policy

## Scope

This project includes ESP8266 flight controller firmware
(`software/esp8266/F22_NX4_EVO/F22_NX4_EVO.ino`) and a static GitHub Pages
web simulator (`website/`).

## Known Firmware Security & Safety Notes

1. **Open Wi-Fi Access Point:** `WiFi.softAP("F22_NX4_EVO")` creates an open
   (unencrypted, passwordless) Wi-Fi network at `192.168.4.1` with unauthenticated
   HTTP endpoints (`/`, `/save`, `/calibrate`). Anyone within Wi-Fi range can
   modify servo trims, reversal flags, stick scaling, or trigger gyro
   calibration.
   - **Mitigation:** Use only during controlled bench setup or in a clear area.
     Disable the AP during flight or add a WPA2 passphrase before operating in
     populated areas.
2. **RC Signal Loss Behavior:** On `pulseIn()` timeout, `readRC()` returns
   `RC_MID` (`1500 µs`) for all channels — **including CH3 Throttle**! A lost
   receiver signal can command ~50% throttle instead of motor cutoff.
   - **Mitigation:** Do not fly without proper receiver hardware failsafe
     (throttle = `1000 µs`) configured on your RC transmitter/receiver **and**
     verified on the bench with the propeller removed.
3. **No Secrets in Repository:** Do not commit Wi-Fi passwords, API keys, or
   GitHub tokens into issues, pull requests, or firmware commits.

## Reporting a Vulnerability or Safety Defect

Please report security issues or flight-safety defects responsibly by opening
a GitHub Security Advisory (if enabled on the repository) or an issue with
clear reproduction steps at
`https://github.com/niravkum47-dot/f22-raptor-rc/issues` — without posting any
live credentials or personal information.
