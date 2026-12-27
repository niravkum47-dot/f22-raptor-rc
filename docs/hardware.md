# Hardware Documentation

## Airframe Plans

The 9-page tiled foam-board cutting plan PDF created for this build is stored
at:

- [`hardware/plans/DIY-F22-RC-Airplane-Technical-IND.pdf`](../hardware/plans/DIY-F22-RC-Airplane-Technical-IND.pdf)

The PDF contains tiled cutting outlines, fold lines (dashed), bevel/cut guides
(including a `200%` bevel callout on page 2), and component tabs.

## Confirmed Physical Build Features (from Real Photos)

Photographs in [`media/images/`](../media/images/) confirm:

- Foam-board delta airframe with tape-covered white, green, and black livery
  and black wing stripes.
- Mid-fuselage pusher-propeller cutout housing an **`A2212/6T 2200KV`**
  brushless motor and red **3-blade** propeller.
- Two externally mounted blue micro elevon servos (left and right fuselage
  sides) driving rear control surfaces via pushrods.
- Hinged/taped underside fuselage access bay containing a green solderable
  perfboard carrier, blue **`GY-521`** (`MPU-6050`) breakout, and yellow
  **`XT60`** battery connector.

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
