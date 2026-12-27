# Development Log

## August 2025 – March 2026: Airframe & Electronics Build

Activities completed during the primary build period (detailed dated bench logs
and photographs are not yet uploaded to this repository):

- Designed and assembled the DIY F-22 Raptor RC foam-board airframe from tiled
  cutting plans (`hardware/plans/DIY-F22-RC-Airplane-Technical-IND.pdf`).
- Integrated the RC control system, ESP8266 microcontroller, MPU-6050 IMU,
  elevon servos, ESC, brushless motor, and propeller.
- Developed and experimented with `F22_NX4_EVO.ino` (elevon mixing,
  complementary filter, P-only angle-hold stabilization, EEPROM settings, and
  onboard Wi-Fi Web UI).
- Conducted hardware testing and troubleshooting.

## December 2026: Public Repository & GitHub Pages Preparation

- Audited local project files; excluded unrelated files, ownership verification
  tokens, and the internal presentation PDF marked confidential.
- Reorganized firmware into an Arduino-compatible sketch folder
  (`software/esp8266/F22_NX4_EVO/F22_NX4_EVO.ino`).
- Updated `website/index.html` embedded 3D STL preview model to `F22Raptor.stl`
  (Blender 4.0.2 export), corrected orientation to Three.js coordinates, aligned
  twin exhaust particles, lowered the runway plane to meet the landing gear, and
  added metadata, favicon, accessibility labels, and responsive CSS rules.
- Added multi-license files (`CERN-OHL-S-2.0`, `MIT`, `CC BY 4.0`),
  `THIRD_PARTY_NOTICES.md`, community documentation, issue templates, and the
  GitHub Actions Pages workflow.

## Upcoming

- Upload build photographs, electronics testing clips/thumbnails, and circuit
  diagrams.
- Record verified physical specs (dimensions, weight, motor/ESC/battery/servo
  part numbers) in `hardware/components.md`.
- Publish the **real flight demonstration** (coming soon).
