# Third-Party Notices & Ownership Clarifications

This repository does **not** claim ownership of third-party software, fonts,
trademarks, or unverified 3D geometry. Those items are explicitly excluded from
the MIT, CERN-OHL-S-2.0, and CC BY 4.0 licenses covering the author's original
work.

## 1. Embedded 3D Preview Mesh in `website/index.html` (`STL_B64`)

- **Asset:** Base64-encoded binary STL (`41,250` triangles, `2,062,584` bytes
  decoded, Blender 4.0.2 export header) embedded in `website/index.html` for
  the interactive Three.js simulator viewport.
- **Status:** **Third-party / ownership unverified.**
- **License:** **Not covered** by Mohit (Nirav Kumar)'s MIT, CERN-OHL-S-2.0, or
  CC BY 4.0 grants.
- **Source attribution:** Pending confirmation of the original creator, source
  URL, and redistribution license. The standalone `F22Raptor.stl` file is
  intentionally excluded from `hardware/models/`.
- **Action needed:** If you are the rights holder of this mesh and would like
  attribution updated or the mesh removed, please open an issue in this
  repository. Once an original or clearly permissively licensed model is ready,
  this embedded mesh will be updated or replaced.

## 2. Three.js & `STLLoader.js` (Loaded via CDN)

- **Components:**
  - `three.min.js` (`r128`) — `https://cdnjs.cloudflare.com/ajax/libs/three.js/r128/three.min.js`
  - `STLLoader.js` (`0.128.0`) — `https://cdn.jsdelivr.net/npm/three@0.128.0/examples/js/loaders/STLLoader.js`
- **Copyright:** Copyright © 2010–2021 Three.js authors
- **License:** MIT License (`https://github.com/mrdoob/three.js/blob/r128/LICENSE`)
- **Distribution:** Loaded dynamically from public CDNs; not vendored into this
  repository.

## 3. Google Fonts (Loaded via CDN)

- **Fonts:** `Rajdhani`, `Share Tech Mono`, `Exo 2`
- **URL:** `https://fonts.googleapis.com/css2?family=Rajdhani:wght@300;500;700&family=Share+Tech+Mono&family=Exo+2:wght@200;400;700&display=swap`
- **License:** Distributed via Google Fonts under their respective open font
  licenses (SIL Open Font License 1.1).

## 4. Arduino / ESP8266 Core Libraries (Build-Time Dependencies)

`software/esp8266/F22_NX4_EVO/F22_NX4_EVO.ino` includes standard libraries
supplied by the Arduino ESP8266 core (`Arduino.h`, `Wire.h`, `Servo.h`,
`ESP8266WiFi.h`, `ESP8266WebServer.h`, `EEPROM.h`), which are not copied into
this repository. See [software/libraries.md](software/libraries.md) for license
references (primarily LGPL-2.1).

## 5. Trademarks

"F-22 Raptor" and "Lockheed Martin" are trademarks of their respective owners.
This is an independent, non-commercial, hobbyist/educational DIY RC aircraft
project with no affiliation with or endorsement from Lockheed Martin or any
military organization.
