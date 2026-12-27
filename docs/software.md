# Software Documentation

The ESP8266 flight controller firmware lives at:

- [`software/esp8266/F22_NX4_EVO/F22_NX4_EVO.ino`](../software/esp8266/F22_NX4_EVO/F22_NX4_EVO.ino)

## Control Loop (`250 Hz` Target)

Each iteration of `loop()` targets `LOOP_US = 4000 µs` (`250 Hz`) and executes
in this order:

1. Busy-wait until `4000 µs` elapsed while servicing `server.handleClient()`.
2. Compute `dt` in seconds, clamped to `[0.001, 0.02]`.
3. Read RC PWM channels (`CH1`, `CH2`, `CH3`, `CH5`) with `pulseIn(pin, HIGH, 25000)`.
4. Select flight mode from `CH5`: `< 1300 µs` → `PASSTHROUGH`, else `STABILISE`.
5. Update IMU roll & pitch via complementary filter (runs in both modes).
6. Compute `pitchCorrection` and `rollCorrection`:
   - `PASSTHROUGH`: `rcEle - 1500` and `rcAil - 1500` (`±500 µs`).
   - `STABILISE`: `(targetAngle - fusedAngle) * HOLD_P_GAIN`, with optional
     `revPitch`/`revRoll`, clamped to `±MAX_CORRECTION` (`±400 µs`).
7. Apply elevon mixer:
   - `leftOut  = constrain(1500 + cfg.trimLeft  + pitchCorrection + rollCorrection, 1000, 2000)`
   - `rightOut = constrain(1500 + cfg.trimRight - pitchCorrection + rollCorrection, 1000, 2000)`
8. Write servo pulses (applying `us = 3000.0f - us` when `revLeft`/`revRight`
   is true).
9. Write direct CH3 throttle passthrough (`1000–2000 µs`) to the ESC.
10. Print serial telemetry at `115200` baud every `100 ms` (`~10 Hz`).

## Key Constants

| Constant | Value | Description |
| --- | --- | --- |
| `LOOP_US` | `4000` | Target loop period (`250 Hz`) |
| `PULSEIN_TIMEOUT` | `25000` | `pulseIn()` timeout in µs |
| `MPU_ADDR` | `0x68` | MPU-6050 I²C address |
| `GYRO_SCALE` | `65.5f` | LSB/(°/s) at `±500 °/s` (`0x08`) |
| `ACCEL_SCALE` | `8192.0f` | LSB/g at `±4 g` (`0x08`) |
| `COMP_FILTER_ALPHA` | `0.98f` | Complementary filter gyro weight |
| `MAX_STICK_ANGLE` | `3.0f` | Default full-stick target angle (°) |
| `HOLD_P_GAIN` | `8.0f` | Angle-hold proportional gain (µs/°) |
| `MAX_CORRECTION` | `400.0f` | Maximum autopilot correction (µs) |
| `EEPROM_SIZE` | `64` | Emulated EEPROM bytes |
| `EEPROM_MAGIC` | `0xF22E0001UL` | Settings layout version guard |

## Complementary Filter

```text
angle = alpha * (angle + gyroRate * dt) + (1 - alpha) * accelAngle
accelRoll  = atan2f(ay, az)  * 180 / PI
accelPitch = atan2f(-ax, az) * 180 / PI
```

## EEPROM Settings Layout (`64` bytes)

| Field | Type | Default (fresh board) | Web UI Range |
| --- | --- | --- | --- |
| `magic` | `uint32_t` | `0xF22E0001UL` | *(internal)* |
| `trimLeft` | `int16_t` | `0` | `-100` to `100 µs` |
| `trimRight` | `int16_t` | `0` | `-100` to `100 µs` |
| `revLeft` | `bool` | `false` | checkbox |
| `revRight` | `bool` | `false` | checkbox |
| `revPitch` | `bool` | `false` | checkbox |
| `revRoll` | `bool` | `false` | checkbox |
| `maxStickAngle` | `float` | `3.0f` | `0.5` to `15.0°` |

## Onboard Wi-Fi Web UI

- **SSID:** `F22_NX4_EVO` (**open AP — no password**)
- **IP:** `192.168.4.1` (HTTP port `80`)
- **Routes:**
  - `GET /` — renders status, IMU angle snapshot, and settings form (HTML in `PROGMEM`)
  - `POST /save` — persists trims, reversal flags, and `maxStickAngle` to EEPROM
  - `GET /calibrate` — runs 500-sample gyro bias calibration (`~2 s`, keep stationary)

## Known Code Limitations

- `readRC()` uses blocking `pulseIn()` and returns `1500 µs` on timeout for
  **all** channels, including CH3 throttle. Configure receiver failsafe to
  `1000 µs` throttle cutoff.
- Open Wi-Fi AP has no authentication on `/save` or `/calibrate`.
- `HOLD_P_GAIN` is hardcoded and not exposed in the Web UI.
- Controller is P-only (no `I` or `D` terms).
- Fresh EEPROM initializes `revRight = false`; verify against physical servo
  orientation with the propeller removed.
