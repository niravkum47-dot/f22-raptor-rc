# F-22 Raptor RC Aircraft — NX4 EVO Flight Controller

An experimental DIY remote-controlled (RC) F-22 Raptor delta-wing aircraft
project built between **August 2025 and March 2026**, featuring custom
foam-board airframe plans, an **ESP8266 + MPU-6050** flight controller
(`F22_NX4_EVO.ino`), elevon mixing, complementary-filter attitude estimation,
and an interactive browser-based 3D masterclass simulator.

> **Interactive Simulator & Docs:**
> [https://niravkum47-dot.github.io/f22-raptor-rc/](https://niravkum47-dot.github.io/f22-raptor-rc/)
>
> **Note:** This is an independent hobbyist/educational RC aircraft project —
> **not** a real military aircraft. **A real flight demonstration has not yet
> been published and is coming soon.**

---

## Project Status

| Milestone | Status | Notes |
| --- | --- | --- |
| Aircraft construction | Completed | Foam-board plans archived in [`hardware/plans/`](hardware/plans/) |
| Electronics integration | Completed | ESP8266, MPU-6050, RC receiver PWM inputs, elevon servos, and ESC integrated per [`F22_NX4_EVO.ino`](software/esp8266/F22_NX4_EVO/F22_NX4_EVO.ino) |
| Ground testing | In progress / bench-tested | Hardware testing and troubleshooting conducted; formal quantitative test logs not yet uploaded |
| Real flight demonstration | **Coming soon** | No successful flight demonstration is claimed or published yet |

---

## Table of Contents

- [Aircraft Overview](#aircraft-overview)
- [Project Development Timeline](#project-development-timeline)
- [Electronics Architecture](#electronics-architecture)
- [Hardware Components](#hardware-components)
- [Software Architecture](#software-architecture)
- [Features](#features)
- [Project Media & Plans](#project-media--plans)
- [Development & Testing](#development--testing)
- [Known Limitations](#known-limitations)
- [Future Development](#future-development)
- [Safety Disclaimer](#safety-disclaimer)
- [Setup & Usage](#setup--usage)
- [Repository Structure](#repository-structure)
- [License Information](#license-information)
- [Credits & Acknowledgements](#credits--acknowledgements)

---

## Aircraft Overview

This DIY RC delta-wing build uses **elevons** (combined elevator and aileron
trailing-edge control surfaces) so a single pair of servos provides both pitch
and roll control:

- **Pitch (symmetric):** Both elevons deflect together to shift lift aft/forward
  and generate a pitching moment.
- **Roll (differential):** Left and right elevons deflect in opposite
  directions to generate a rolling moment.

Detailed build overview: [docs/project-overview.md](docs/project-overview.md).

---

## Project Development Timeline

Built over **August 2025 – March 2026**:

- **Aug 2025 – Mar 2026:** Airframe construction and assembly, electronic system
  integration, RC control system setup, ESP8266 + MPU-6050 integration,
  elevon servo and ESC/motor wiring, flight-stabilization experimentation, and
  hardware testing/troubleshooting.
- **May – Dec 2026:** Technical documentation, interactive 3D masterclass
  simulator website, repository organization, and GitHub Pages deployment.
- **Next:** Publishing build photos/testing footage and the **real flight
  demonstration (coming soon)**.

Full log: [docs/development-log.md](docs/development-log.md).

---

## Electronics Architecture

The ESP8266 acts as the central controller, reading four RC PWM channels from
the receiver, reading raw 6-axis IMU data over 400 kHz I²C from an MPU-6050,
and outputting 50 Hz servo/ESC PWM pulses.

| Signal | NodeMCU Pin | ESP8266 GPIO | Direction | Protocol / Notes |
| --- | --- | --- | --- | --- |
| MPU-6050 SDA | `D2` | `GPIO4` | Bidir | I²C data (`0x68`) |
| MPU-6050 SCL | `D1` | `GPIO5` | Out | I²C clock (`400 kHz`) |
| CH1 Aileron | `D7` | `GPIO13` | In | RC PWM (`1000–2000 µs`) |
| CH2 Elevator | `D8` | `GPIO15` | In | RC PWM (`1000–2000 µs`) |
| CH3 Throttle | `D5` | `GPIO14` | In | RC PWM (`1000–2000 µs`) |
| CH5 Mode Switch | `D0` | `GPIO16` | In | RC PWM (`<1300` PASS, `≥1300` STAB) |
| Left Elevon | `D4` | `GPIO2` | Out | Servo PWM (`50 Hz`, reversible) |
| Right Elevon | `D3` | `GPIO0` | Out | Servo PWM (`50 Hz`, reversible) |
| ESC / Throttle | `D6` | `GPIO12` | Out | ESC PWM (direct CH3 passthrough) |

More details: [docs/electronics.md](docs/electronics.md).

---

## Hardware Components

Components confirmed from the project firmware, build photos, and description
(unverified ratings such as battery specs, ESC amp rating, propeller size, and
exact servo model are marked TBD in [`hardware/components.md`](hardware/components.md)):

- ESP8266 development board (NodeMCU / Wemos D1 Mini form factor) on a green solderable perfboard carrier
- `GY-521` MPU-6050 6-axis gyroscope + accelerometer breakout (I²C address `0x68`)
- RC transmitter & receiver (at least 5 channels: CH1, CH2, CH3, CH5)
- 2× blue micro elevon servos (externally mounted on left & right fuselage sides with pushrods)
- `A2212/6T 2200KV` brushless motor in mid-fuselage pusher slot with red 3-blade propeller
- Electronic Speed Controller (ESC) and yellow `XT60` battery connector
- Foam-board airframe cut from [`hardware/plans/DIY-F22-RC-Airplane-Technical-IND.pdf`](hardware/plans/DIY-F22-RC-Airplane-Technical-IND.pdf)

---

## Software Architecture

Source code lives in
[`software/esp8266/F22_NX4_EVO/F22_NX4_EVO.ino`](software/esp8266/F22_NX4_EVO/F22_NX4_EVO.ino):

- **Target control loop:** `250 Hz` (`LOOP_US = 4000 µs`), `dt` clamped to
  `1–20 ms`.
- **IMU scaling:** Gyro `±500 °/s` (`65.5 LSB/(°/s)`), accel `±4 g`
  (`8192 LSB/g`).
- **Sensor fusion:** Complementary filter with `COMP_FILTER_ALPHA = 0.98f`.
- **Flight modes (CH5):**
  - `PASSTHROUGH` (`< 1300 µs`): direct RC stick passthrough to elevon mixer.
  - `STABILISE` (`≥ 1300 µs`): proportional angle-hold (`HOLD_P_GAIN = 8.0 µs/°`,
    default `MAX_STICK_ANGLE = 3.0°`, clamped to `±400 µs`).
- **Elevon mixer:**
  - `leftOut  = (1500 + trimLeft)  + pitchCorrection + rollCorrection`
  - `rightOut = (1500 + trimRight) - pitchCorrection + rollCorrection`
- **Persistence:** 64-byte emulated EEPROM (`EEPROM_MAGIC = 0xF22E0001UL`).
- **Onboard Web UI:** Open Wi-Fi AP (`F22_NX4_EVO`, `192.168.4.1`, port `80`)
  serving `GET /`, `POST /save`, and `GET /calibrate`.
- **Serial telemetry:** `115200` baud at `~10 Hz`.

Full walkthrough: [docs/software.md](docs/software.md) and
[software/libraries.md](software/libraries.md).

---

## Features

- Dual flight modes (`PASSTHROUGH` / `STABILISE`) toggled via CH5.
- Complementary-filter roll/pitch estimation with 500-sample startup and
  on-demand gyro bias calibration.
- Browser-based onboard configuration portal (`192.168.4.1`) with EEPROM
  persistence for trims, mechanical servo reversals, stabilization axis
  reversals, and stick angle scaling.
- Interactive GitHub Pages web simulator (`website/index.html`) featuring a 3D
  Three.js viewport, HUD/ADI, live filter graphs, elevon deflection diagrams,
  and an interactive elevon mixer.

---

## Project Media & Plans

- **Build video (YouTube):** [I built an RC F-22 Raptor from scratch with a custom gyro!](https://youtu.be/C3R4nI-xnSY) — by **DIY tronics** (`@Thrivepath7`).

  [![Watch the F-22 Raptor RC build video on YouTube](https://i.ytimg.com/vi/C3R4nI-xnSY/hqdefault.jpg)](https://youtu.be/C3R4nI-xnSY)

- **Photographs:** Real aircraft build photographs added to [`media/images/`](media/images/) (EXIF-stripped JPEGs) and showcased on the live website.
- **Foam-board cutting plans (9-page tiled PDF):**
  [`hardware/plans/DIY-F22-RC-Airplane-Technical-IND.pdf`](hardware/plans/DIY-F22-RC-Airplane-Technical-IND.pdf)

| Top View | Side Profile | Front Profile |
| :---: | :---: | :---: |
| ![F-22 Raptor RC top view](media/images/f22-top-view.jpg) | ![F-22 Raptor RC side view](media/images/f22-side-view.jpg) | ![F-22 Raptor RC front view](media/images/f22-front-view.jpg) |

| Rear Electronics Bay | Underside Bay (`A2212/6T 2200KV`, `GY-521`, `XT60`) |
| :---: | :---: |
| ![Rear internal electronics bay behind pusher prop](media/images/f22-electronics-bay-rear.jpg) | ![Underside electronics bay showing A2212/6T 2200KV motor, GY-521 IMU, XT60 connector, and micro servos](media/images/f22-underside-electronics-motor.jpg) |

- **Flight demonstration video:** The **real flight demonstration** has not yet been published (**coming soon**).
- See [docs/media-credits.md](docs/media-credits.md) for asset attribution.

---

## Development & Testing

Hardware integration, bench testing, and troubleshooting were performed on the
airframe and electronics stack between August 2025 and March 2026. Specific
bench logs, thrust measurements, flight times, and video captures have not yet
been published in this repository.

---

## Known Limitations

Audited directly from `F22_NX4_EVO.ino` — review these before any powered test:

1. **Blocking `pulseIn()` & throttle timeout:** `readRC()` uses blocking
   `pulseIn(..., 25000)` and returns `RC_MID` (`1500 µs`) on timeout for **all**
   channels including **CH3 throttle**. Always configure receiver hardware
   failsafe to `1000 µs` (motor off) and verify with the propeller removed.
2. **Open Wi-Fi Access Point:** `WiFi.softAP("F22_NX4_EVO")` has no password or
   authentication on `/save` and `/calibrate`. Restrict use to controlled
   bench/field setup.
3. **ESP8266 boot-strapping pins:** `GPIO0 (D3)`, `GPIO2 (D4)`, and
   `GPIO15 (D8)` are connected to servos/CH2 input; verify clean boot behavior
   with all hardware attached.
4. **Right servo reversal default:** Fresh EEPROM sets `revRight = false` (set
   via Web UI), whereas the web simulator models a physically reversed right
   servo. Always confirm elevon direction on the bench!
5. **P-only angle-hold & compile-time gain:** `HOLD_P_GAIN` (`8.0 µs/°`) is not
   yet editable via the Web UI, and there is no `I` or `D` term.
6. **Blocking calibration:** `calibrateGyro()` runs 500 samples with `delay(4)`
   (~2 s), pausing control output while calibrating.
7. **Unverified embedded 3D model:** The `STL_B64` mesh inside
   `website/index.html` is third-party / ownership unverified and excluded from
   this project's open-source license grants (see
   [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)).

---

## Future Development

- Publish real build photographs, wiring schematic diagrams, and the **real
  flight demonstration video** once completed.
- Document exact BOM specs (airframe dimensions, AUW, battery, ESC, motor KV,
  propeller, servo models).
- Replace blocking `pulseIn()` with pin-change interrupts and safe CH3 throttle
  failsafe (`1000 µs` cutoff on signal loss).
- Add WPA2 passphrase support / option to disable Wi-Fi AP during flight.
- Expose PID gains and telemetry logging via the Web UI.
- Replace the embedded third-party 3D STL preview mesh with an original or
  clearly permissively licensed CAD model.

---

## Safety Disclaimer

Experimental DIY RC aircraft and custom flight-controller firmware carry real
safety risks:

- **Always remove the propeller** during firmware flashing, calibration, Wi-Fi
  configuration, failsafe checks, and servo/mixer bench testing.
- Test and verify control-surface directions and hardware failsafe **before**
  every flight.
- Follow local aviation / drone / RC model regulations, maintain safe distance
  from people, property, and manned airspace, and inspect LiPo batteries safely.
- Software and hardware designs are provided **"AS IS"** without warranty; see
  [LICENSE](LICENSE) and [LICENSING.md](LICENSING.md).

---

## Setup & Usage

### Flashing the ESP8266 Flight Controller
1. Install the [Arduino IDE](https://www.arduino.cc/en/software) and the
   **ESP8266** board package (`Tools → Board → NodeMCU 1.0 (ESP-12E Module)` or
   `Wemos D1 Mini`).
2. Open
   [`software/esp8266/F22_NX4_EVO/F22_NX4_EVO.ino`](software/esp8266/F22_NX4_EVO/F22_NX4_EVO.ino)
   (keep the folder name `F22_NX4_EVO` matching the `.ino` filename).
3. **Remove the propeller** and disconnect the ESC motor power before flashing
   via USB.
4. Select the serial port and upload; open Serial Monitor at `115200` baud to
   inspect calibration and `~10 Hz` telemetry output.
5. Connect to Wi-Fi network **`F22_NX4_EVO`** and open `http://192.168.4.1` to
   calibrate the MPU-6050, trim elevons, verify reversal flags, and save to
   EEPROM.

### Running the Web Simulator Locally
Open [`website/index.html`](website/index.html) in a modern browser with
internet access (Three.js r128, `STLLoader.js`, and Google Fonts load from
CDNs), or visit the live GitHub Pages deployment:
[https://niravkum47-dot.github.io/f22-raptor-rc/](https://niravkum47-dot.github.io/f22-raptor-rc/).

---

## Repository Structure

```text
f22-raptor-rc/
├── README.md
├── LICENSE                                  # MIT License (original software/code)
├── LICENSING.md                             # Multi-license directory guide
├── LICENSES/
│   ├── CERN-OHL-S-2.0.txt                   # Hardware designs & plans
│   ├── MIT.txt                              # Original software & web code
│   └── CC-BY-4.0.txt                        # Original documentation
├── THIRD_PARTY_NOTICES.md                   # Third-party libs & STL notice
├── CONTRIBUTING.md
├── CODE_OF_CONDUCT.md
├── SECURITY.md
├── CHANGELOG.md
├── .gitignore
├── .gitattributes
├── .github/
│   ├── ISSUE_TEMPLATE/
│   │   ├── bug_report.yml
│   │   ├── feature_request.yml
│   │   └── hardware_question.yml
│   └── workflows/
│       └── pages.yml                        # GitHub Pages deployment
├── docs/
│   ├── project-overview.md
│   ├── hardware.md
│   ├── electronics.md
│   ├── software.md
│   ├── development-log.md
│   └── media-credits.md
├── hardware/
│   ├── components.md
│   └── plans/
│       └── DIY-F22-RC-Airplane-Technical-IND.pdf
├── media/
│   └── images/                              # Real RC build photos (CC BY 4.0)
│       ├── f22-top-view.jpg
│       ├── f22-side-view.jpg
│       ├── f22-front-view.jpg
│       ├── f22-electronics-bay-rear.jpg
│       └── f22-underside-electronics-motor.jpg
├── software/
│   ├── libraries.md
│   └── esp8266/
│       └── F22_NX4_EVO/
│           └── F22_NX4_EVO.ino
└── website/
    ├── index.html
    ├── favicon.svg
    └── assets/images/                       # Copies served by GitHub Pages
```

---

## License Information

This repository uses a multi-license arrangement documented in
[LICENSING.md](LICENSING.md) (the root [LICENSE](LICENSE) file is **MIT** for
original software/code so GitHub recognizes it cleanly; directory-level
`LICENSE` files govern hardware plans, docs, and photos):

- **Original source code (`software/`, original HTML/CSS/JS in `website/`):**
  [MIT License](LICENSES/MIT.txt)
- **Hardware designs & plans (`hardware/plans/`):**
  [CERN-OHL-S-2.0](LICENSES/CERN-OHL-S-2.0.txt)
- **Original documentation & build photos (`docs/`, `media/images/`, `website/assets/images/`, `README.md`, community docs):**
  [CC BY 4.0](LICENSES/CC-BY-4.0.txt)
- **Third-party assets & libraries (Three.js, Google Fonts, embedded STL mesh
  in `website/index.html`):** excluded — see
  [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

---

## Credits & Acknowledgements

- **Creator:** Mohit (Nirav Kumar) — GitHub: [@niravkum47-dot](https://github.com/niravkum47-dot)
- **Open-source libraries & tools:** Arduino ESP8266 Core, Three.js (`r128`),
  Google Fonts, and the open-hardware / RC aeromodelling community.
- **Third-party notices:** See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
