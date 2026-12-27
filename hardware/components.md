# Hardware Components (Bill of Materials)

Only components confirmed from the project description and
`software/esp8266/F22_NX4_EVO/F22_NX4_EVO.ino` are listed below. Unverified
model numbers and ratings are explicitly marked **TBD** rather than guessed.

| Category | Component | Qty | Confirmed Specs / Notes |
| --- | --- | ---: | --- |
| Airframe | DIY foam-board F-22 Raptor airframe | 1 | Built from [`plans/DIY-F22-RC-Airplane-Technical-IND.pdf`](plans/DIY-F22-RC-Airplane-Technical-IND.pdf) with tape-covered white/green/black livery and mid-fuselage pusher prop slot; exact thickness/dimensions TBD |
| Microcontroller | ESP8266 board (NodeMCU / Wemos D1 Mini) | 1 | Used with `Wire`, `Servo`, `ESP8266WiFi`, `ESP8266WebServer`, `EEPROM` |
| Carrier Board | Solderable perfboard prototype carrier | 1 | Visible in rear internal bay photos routing signal and power leads |
| IMU | MPU-6050 6-axis gyro + accelerometer (`GY-521` breakout) | 1 | Blue `GY-521` module visible in underside bay; I²C address `0x68`, `400 kHz`, `±500 °/s`, `±4 g` |
| RC System | Transmitter + receiver | 1 set | At least 5 channels (`CH1`, `CH2`, `CH3`, `CH5`), PWM `1000–2000 µs`; exact model TBD |
| Servos | Blue micro servos (left & right elevons) | 2 | Externally mounted on fuselage sides with pushrods to elevons, `50 Hz` (`1000–2000 µs`); exact model/torque TBD |
| Propulsion | Brushless motor (`A2212/6T 2200KV`) | 1 | Label `A2212/6T 2200KV` verified from underside build photo; mid-mounted pusher configuration |
| Propulsion | Red 3-blade pusher propeller | 1 | Visible in build photos; exact diameter/pitch TBD |
| Propulsion | Electronic Speed Controller (ESC) | 1 | Driven directly by CH3 passthrough; amp rating/BEC TBD |
| Power | Flight battery + yellow `XT60` connector | 1 | Yellow `XT60` battery connector verified in underside bay; exact chemistry/cell count/capacity/C-rating TBD |
| Wiring & Misc | Jumper wires, connectors, control horns, pushrods | — | Exact lengths/types TBD |
