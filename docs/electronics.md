# Electronics & Wiring Reference

All pin assignments below are verified directly against
[`software/esp8266/F22_NX4_EVO/F22_NX4_EVO.ino`](../software/esp8266/F22_NX4_EVO/F22_NX4_EVO.ino).

## Pin Mapping (ESP8266 NodeMCU / Wemos D1 Mini)

| Function | Constant | NodeMCU Pin | GPIO | Direction | Signal / Protocol | Notes |
| --- | --- | --- | --- | --- | --- | --- |
| MPU-6050 SDA | *(Wire.begin)* | `D2` | `GPIO4` | Bidir | I²C Data | Address `0x68` (AD0 low) |
| MPU-6050 SCL | *(Wire.begin)* | `D1` | `GPIO5` | Out | I²C Clock | `400 kHz` fast mode |
| CH1 Aileron | `PIN_RC_AIL` | `D7` | `GPIO13` | In | RC PWM | `1000–2000 µs` |
| CH2 Elevator | `PIN_RC_ELE` | `D8` | `GPIO15` | In | RC PWM | `1000–2000 µs` (boot-strapping pin) |
| CH3 Throttle | `PIN_RC_THR` | `D5` | `GPIO14` | In | RC PWM | `1000–2000 µs` |
| CH5 Mode Switch | `PIN_RC_MODE` | `D0` | `GPIO16` | In | RC PWM | `< 1300 µs` PASS, `≥ 1300 µs` STAB |
| Left Elevon Servo | `PIN_SERVO_LEFT` | `D4` | `GPIO2` | Out | Servo PWM | `50 Hz`, `1000–2000 µs` (boot-strapping pin) |
| Right Elevon Servo | `PIN_SERVO_RIGHT` | `D3` | `GPIO0` | Out | Servo PWM | `50 Hz`, `1000–2000 µs` (boot-strapping pin) |
| ESC / Throttle | `PIN_ESC` | `D6` | `GPIO12` | Out | ESC PWM | Direct CH3 passthrough |

*(Note: `CH2 Elevator` uses NodeMCU `D8` = `GPIO15`.)*

## Wiring & Electrical Safety Considerations

- **Power distribution:** Ensure servos and the ESP8266 share a common ground.
  Power specifications (ESC BEC voltage/current, LiPo cell count, connector
  type) are not recorded in the firmware — double-check ratings for your exact
  components.
- **Logic levels:** ESP8266 GPIO pins are **3.3 V** logic (not officially 5 V
  tolerant). Verify receiver PWM signal voltage before wiring directly.
- **Boot-strapping pins:** `GPIO0 (D3)`, `GPIO2 (D4)`, and `GPIO15 (D8)`
  control ESP8266 boot mode at reset/power-on. Test cold boots with all servos
  and receiver channels attached.
- **Bench testing:** Remove the propeller before connecting the flight battery
  or testing ESC throttle output.
