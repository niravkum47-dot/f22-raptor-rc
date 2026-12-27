# Hardware Documentation

## Airframe Plans

The 9-page tiled foam-board cutting plan PDF created for this build is stored
at:

- [`hardware/plans/DIY-F22-RC-Airplane-Technical-IND.pdf`](../hardware/plans/DIY-F22-RC-Airplane-Technical-IND.pdf)

The PDF contains tiled cutting outlines, fold lines (dashed), bevel/cut guides
(including a `200%` bevel callout on page 2), and component tabs.

## Unrecorded Physical Specifications

The following physical measurements are intentionally **not guessed** and will
be added once measured and verified from the completed airframe:

- Wingspan, length, and wing area (mm / cm²)
- Material type and thickness (e.g. foam board mm)
- All-up weight (AUW) with and without battery
- Center of gravity (CG) location
- Surface control throw angles

## Control Surface Setup

This airframe uses **elevons** (combined elevator + aileron surfaces driven by
two servos):

- **Pitch UP:** Both elevons trailing-edge DOWN (symmetric).
- **Roll RIGHT:** Left elevon DOWN, right elevon UP (differential).

Verify physical linkage direction and servo reversal flags (`revLeft`,
`revRight`) on the bench with the **propeller removed** before powering up for
any test. Note that fresh firmware EEPROM defaults `revRight = false`, while
the web simulator models a mechanically reversed right servo (`revRight = true`).

## 3D Model Note

A standalone `F22Raptor.stl` mesh used in the web simulator's embedded preview
is excluded from `hardware/models/` because its original ownership/license is
unverified. See [../THIRD_PARTY_NOTICES.md](../THIRD_PARTY_NOTICES.md).
