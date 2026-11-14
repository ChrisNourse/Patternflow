Author: Chris Nourse (ChrisNourse), https://github.com/ChrisNourse
License: CC-BY-SA-4.0
Based on: original design; horizontal layout after mbchars-horizontal-desktop-printed
Fits: Adafruit MatrixPortal S3 (5778) + Adafruit I2C Quad Rotary Encoder breakout (5752) + Sanwa OBSF-30; 320 × 160 mm 64×32 P5 HUB75 panel
Material: PLA or PETG; Elegoo Neptune 4 Max; 0.4 mm nozzle; 0.20 mm layers; 4 walls; no supports on any part
Verified: not yet built — CAD only (SolidCraft 0.41.0). Print `fit_coupon` first.

# Arcade horizontal enclosure (MatrixPortal S3 variant)

A horizontal Patternflow for the MatrixPortal S3 hardware swap: the panel lies the long way across in a single-piece frame, and a control tower on the right carries the four NeoRotary knobs on its front face and a **Sanwa OBSF-30 arcade button on its top deck**. The button is the randomizer (firmware: `PF_RANDOM_BTN_PIN`, branch `matrixportal-s3-v2`).

Firmware for this hardware: [`firmware/patternflow/src/boards/README.md`](../../../../firmware/patternflow/src/boards/README.md).

## Why the button is on top

People will slam it. A button on the front face is pushed horizontally ~10 cm above the desk, so every hit tips or slides the whole unit backwards. On the top deck the force points straight down the tower walls into the desk, and the button axis sits inside the tower footprint — no tipping moment at all.

The load path is designed for that:

1. **Bezel → 3 mm land.** The OBSF-30 snaps into a Ø30.2 mm hole in a 3.0 mm land (snap-ins accept ~2–4 mm panels). The 4 mm deck is counterbored to 3 mm only inside Ø40.
2. **Land → load sleeve.** A Ø46/Ø40 sleeve hangs 30 mm under the deck, so the land spans only 5 mm from the hole to the sleeve. Hand estimate at a 300 N slam: ~6 MPa in the land. Without the sleeve the open 60 × 74 mm deck would see ~14 MPa and visibly flex.
3. **Sleeve → walls.** Four ribs tie the sleeve to all four tower walls.
4. **Walls → desk.** The walls are in compression through to the base plate. The base plate's bumpers sit directly under the full-height corner bosses.

The tower prints **deck-down**. The deck-to-wall junction is then continuous material laid down first, the sleeve and ribs grow straight up from it, and the slam compresses the stacked layers instead of peeling them.

The panel frame prints as **one piece, face down** (346 × 186 mm fits the Neptune 4 Max's 420 × 420 mm bed). There are no seams across the display and no joint bars.

## Parts

All STLs in `stl/` are already in print orientation (flat face at Z = 0). None need supports. The largest bridges are the 24 mm cable slot in the frame wall and the Ø10 mm bumper recesses.

| Part | Qty | Prints | Solid volume |
|---|---:|---|---:|
| [`fit_coupon`](stl/fit_coupon.stl) | 1 | deck face down — **print this first** | 20 cm³ |
| [`display_frame`](stl/display_frame.stl) | 1 | front face down | 185 cm³ |
| [`rear_cover`](stl/rear_cover.stl) | 1 | outer face down | 186 cm³ |
| [`control_tower`](stl/control_tower.stl) | 1 | deck down | 236 cm³ |
| [`tower_base`](stl/tower_base.stl) | 1 | desk face down | 16 cm³ |
| [`left_foot`](stl/left_foot.stl) | 1 | desk face down | 48 cm³ |
| [`panel_clip`](stl/panel_clip.stl) | 6 | flat | 0.3 cm³ |
| [`knob`](stl/knob.stl) | 4 | top face down; **translucent** filament so the NeoPixels glow through the 1.2 mm top | 2.6 cm³ |

Native SolidCraft sources are in `source/`, one file per part, linked into `source/assembly.sc`. The assembly holds reference envelopes for the panel, the OBSF-30 and the 5752 PCB. Its saved view is the front three-quarter.

## Hardware

| Item | Qty | Notes |
|---|---:|---|
| Adafruit MatrixPortal S3 (5778) | 1 | plugs straight onto the panel's HUB75 input |
| 64×32 P5 HUB75 panel, 320 × 160 mm | 1 | retained by clips, not by its own screw pattern |
| Adafruit I2C Quad Rotary Encoder breakout (5752) | 1 | four encoders in one row at 19.05 mm |
| PEC11-pinout encoders with switch, 6 mm D shaft, M7 bushing | 4 | clear/translucent shafts if you want to see the NeoPixels; metal shafts block them |
| STEMMA QT cable, 200–300 mm | 1 | breakout → MatrixPortal |
| Sanwa OBSF-30 | 1 | microswitch to MatrixPortal **A0** and **GND** (default `PF_RANDOM_BTN_PIN`) |
| M3 × 5 × 5 mm heat-set insert (4.5 mm printed pilot) | 22 | frame 14 (cover 6, clips 6, foot 2); tower 8 (joint 4, base 4) |
| M3 × 16 countersunk | 4 | frame → tower joint, driven from inside the frame |
| M3 × 8 countersunk | 10 | rear cover 6, tower base 4 |
| M3 × 8 button or pan head | 6 | panel clips |
| M3 × 8 socket head | 2 | left foot, from below |
| M2.5 × 6 screw | 4 | 5752 breakout onto the standoffs (2.2 mm self-tap bores) |
| Self-adhesive bumper, Ø10 mm | 6 | 4 under the tower (over the screw heads), 2 under the foot |
| 5 V USB-C supply | 1 | sized for your panel's brightness (MatrixPortal USB-C powers the panel) |

## Assembly

1. **Fit coupon.** Print `fit_coupon` and check four things:
   - The OBSF-30 snaps in and holds.
   - An encoder's nut and washer engage fully on the 2.5 mm wall.
   - The 5752 board screws onto the standoffs with every encoder shoulder touching the wall.
   - An insert presses in cleanly.

   If any fit is off, change the matching parameter (see *Editing*) before printing the big parts.
2. **Inserts.** Install the inserts in the frame (cover bosses, clip pads, foot block) and in the tower (the four joint bosses, from the outside left face, and the four bottom bosses).
3. **Encoders.** From inside the tower, push the encoder bushings through the front wall. Fit the washers and nuts outside, then screw the board to the standoffs with 4 × M2.5. Fit the knobs; they stop 0.3 mm short of the shaft tips.
4. **Button.** Snap the OBSF-30 into the deck. Run its two wires down the tower.
5. **Frame to tower, panel out.**
   - Key the tower's tongue into the frame's right-wall slot. It takes shear, so the screws only clamp.
   - From inside the empty frame, drive 4 × M3 × 16 countersunk screws through the joint ribs into the tower inserts. The heads sit flush beside the panel edge.
   - Do this **before** the panel goes in; afterwards the heads are unreachable.
6. **Wiring.** Feed the STEMMA QT cable and the button wires through the tongue's cable hole into the frame.
7. **Panel.**
   - Drop the panel in from the rear and fit the six clips. To release the panel later, loosen a clip and swivel it 90°: it is narrower than its offset, so it clears the panel.
   - Plug the MatrixPortal onto the HUB75 input.
   - Connect the QT cable, the button wires (A0/GND) and the panel power.
8. **Rear cover.** Fit with 6 × M3 × 8 countersunk screws. The USB-C cable exits through the edge notch. The screw pattern is symmetric, so the cover can be turned 180° to put the notch at whichever corner is nearer your MatrixPortal's USB port. The vent rows sit top and bottom for chimney airflow.
9. **Feet.**
   - Left foot: 2 × M3 × 8 socket head from below.
   - Tower base: 4 × M3 × 8 countersunk.
   - Stick the bumpers over the base screw heads.

## Editing

Driving values are named parameters in each part. Values shared between files must be changed in **both**.

| Change | Part · parameter | Also change |
|---|---|---|
| Panel size / depth | `display_frame` · `panel_w`, `panel_h`, `panel_t` (LED face → back rim where the clips bear; **assumed 15 mm — measure**) | `rear_cover` · `frame_outer_*` if the margin changes |
| Bezel overlap onto the LEDs | `display_frame` · `lip_overlap` (0.75 mm per side) | — |
| OBSF-30 hole / land | `control_tower` · `button_hole_d`, `button_land_t` | `fit_coupon` |
| Encoder standoff length | `control_tower` · `enc_body_h` (PCB → bushing shoulder; **assumed 6.5 mm — measure**) | `fit_coupon` |
| Knob row height | `control_tower` · `panel_center_h` (row centred on the panel) | — |
| Joint screw positions | `display_frame` and `control_tower` · `joint_y_upper`, `joint_y_lower`, `joint_z_front`, `joint_z_rear` | both files |
| Frame lift / deck flush | `left_foot` · `foot_h` | `control_tower` · `deck_h` = `foot_h` + `frame_outer_h` |

The engineering record (contract, obligations, evidence) is in [`cad-review.md`](cad-review.md).

## Not yet verified

- **Physical fit.** Snap-in land, encoder wall/nut engagement and insert pilots — that is what `fit_coupon` is for.
- **Component dimensions.** `panel_t` (15 mm) and the MatrixPortal stack (≤ 20 mm behind the panel) are assumed. The frame has 40 mm of depth.
- **Strength.** The slam estimate above is a hand calculation, not a test.
- **Small overhangs.** The tower's joint-insert bosses are 5 mm horizontal cylinders. Their undersides are small overhangs that should print without supports, but that is not yet confirmed.
- **Never built.** Per the remix rules, this folder needs a build and a photo before it goes upstream as a pull request.
