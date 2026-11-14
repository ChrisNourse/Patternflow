Author: Chris Nourse (ChrisNourse), https://github.com/ChrisNourse
License: CC-BY-SA-4.0
Based on: original design; horizontal layout after mbchars-horizontal-desktop-printed
Fits: Adafruit MatrixPortal S3 (5778) + Adafruit I2C Quad Rotary Encoder breakout (5752) + Sanwa OBSF-30; 64×32 P5 HUB75 panel, 319.7 × 159.7 mm, with six M3 sockets on a 304 × 140 mm pattern
Material: PLA or PETG; Elegoo Neptune 4 Max; 0.4 mm nozzle; 0.20 mm layers; 4 walls; no supports on any part
Verified: not yet built — CAD only (SolidCraft 0.41.0). Print `fit_coupon` first.

# Arcade horizontal enclosure (MatrixPortal S3 variant)

![Front three-quarter render: the LED panel in a one-piece frame, a control tower on the right with four knobs on its face and a red arcade button on top](images/hero.jpg)

A horizontal Patternflow for the MatrixPortal S3 hardware swap. The panel sits in a one-piece frame. A control tower on the right carries the four NeoRotary knobs on its front face and a **Sanwa OBSF-30 arcade button on its top deck**, which is the randomizer. Power comes in through a panel-mount USB-C socket on the back of the tower.

Nothing here has been printed or built yet. The pattern on the display is illustrative, and the boards, panel and button are simplified models.

- Engineering record: [`cad-review.md`](cad-review.md)
- Firmware for this hardware: [`firmware/patternflow/src/boards/README.md`](../../../../firmware/patternflow/src/boards/README.md)

![Rear three-quarter render: flush service cover on the tower with the USB-C socket near the bottom, six panel screws and the open service window in the frame](images/rear.jpg)

## Contents

1. [Parts](#1-parts)
2. [Wiring and firmware](#2-wiring-and-firmware)
3. [Printing](#3-printing)
4. [Fasteners](#4-fasteners)
5. [Assembly](#5-assembly)
6. [Service](#6-service)
7. [Design notes](#7-design-notes)
8. [Measure before you print the big parts](#8-measure-before-you-print-the-big-parts)
9. [Editing](#9-editing)
10. [Not yet verified](#10-not-yet-verified)

## 1. Parts

![Exploded view from the front, with numbered callouts](images/exploded-front.jpg)

![Exploded view from the rear, with numbered callouts](images/exploded-rear.jpg)

| # | Item | Qty | Notes |
|---:|---|---:|---|
| 1 | [`display_frame`](stl/display_frame.stl) | 1 | printed, 327 × 167 × 37 mm, 265 cm³ |
| 2 | 64×32 P5 HUB75 panel, 319.7 × 159.7 × 13 mm | 1 | must have six M3 sockets on the back (x = 0, ±152; y = ±70 from centre) |
| 3 | Adafruit MatrixPortal S3 (5778) | 1 | plugs onto the panel's HUB75 input |
| 4 | [`control_tower`](stl/control_tower.stl) | 1 | printed, 73 × 80 × 182 mm, 214 cm³ |
| 5 | [`tower_rear_cover`](stl/tower_rear_cover.stl) | 1 | printed, 59 × 176 × 3 mm, 31 cm³; sits flush in a recess |
| 6 | [`left_foot`](stl/left_foot.stl) | 1 | printed, 30 × 110 × 15 mm, 48 cm³ |
| 7 | [`knob`](stl/knob.stl) | 4 | printed, Ø16 × 16 mm; **translucent** filament so the NeoPixels glow through the 1.2 mm top |
| 8 | Adafruit I2C Quad Rotary Encoder breakout (5752) with four PEC11-pinout encoders | 1 | 6 mm D shafts, M7 bushings; clear shafts if you want to see the NeoPixels |
| 9 | Sanwa OBSF-30 | 1 | snap-in |
| 10 | Encoder nut and washer (supplied with the encoders) | 4 | |
| 11 | Flanged panel-mount USB-C extension | 1 | 37 mm flange, two M3 nuts 28 mm apart, 8.3 mm thick, USB-C plug on the other end; about 300 mm long |
| 12 | M3 × 10 socket head, stainless | 6 | panel |
| 13 | M3 × 8 socket head, stainless | 6 | tower joint (4), foot (2) |
| 14 | M3 × 8 countersunk, stainless | 6 | tower rear cover (4), USB-C socket (2) |
| 15 | M3 × 5 × 5 mm heat-set insert | 10 | frame: joint 4, foot 2; tower: rear cover 4 |
| 16 | Self-adhesive bumper, Ø10 mm | 6 | tower 4, foot 2 |
| — | [`fit_coupon`](stl/fit_coupon.stl) | 1 | printed test piece, 24 cm³ |
| — | STEMMA QT cable, 200–300 mm | 1 | encoder board → MatrixPortal |
| — | Two-wire button lead | 1 | quick-disconnects for the switch tabs at one end; add an inline 2-pin connector so the tower can be unplugged |
| — | USB-C cable and 5 V supply | 1 | sized for your panel's brightness |

Tools: 2.5 mm hex driver with a shaft of 75 mm or more, 2 mm hex key, soldering iron for the inserts, nut driver for the encoder nuts.

## 2. Wiring and firmware

The firmware on branch `matrixportal-s3-v2` already supports this hardware (`pio run -e matrixportal_s3`). It has not been run on a board yet.

| Connection | From | To |
|---|---|---|
| Randomizer button | OBSF-30 switch **NO** tab | MatrixPortal **A0** (GPIO12) |
| | OBSF-30 switch **COM** tab | MatrixPortal **GND** |
| Encoders and their LEDs | 5752 breakout STEMMA QT | MatrixPortal STEMMA QT (I2C, address 0x49) |
| Power | panel-mount USB-C socket | MatrixPortal USB-C |
| Panel | MatrixPortal | HUB75 input and the panel's power leads |

- The button pin uses the internal pull-up, so the switch needs no resistor.
- Short press: a random pattern and random values on all four knobs. Hold 0.7 s: new knob values only.
- To use a different pin, set `PF_RANDOM_BTN_PIN` in `features/overrides.h`; `-1` removes the feature.

## 3. Printing

Every STL is in print orientation. No part needs supports.

| Part | Face on the bed | Why this way up | Things to watch |
|---|---|---|---|
| `fit_coupon` | deck face | same orientation as the tower's deck and front wall | print it first |
| `display_frame` | rear wall | bosses, ribs and walls grow straight up | 327 × 167 mm footprint; each screw counterbore has a 0.2 mm bridge layer the screw pushes through; one 24 mm bridge over the cable slot |
| `control_tower` | deck (top) | deck and walls are continuous layers, so a slam compresses the walls | 182 mm tall on a 70 × 80 mm base; small horizontal holes (Ø3.4–7.5 mm) |
| `tower_rear_cover` | outer face | countersinks open onto the bed | flat plate |
| `left_foot` | desk face | counterbores open onto the bed | 0.2 mm bridge layers in the two counterbores |
| `knob` | top face | thin top skin prints flat | translucent filament |

Settings assumed: 0.4 mm nozzle, 0.20 mm layers, 4 walls, 15–20 % infill.

**Check the coupon before the big parts:** the OBSF-30 snaps in and holds on the 3 mm land; an encoder nut and washer engage fully on the 2.5 mm wall; an insert presses in cleanly.

## 4. Fasteners

| Joint | Qty | Fastener | Threads into | Driven from | Tool |
|---|---:|---|---|---|---|
| Panel to frame | 6 | M3 × 10 socket head (12) | the panel's own M3 sockets | the rear of the frame, in 17 mm deep counterbores | 2.5 mm hex |
| Tower to frame | 4 | M3 × 8 socket head (13) | inserts in the frame's tower-side wall | outside the tower, through four Ø6.5 mm holes in its outer wall | 2.5 mm hex, shaft ≥ 75 mm |
| Foot to frame | 2 | M3 × 8 socket head (13) | inserts in the frame's bottom wall | below | 2.5 mm hex |
| Tower rear cover | 4 | M3 × 8 countersunk (14) | inserts in the tower's rear posts | the rear | 2 mm hex |
| USB-C socket to cover | 2 | M3 × 8 countersunk (14) | the socket's own M3 nuts | the outside of the cover | 2 mm hex |
| Encoder board | 4 | encoder nuts and washers (10) | the encoder bushings | the front | nut driver |
| Button | — | snap-in | the 3 mm deck land | the top | — |
| Knobs | 4 | push fit | the D shafts | the front | — |

## 5. Assembly

1. **Inserts.** Frame: four into the tower-side outer face, two into the bottom wall at the left end. Tower: four into the rear faces of the rear corner posts. All ten pilots are open to the outside.
2. **USB-C socket.** Hold the socket against the inside of the tower's rear cover with its cable pointing up, and fix it with 2 × M3 × 8 countersunk from the outside.
3. **Encoder board.** Pass the board in through the open rear of the tower. Push the four bushings through the front wall, then fit the washers and nuts from the front. Plug in the QT cable.
4. **Button.** Feed the two leads down through the deck hole, connect them to the switch tabs, and snap the OBSF-30 into the deck.
5. **Knobs.** Push them onto the shafts.
6. **Foot.** Screw it under the left end of the frame with 2 × M3 × 8 from below.
7. **Tower to frame.** Key the tower's tongue into the slot in the frame's right-hand wall. Put each M3 × 8 on the tip of the hex driver and pass it through an access hole in the tower's outer wall into the frame insert. Four screws.
8. **Cables.** Feed them from the tower through the tongue into the frame: QT cable first, then the button leads, then the USB-C plug. The opening is 19.6 × 11.6 mm.
9. **Panel.** Plug the MatrixPortal onto the panel and connect the panel's power leads. Lower the panel into the frame from the front onto the six bosses. Drive 6 × M3 × 10 from the rear; the first turn breaks the printed bridge in each counterbore. Tighten until snug.
10. **Connect.** Through the service window: QT cable, button leads to A0 and GND. Push the USB-C plug into the MatrixPortal from the tower side.
11. **Close.** Fit the tower's rear cover with 4 × M3 × 8 countersunk and stick on the six bumpers.

## 6. Service

![Rear view with the tower cover off: the button body under the deck, the encoder board on the front wall, the joint screws, and the service window showing the MatrixPortal](images/service-access.jpg)

| Job | Steps | Fasteners undone |
|---|---|---:|
| Press RESET or BOOT, re-seat a cable on the MatrixPortal | reach through the service window | 0 |
| Replace a knob | pull it off | 0 |
| Replace the button or its microswitch | tower cover off; pull the two leads; press the two latches under the deck and push the button up | 4 |
| Replace the encoder board | tower cover and knobs off; unplug the QT cable; undo the four nuts; take the board out of the rear | 4 + 4 nuts |
| Replace the USB-C socket | tower cover off; two screws; unplug it from the MatrixPortal | 6 |
| Replace the MatrixPortal or the panel | tower cover off and pull the USB-C plug back into the tower; unplug the QT cable and button leads through the window; six panel screws; lift the panel out of the front | 10 |
| Take the tower off | tower cover off; pull the cables back through the slot; four joint screws through the access holes | 8 |

- The tower cover comes away with the USB-C socket on its lead, so leave some slack in that cable.
- The Ø40 mm counterbore under the deck leaves about 5 mm around the button body. Turn the button so its latches face left and right and press them with a flat screwdriver from the rear opening.
- The tower's rear opening is 44 mm wide between the posts and the full height of the tower: room for tools and fingers, not a whole hand.

## 7. Design notes

**Button on top.** A button on the front face is pushed horizontally about 10 cm above the desk, so every hit tips or slides the unit backwards. On the top deck the force goes down the tower walls into the desk. The deck is 6 mm thick with a 3 mm land at the Ø30.2 mm hole. Hand estimate for a 300 N slam: about 8.5 MPa in the land and 0.1 mm of deck deflection. Not tested.

**Panel bolted through the frame.** The frame is a tray; the panel rests on six bosses and is screwed from the rear into its own sockets. There are no clips and no separate back cover.

**Corners and radii.**

| Where | Radius | Why that value |
|---|---|---|
| Frame and tower outer vertical corners | 4.4 mm | inner radius plus the 3.2 mm wall, so the wall is uniform round the corner |
| Frame pocket corners | 1.2 mm | the module's corners are square; with 0.5 mm clearance the limit is about 1.7 mm |
| Frame floor: walls, ribs and foot block to the rear wall | 1.0 mm | must stay under the pocket corner radius |
| Frame mount boss roots | 1.0 mm | the foot block was moved 12 mm so this and its own root radius both fit |
| Tower: deck-to-wall junction and post corners | 2.0 mm | |
| Tower rear cover | 1.5 mm corners, 0.8 mm outer chamfer | flush in a 3 mm recess with 0.2 mm clearance |

**Power.** The USB-C socket bolts to the inside of the tower's rear cover and shows through a 14 × 8 mm opening. Its lead runs up the tower and through the cable slot into the MatrixPortal.

## 8. Measure before you print the big parts

| Check | Assumed | If it differs |
|---|---|---|
| Which end of your panel has the HUB75 **input**, and where the MatrixPortal's USB-C port ends up | input at the tower end; port about 4 mm inside the panel edge, 25–28 mm behind the front rim | the six sockets are symmetric, so the panel can go in either way up; otherwise bring the USB-C lead in through the service window |
| Panel depth, socket face to LED face | 13 mm (maker drawing) | `display_frame` · `panel_t` |
| Depth of the panel's M3 sockets | at least 4 mm | use M3 × 8 if they are shallower |
| Your USB-C socket | 28 mm hole spacing, M3 nuts, flange under 37 × 11 mm, 8.3 mm thick, lead ≥ 250 mm with a USB-C plug | `tower_rear_cover` · `usb_pitch`, `usb_slot_w`, `usb_slot_h` |
| OBSF-30 snap thickness | 3 mm land | `control_tower` · `button_land_t` (coupon) |
| Encoder bushing and nut on a 2.5 mm wall | PEC11-style, M7 | `control_tower` · `enc_wall_t`, `enc_hole_d` (coupon) |
| Encoders with an anti-rotation tab | none | file the tab off or drill a relief |

## 9. Editing

Sources are native SolidCraft files in `source/`, one per part, linked into `source/assembly.sc`. Purchased parts are in `source/hardware/`; the screws come from SolidCraft's standard-parts library. Values shared between files must be changed in **both**.

| Change | Part · parameter | Also change |
|---|---|---|
| Panel size, depth, socket pattern | `display_frame` · `panel_w`, `panel_h`, `panel_t`, `mount_dx`, `mount_dy` | `control_tower` · `deck_h`, `panel_center_h` if the height changes |
| Room behind the panel | `display_frame` · `standoff_h` | — |
| Service window | `display_frame` · `window_x0`, `window_x1`, `window_h` | — |
| Corner radius | `display_frame` and `control_tower` · `corner_r` | both files |
| Button hole / land | `control_tower` · `button_hole_d`, `button_land_t`, `button_cb_d` | `fit_coupon` |
| Joint screws and cable slot | `display_frame` and `control_tower` · `joint_y_*`, `joint_z_*`, `cable_slot_*` | both files |
| Rear cover fit | `tower_rear_cover` · `cover_fit`; `control_tower` · `cover_t`, `rim_t`, `post_s` | both files |
| Frame lift | `left_foot` · `foot_h` | `control_tower` · `deck_h` = `foot_h` + frame height |

Several fillets and chamfers are picked by position and do not follow their parameters: the tongue chamfer, the tower's post radii, and the frame's rib and foot-block radii. After moving those features, re-pick the edges.

The renders are made in Blender from a glTF export of the assembly; the scripts are in `images/blender/`.

## 10. Not yet verified

- **Never built.** Fits, print quality and strength are unproven. The remix rules need a build and a photo before this goes upstream.
- **Firmware untested on hardware.**
- **MatrixPortal position.** The cable slot and service window are placed for the assumed position above.
- **USB-C socket.** Modelled from the vendor drawing you supplied (37 mm, 28 mm, 8.3 mm); the flange width and nut depth are estimates.
- **No bezel.** A 0.5 mm gap shows around the panel, and the LED face sits 1 mm below the rim.
- **Open service window.** The MatrixPortal is exposed at the back. A hatch is not designed.
