# Contributing to F-22 Raptor RC Aircraft

Thank you for your interest in this DIY RC aircraft and ESP8266 flight
controller project!

## Ways to Contribute

- **Bug reports:** Report firmware bugs, wiring ambiguities, or simulator
  issues using the bug report issue template.
- **Documentation improvements:** Clarify build steps, pinouts, safety notes,
  or control math explanations.
- **Firmware enhancements:** Improvements such as non-blocking RC pulse
  reading (interrupts), failsafe handling, PID tuning via Web UI, or WPA2
  configuration for the Wi-Fi AP.
- **Simulator fixes:** Accessibility, responsive layout, physics accuracy, or
  licensing-clean 3D assets.

## Safety First

Any firmware change affecting servo direction, elevon mixing, loop timing,
failsafe behavior, or ESC throttle handling **must** note bench-testing
procedures with the propeller **removed**.

## Pull Request Workflow

1. Fork this repository (`https://github.com/niravkum47-dot/f22-raptor-rc`).
2. Create a feature branch from `main` (e.g. `fix/rc-failsafe`).
3. Keep changes focused and well-documented. Do not commit secrets, Wi-Fi
   passwords, personal data, large raw videos, or third-party copyrighted
   assets without permission/attribution.
4. Explain how you tested the change (e.g. Arduino board target and bench test
   with propeller removed, or browser tested for `website/` changes).
5. Open a pull request against `main`.

## Licensing of Contributions

By submitting a contribution, you agree that it is licensed under the same
license as the directory you modify (see [LICENSING.md](LICENSING.md)):

- `hardware/plans/` and original hardware docs: **CERN-OHL-S-2.0**
- `software/` and original code in `website/`: **MIT License**
- `docs/` and Markdown documentation: **CC BY 4.0**
