Author: Chris Nourse (ChrisNourse), https://github.com/ChrisNourse
License: CC-BY-SA-4.0
Based on: original design; horizontal layout after mbchars-horizontal-desktop-printed
Fits: Adafruit MatrixPortal S3 (5778) + Adafruit I2C Quad Rotary Encoder breakout (5752) + Sanwa OBSF-30; 64×32 P5 HUB75 panel, 319.7 × 159.7 mm, with six M3 sockets on a 304 × 140 mm pattern
Material: PLA or PETG; Elegoo Neptune 4 Max; 0.4 mm nozzle; 0.20 mm layers; 4 walls; no supports on any part
Verified: not yet built — CAD only (SolidCraft 0.41.0). Print `fit_coupon` first.

# Arcade horizontal enclosure (MatrixPortal S3 variant)

![Front three-quarter render of the assembled unit: the LED panel in a one-piece frame, a control tower on the right with four knobs on its face and a red arcade button on top](images/hero.png)

A horizontal Patternflow for the MatrixPortal S3 hardware swap. The panel sits in a one-piece frame. A control tower on the right carries the four NeoRotary knobs on its front face and a **Sanwa OBSF-30 arcade button on its top deck**, which is the randomizer (firmware: `PF_RANDOM_BTN_PIN`, branch `matrixportal-s3-v2`).

The pattern on the display in these renders is illustrative, and the boards, panel and fasteners are simplified models.

- **Step-by-step build and service guide:** [`ASSEMBLY.md`](ASSEMBLY.md)
- **Engineering record:** [`cad-review.md`](cad-review.md)
- **Firmware for this hardware:** [`firmware/patternflow/src/boards/README.md`](../../../../firmware/patternflow/src/boards/README.md)

## What is in the box

![Exploded view from the front: LED panel, frame, MatrixPortal, tower, knobs, encoder board, button, covers, foot and every fastener](images/exploded-front.png)

![Exploded view from the rear showing the six panel screws, the service window, the tower's rear cover and the foot](images/exploded-rear.png)

Five printed parts (plus four knobs and a test coupon), 16 screws and 10 heat-set inserts.

### Printed parts

All STLs in `stl/` are already in print orientation. None need supports.

| Part | Qty | Prints | Size (mm) | Solid volume |
|---|---:|---|---|---:|
| [`fit_coupon`](stl/fit_coupon.stl) | 1 | deck face down — **print this first** | 50 × 140 × 14 | 24 cm³ |
| [`display_frame`](stl/display_frame.stl) | 1 | rear face down | 327 × 167 × 37 | 265 cm³ |
| [`control_tower`](stl/control_tower.stl) | 1 | deck (top) down | 73 × 77 × 182 | 193 cm³ |
| [`tower_rear_cover`](stl/tower_rear_cover.stl) | 1 | outer face down | 70 × 182 × 3 | 38 cm³ |
| [`left_foot`](stl/left_foot.stl) | 1 | desk face down | 30 × 110 × 15 | 48 cm³ |
| [`knob`](stl/knob.stl) | 4 | top face down; **translucent** filament so the NeoPixels glow through the 1.2 mm top | Ø16 × 16 | 2.6 cm³ |

### Purchased parts

| Item | Qty | Notes |
|---|---:|---|
| 64×32 P5 HUB75 panel, 319.7 × 159.7 × 13 mm | 1 | must have the six M3 sockets on the back (x = 0, ±152; y = ±70 from centre) |
| Adafruit MatrixPortal S3 (5778) | 1 | plugs onto the panel's HUB75 input |
| Adafruit I2C Quad Rotary Encoder breakout (5752) | 1 | four encoders in one row at 19.05 mm |
| PEC11-pinout encoders with switch, 6 mm D shaft, M7 bushing, with nut and washer | 4 | clear shafts if you want to see the NeoPixels |
| STEMMA QT cable, 200–300 mm | 1 | encoder board → MatrixPortal |
| Sanwa OBSF-30 | 1 | to MatrixPortal **A0** and **GND** |
| Two-wire lead with quick-disconnects for the button's switch tabs | 1 | add an inline 2-pin connector so the tower can be unplugged |
| USB-C cable and 5 V supply | 1 | sized for your panel's brightness |

### Fasteners

| Item | Qty | Where |
|---|---:|---|
| M3 × 10 socket head | 6 | panel, from the rear into the panel's own sockets |
| M3 × 8 socket head | 6 | frame-to-tower joint (4), foot (2) |
| M3 × 8 countersunk | 4 | tower rear cover |
| M3 × 5 × 5 mm heat-set insert (4.5 mm printed pilot) | 10 | frame: joint 4, foot 2; tower: rear cover 4 |
| Self-adhesive bumper, Ø10 mm | 6 | 4 under the tower, 2 under the foot |

Tools: a 2.5 mm hex driver with a shaft of 75 mm or more, a 2 mm hex key, a soldering iron for the inserts, and a nut driver for the encoder nuts.

## How it goes together

**The panel is bolted through the frame into its own sockets.** The frame is a tray: the panel drops in from the front and rests on six bosses, and six screws go in from the back. There are no clips and no separate back cover.

**Everything in the tower comes out through its rear cover.** Four screws open the whole back of the tower. The encoder board, the button and its switch, the wiring and the joint screws are all behind it.

**The tower joint is driven from outside.** Four holes in the tower's outer wall line up with the four joint screws, so a long hex driver goes straight through. A tongue on the tower keys into the frame's cable slot and takes the shear.

**A window behind the MatrixPortal stays open.** RESET, BOOT and the cable sockets are reachable from the back without removing anything.

![Rear view with the tower cover removed: the button body under the deck, the encoder board on the front wall, the joint screws, the open service window showing the MatrixPortal, and the six panel screws](images/service-access.png)

| To reach | Remove |
|---|---|
| MatrixPortal RESET / BOOT, cables | nothing |
| Button, its microswitch, encoder board, tower wiring | tower rear cover (4 screws) |
| LED panel or MatrixPortal | tower rear cover (to pull the USB-C plug), then 6 panel screws |
| Tower off the frame | tower rear cover, unplug the cables, 4 joint screws |

The cable route is USB-C in through the notch at the bottom of the tower's rear cover, up the tower, and through the slot straight into the MatrixPortal.

![Rear three-quarter render of the closed unit](images/rear.png)

## Why the button is on top

People will slam it. A button on the front face is pushed horizontally about 10 cm above the desk, so every hit tips or slides the unit backwards. On the top deck the force goes straight down the tower walls into the desk, and the button axis sits inside the tower's footprint.

- The deck is 6 mm thick. The button snaps into a Ø30.2 mm hole in a 3 mm land; a Ø40 mm counterbore underneath leaves room to press the latches.
- The tower prints deck-down, so the deck and its junction with the walls are continuous layers and a slam compresses the stacked walls.
- Four full-height corner posts carry the load to the bumpers.
- Hand estimate for a 300 N slam: about 8.5 MPa in the land and about 0.1 mm of deck deflection. This has not been tested.

## Measure before you print the big parts

These are assumptions the model depends on. Each has a named parameter.

| Check | Assumed | If it differs |
|---|---|---|
| Which end of your panel has the HUB75 **input**, and where the MatrixPortal's USB-C port ends up | input at the tower end; port about 4 mm inside the panel edge, 25–28 mm behind the front rim | the six sockets are symmetric, so the panel can go in either way up; otherwise run the USB-C cable out of the service window |
| Panel depth, socket face to LED face | 13 mm (maker drawing) | `display_frame` · `panel_t` |
| Depth of the panel's M3 sockets | at least 4 mm | use M3 × 8 if they are shallower |
| OBSF-30 snap thickness | 3 mm land | `control_tower` · `button_land_t` (test on the coupon) |
| Encoder bushing and nut on a 2.5 mm wall | PEC11-style, M7 | `control_tower` · `enc_wall_t`, `enc_hole_d` (test on the coupon) |
| Encoders with an anti-rotation tab | none | file the tab off or drill a relief |

## Editing

Sources are native SolidCraft files in `source/`, one per part, linked into `source/assembly.sc`. The assembly also holds the hardware models (`source/hardware/`) and a saved exploded view, "Exploded - assembly order".

Values shared between files must be changed in **both**.

| Change | Part · parameter | Also change |
|---|---|---|
| Panel size, depth, socket pattern | `display_frame` · `panel_w`, `panel_h`, `panel_t`, `mount_dx`, `mount_dy` | `control_tower` · `deck_h`, `panel_center_h` if the height changes |
| Room behind the panel | `display_frame` · `standoff_h` | — |
| Service window | `display_frame` · `window_x0`, `window_x1`, `window_h` | — |
| Button hole / land | `control_tower` · `button_hole_d`, `button_land_t`, `button_cb_d` | `fit_coupon` |
| Knob row height | `control_tower` · `panel_center_h` | — |
| Joint screws and cable slot | `display_frame` and `control_tower` · `joint_y_*`, `joint_z_*`, `cable_slot_*` | both files |
| Frame lift | `left_foot` · `foot_h` | `control_tower` · `deck_h` = `foot_h` + frame height |

One edit does not follow its parameters: the chamfer under the tower's locating tongue is picked by position. If you move the cable slot, re-pick that edge.

## Not yet verified

- **Never built.** Fits, print quality and strength are unproven; the remix rules need a build and a photo before this goes upstream.
- **MatrixPortal position.** The cable slot and service window are placed for the assumed position above.
- **No bezel.** The panel is not overlapped at the front; a 0.5 mm gap shows around it, and the LED face sits 1 mm below the rim.
- **Open service window.** The MatrixPortal is exposed at the back. A hatch is not designed.
