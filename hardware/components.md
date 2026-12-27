# Hardware Components (Bill of Materials)

Only components confirmed from the project description and
`software/esp8266/F22_NX4_EVO/F22_NX4_EVO.ino` are listed below. Unverified
model numbers and ratings are explicitly marked **TBD** rather than guessed.

| Category | Component | Qty | Confirmed Specs / Notes |
| --- | --- | ---: | --- |
| Airframe | DIY foam-board F-22 Raptor airframe | 1 | Built from [`plans/DIY-F22-RC-Airplane-Technical-IND.pdf`](plans/DIY-F22-RC-Airplane-Technical-IND.pdf); exact thickness/dimensions TBD |
| Microcontroller | ESP8266 board (NodeMCU / Wemos D1 Mini) | 1 | Used with `Wire`, `Servo`, `ESP8266WiFi`, `ESP8266WebServer`, `EEPROM` |
| IMU | MPU-6050 6-axis gyro + accelerometer | 1 | I²C address `0x68`, `400 kHz`, `±500 °/s`, `±4 g` |
| RC System | Transmitter + receiver | 1 set | At least 5 channels (`CH1`, `CH2`, `CH3`, `CH5`), PWM `1000–2000 µs`; exact model TBD |
| Servos | Elevon servos (left & right) | 2 | Driven at `50 Hz` (`1000–2000 µs`); exact model/torque TBD |
| Propulsion | Electronic Speed Controller (ESC) | 1 | Driven directly by CH3 passthrough; amp rating/BEC TBD |
| Propulsion | Brushless motor | 1 | Exact size/KV TBD |
| Propulsion | Propeller | 1 | Exact diameter/pitch TBD |
| Power | Flight battery | 1 | Exact chemistry/cell count/capacity/C-rating TBD |
| Wiring & Misc | Jumper wires, connectors, control horns, pushrods | — | Exact lengths/types TBD |
