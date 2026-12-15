Author: Chris Nourse (ChrisNourse), https://github.com/ChrisNourse
License: CC-BY-SA-4.0
Based on: original design; horizontal layout after mbchars-horizontal-desktop-printed
Fits: Adafruit MatrixPortal S3 (5778) + Adafruit I2C Quad Rotary Encoder breakout (5752) + Sanwa OBSF-30; 64×32 P5 HUB75 panel, 319.7 × 159.7 mm, with six M3 sockets on a 304 × 140 mm pattern
Material: PLA or PETG; Elegoo Neptune 4 Max; 0.4 mm nozzle; 0.20 mm layers; 4 walls; no supports on any part
Verified: not yet built — CAD only (SolidCraft 0.63.0).

<p align="center">
  <img src="images/hero.jpg" alt="Front three-quarter render: an LED matrix in a one-piece frame, with a control tower on the right carrying four knobs and a red arcade button on top" width="860">
</p>

<h1 align="center">Patternflow Arcade</h1>

<p align="center">
  <b>A horizontal Patternflow you can slam.</b><br>
  One-piece frame · four knobs · a Sanwa arcade button that rerolls everything.
</p>

<p align="center">
  <img src="https://img.shields.io/badge/status-CAD%20only%2C%20not%20yet%20built-orange" alt="Status: CAD only, not yet built">
  <img src="https://img.shields.io/badge/license-CC%20BY--SA%204.0-blue" alt="License: CC BY-SA 4.0">
  <img src="https://img.shields.io/badge/printed%20parts-5-informational" alt="5 printed parts">
  <img src="https://img.shields.io/badge/supports-none-success" alt="No supports">
  <img src="https://img.shields.io/badge/board-MatrixPortal%20S3-8A2BE2" alt="Board: MatrixPortal S3">
  <img src="https://img.shields.io/badge/CAD-SolidCraft%200.63-lightgrey" alt="CAD: SolidCraft 0.63">
</p>

<p align="center">
  <a href="#-whats-in-the-box">Parts</a> ·
  <a href="#-wiring-and-firmware">Wiring</a> ·
  <a href="#%EF%B8%8F-print">Print</a> ·
  <a href="#-build">Build</a> ·
  <a href="#-service">Service</a> ·
  <a href="#-before-you-print-the-big-parts">Measure first</a> ·
  <a href="#%EF%B8%8F-editing-the-cad">Edit</a>
</p>

> [!WARNING]
> **The enclosure has not been printed or built yet.** The firmware has been flashed and run on a MatrixPortal S3 with the encoder breakout and the button. Check [the measurements below](#-before-you-print-the-big-parts) before committing filament to the big parts.

## ✨ At a glance

| 🧩 Printed parts | 🔩 Screws | 🟡 Heat-set inserts | 🏗️ Supports | 🔧 To reach the tower's insides | 🖥️ To pull the panel |
|:---:|:---:|:---:|:---:|:---:|:---:|
| **5** (8 pieces) | **16**, all M3 stainless | **8** | **none** | **4 screws** | **6 screws** |

<table>
  <tr>
    <td width="50%" valign="top">
      <img src="images/rear.jpg" alt="Rear three-quarter render: flush service cover on the tower with a USB-C socket near the bottom, six panel screws and an open service window in the frame">
    </td>
    <td width="50%" valign="top">
      <h3>Why it looks like this</h3>
      <ul>
        <li><b>Button on top.</b> A slam goes straight down the tower walls into the desk instead of tipping the unit backwards.</li>
        <li><b>Panel bolted by its own sockets.</b> It drops in from the front; six screws go in from the back. No clips, no separate back cover.</li>
        <li><b>Everything in the tower comes out the back.</b> One flush cover, four screws.</li>
        <li><b>No fasteners on the front or sides.</b> The tower joins the frame with two screws driven from the back.</li>
        <li><b>Real power inlet.</b> A panel-mount USB-C socket on the tower's rear cover.</li>
        <li><b>RESET and BOOT without tools.</b> An open window sits behind the MatrixPortal.</li>
      </ul>
    </td>
  </tr>
</table>

> [!NOTE]
> The pattern on the display is illustrative, and the boards, panel and button are simplified models.

## 📦 What's in the box

<p align="center">
  <img src="images/exploded-front.jpg" alt="Exploded view from the front with numbered callouts" width="900">
</p>
<p align="center">
  <img src="images/exploded-rear.jpg" alt="Exploded view from the rear with numbered callouts" width="900">
</p>

The numbers match the callouts above.

### Printed

| # | Part | Qty | Size (mm) | Volume |
|:---:|---|:---:|---|---:|
| 1 | [`display_frame`](stl/display_frame.stl) | 1 | 351 × 167 × 37 with the joint tabs | 265 cm³ |
| 4 | [`control_tower`](stl/control_tower.stl) | 1 | 73 × 80 × 182 | 234 cm³ |
| 5 | [`tower_rear_cover`](stl/tower_rear_cover.stl) | 1 | 59 × 176 × 3 | 31 cm³ |
| 6 | [`left_foot`](stl/left_foot.stl) | 1 | 30 × 110 × 15 | 48 cm³ |
| 7 | [`knob`](stl/knob.stl) | 4 | Ø16 × 16 | 2.6 cm³ |

### Electronics

| # | Part | Qty | Notes |
|:---:|---|:---:|---|
| 2 | 64×32 P5 HUB75 panel, 319.7 × 159.7 × 13 mm | 1 | needs six M3 sockets on the back: x = 0, ±152 and y = ±70 from centre |
| 3 | Adafruit MatrixPortal S3 ([5778](https://www.adafruit.com/product/5778)) | 1 | stuck across the panel's centre bar with the hook-and-loop pad; HUB75 ribbon to the panel's input |
| 8 | Adafruit I2C Quad Rotary Encoder breakout ([5752](https://www.adafruit.com/product/5752)) + 4 PEC11-pinout encoders | 1 | 6 mm D shafts, M7 bushings |
| 9 | Sanwa OBSF-30 | 1 | snap-in, 30 mm hole |
| 11 | Flanged panel-mount USB-C extension | 1 | 37 mm flange, M3 nuts 28 mm apart, 8.3 mm thick, USB-C plug on a lead of 300 mm or more |
| — | STEMMA QT cable, 300 mm | 1 | encoder board → MatrixPortal at the panel centre |
| — | HUB75 ribbon (16-pin IDC) | 1 | MatrixPortal → panel input; usually supplied with the panel |
| — | Two-wire button lead | 1 | quick-disconnects at the switch; an inline 2-pin connector lets the tower unplug |
| — | USB-C cable and 5 V supply | 1 | sized for your panel's brightness |

### Hardware

| # | Part | Qty | Where |
|:---:|---|:---:|---|
| 10 | Encoder nut and washer | 4 | supplied with the encoders |
| 12 | M3 × 10 socket head, stainless | 6 | panel |
| 13 | M3 × 8 socket head, stainless | 2 | foot |
| 14 | M3 × 8 button head, stainless | 6 | tower rear cover (4), USB-C socket (2) |
| 15 | M3 × 5.7 mm heat-set insert, 4.6 mm across (CNC Kitchen standard) | 8 | tower joint bosses (2), foot (2), tower rear posts (4) |
| 17 | M3 × 10 countersunk, stainless | 2 | tower joint, driven from the rear |
| 16 | Self-adhesive bumper, Ø10 mm | 6 | tower (4), foot (2) |
| 18 | Hook-and-loop (velcro) pad, about 35 × 30 mm | 1 | MatrixPortal to the panel's centre bar |

**Tools:** 2.5 mm hex driver · 2 mm hex driver with a 50 mm or longer shaft · soldering iron · nut driver for the encoder nuts.

## 🔌 Wiring and firmware

Firmware for this hardware is on branch `matrixportal-s3-v2`. Build it with `pio run -e matrixportal_s3`. Patterns other than Origin are loadable modules: build them for this panel with `PF_MODULE_PANEL=64x32 python firmware/toolchain/build_module.py --all` (after `port_preset.py --all`) and write them with `pio run -e matrixportal_s3 -t uploadfs`. Details: [`firmware/patternflow/src/boards/README.md`](../../../../firmware/patternflow/src/boards/README.md).

| Signal | From | To |
|---|---|---|
| 🔴 Randomizer | OBSF-30 switch **NO** | MatrixPortal **A2** (GPIO9), on the 8-pin header |
| | OBSF-30 switch **COM** | MatrixPortal **GND** |
| 🎛️ Knobs | 5752 STEMMA QT | MatrixPortal STEMMA QT (I2C, 0x49) |
| ⚡ Power | panel-mount USB-C socket | MatrixPortal USB-C |
| 🖥️ Display | MatrixPortal | panel HUB75 input (ribbon) and power leads |

| Button | Does |
|---|---|
| Short press | random pattern, random values on all four knobs |
| Hold 0.7 s | new knob values only |

> [!TIP]
> The button pin uses the internal pull-up, so the switch needs no resistor. To move it, set `PF_RANDOM_BTN_PIN` in `features/overrides.h`; `-1` removes the feature.

## 🖨️ Print

Every STL is already in print orientation. **No part needs supports.** Settings assumed: 0.4 mm nozzle, 0.20 mm layers, 4 walls, 15–20 % infill, PLA or PETG.

| Part | Face on the bed | Watch for |
|---|---|---|
| `display_frame` | rear wall | 351 × 167 mm footprint with the joint tabs; one 24 mm bridge over the cable slot; a 0.2 mm bridge layer in each screw counterbore that the screw pushes through |
| `control_tower` | deck (top) | 182 mm tall on a 70 × 80 mm base |
| `tower_rear_cover` | outer face | flat plate |
| `left_foot` | desk face | 0.2 mm bridge layers in the two counterbores |
| `knob` | top face | any filament |

## 🔧 Build

1. **Inserts.** Frame: two into the bottom wall at the left end. Tower: four into the rear faces of the rear corner posts, and two into the joint bosses on the frame-side wall (reach in through the open rear).
2. **USB-C socket.** Hold it against the inside of the tower's rear cover, lead pointing up. Two M3 × 8 button head from the outside.
3. **Encoder board.** Pass it in through the open rear of the tower, push the four bushings through the front wall, then fit washers and nuts from the front. Plug in the QT cable.
4. **Button.** Feed the two leads down through the deck hole, connect them to the switch, and snap the OBSF-30 in.
5. **Knobs.** Push them onto the shafts.
6. **Foot.** Two M3 × 8 from below, under the left end of the frame.
7. **Tower to frame.** Slide the tower sideways onto the frame: the frame's two tabs pass through the slots in the tower wall and the tower's tongue keys into the frame's cable slot. Drive two M3 × 10 countersunk screws through the tabs into the tower's inserts, from the open rear of the tower or later through the two holes in its rear cover. They pull the seam shut as they tighten.
8. **Cables.** Feed them from the tower through the tongue into the frame in this order: QT cable, button leads, USB-C plug. The opening is 19.6 × 11.6 mm.
9. **Panel.** Stick the MatrixPortal across the panel's centre bar with the hook-and-loop pad, plug the HUB75 ribbon into the panel's input and connect the panel's power leads. Lower the panel into the frame from the front. Drive six M3 × 10 from the rear until snug; the first turn breaks the printed bridge in each counterbore.
10. **Connect.** Through the service window at the centre: QT cable, button leads to A2 and GND, and the USB-C plug from the tower.
11. **Close.** Tower rear cover on with four M3 × 8 button head. Stick on the six bumpers.

<details>
<summary><b>Fastener map</b> — what every screw threads into and how you reach it</summary>

<br>

| Joint | Qty | Fastener | Threads into | Driven from | Tool |
|---|:---:|---|---|---|---|
| Panel to frame | 6 | M3 × 10 socket head | the panel's own M3 sockets | rear of the frame, in 17 mm deep counterbores | 2.5 mm hex |
| Tower to frame | 2 | M3 × 10 countersunk | inserts in the tower's joint bosses, through the frame's tabs | the rear: through the open tower, or through two Ø7 holes in its rear cover | 2 mm hex, shaft ≥ 50 mm |
| Foot to frame | 2 | M3 × 8 socket head | inserts in the frame's bottom wall | below | 2.5 mm hex |
| Tower rear cover | 4 | M3 × 8 button head | inserts in the tower's rear posts | rear | 2 mm hex |
| USB-C socket to cover | 2 | M3 × 8 button head | the socket's own M3 nuts | outside of the cover | 2 mm hex |
| Encoder board | 4 | encoder nuts and washers | the encoder bushings | front | nut driver |
| Button | — | snap-in | the 3 mm deck land | top | — |
| Knobs | 4 | push fit | the D shafts | front | — |

</details>

## 🩺 Service

<p align="center">
  <img src="images/service-access.jpg" alt="Rear view with the tower cover off: the button body under the deck, the encoder board on the front wall, the joint screws, and the service window showing the MatrixPortal" width="820">
</p>

| Job | How | Fasteners |
|---|---|:---:|
| Press RESET or BOOT, re-seat a cable | reach through the service window | **0** |
| Swap a knob | pull it off | **0** |
| Swap the button or its microswitch | tower cover off, pull the two leads, press the two latches under the deck, push the button up | **4** |
| Swap the encoder board | tower cover and knobs off, unplug the QT cable, undo the four nuts, lift it out the back | **4** + 4 nuts |
| Swap the USB-C socket | tower cover off, two screws, unplug it from the MatrixPortal | **6** |
| Swap the MatrixPortal or the panel | tower cover off and pull the USB-C plug back; unplug QT and button leads through the window; six panel screws; lift the panel out the front | **10** |
| Take the tower off | unplug the QT cable, button leads and USB-C at the MatrixPortal through the service window; two joint screws through the cover's access holes; slide the tower off | **2** |

> [!TIP]
> To release the button, turn it so its two latches face left and right, then press them with a flat screwdriver from the rear opening. The tower cover comes away with the USB-C socket on its lead, so leave that cable some slack.

## 📏 Before you print the big parts

> [!IMPORTANT]
> The model depends on these. Each one is a named parameter, so a mismatch is a one-line change.

| Check | Assumed | If yours differs |
|---|---|---|
| Cable lengths from the tower to the panel centre | USB-C socket lead ≥ 300 mm (240 mm as routed), QT cable 300 mm (212 mm as routed), button leads ≥ 300 mm (251 mm as routed) | buy longer, or move the window with `display_frame` · `window_x0`, `window_x1` |
| Panel power connector | not on the maker drawing; modelled on the centre bar below the MatrixPortal | nothing in the enclosure depends on it |
| Panel depth, socket face to LED face | 13 mm (maker drawing) | `display_frame` · `panel_t` |
| Depth of the panel's M3 sockets | at least 4 mm | use M3 × 8 if shallower |
| Your USB-C socket | 28 mm hole spacing, M3 nuts, flange within 37 × 11 mm, 8.3 mm thick | `tower_rear_cover` · `usb_pitch`, `usb_slot_w`, `usb_slot_h` |
| OBSF-30 snap thickness | 3 mm land | `control_tower` · `button_land_t` |
| Encoder bushing and nut on a 2.5 mm wall | PEC11-style, M7 | `control_tower` · `enc_wall_t`, `enc_hole_d` |
| Encoders with an anti-rotation tab | none | file the tab off or drill a relief |

## 🧠 Design notes

<details>
<summary><b>Surviving the slam</b></summary>

<br>

A button on the front face is pushed horizontally about 10 cm above the desk, so every hit tips or slides the unit. On the top deck the force goes down the tower walls into the desk, and the button's axis sits inside the tower's footprint.

- The deck is 6 mm thick with a 3 mm land at the Ø30.2 mm hole.
- The tower prints deck-down, so the deck and its junction with the walls are continuous layers.
- Four full-height corner posts carry the load to the bumpers.
- Hand estimate for a 300 N slam: about 8.5 MPa in the land and 0.1 mm of deck deflection. **Not tested.**

</details>

<details>
<summary><b>Corners and radii</b></summary>

<br>

| Where | Radius | Why that value |
|---|---|---|
| Frame and tower outer corners | 4.4 mm | inner radius plus the 3.2 mm wall, so the wall is uniform round the corner |
| Frame pocket corners | 1.2 mm | the module's corners are square; at 0.5 mm clearance the limit is about 1.7 mm |
| Frame floor: walls, ribs and foot block | 1.0 mm | must stay under the pocket corner radius |
| Frame mount boss roots | 1.0 mm | the foot block sits 12 mm inboard so both roots fit |
| Tower deck junction and post corners | 2.0 mm | |
| Tower rear cover | 1.5 mm corners, 0.8 mm chamfer | flush in a 3 mm recess with 0.2 mm clearance |
| Frame joint tabs | 3 mm end corners, 2 mm roots at the wall, 1.5 mm root on the front face | no sharp turn for the printer at the ends; no sharp corner where the tab leaves the wall |
| Tower tab slots | peaked roof with 45° flanks and a 0.8 mm tip, 0.8 mm rear corner at the deck end, 2.4 mm relief on the outer face | the relief clears the tab's root radii and leads the tab in; the peak has no flat roof for the deck-down print to bridge |
| Tower joint bosses | 2 mm corners and front root, 45° root above, underside 35° from vertical | the tower prints deck down with no support; at 45° each layer of the 21 mm ramp hung 0.2 mm past the one below, at 35° it is 0.14 mm |
| Tower tongue | 2 mm chamfer on the deck side, 0.5 mm on the other three | leads the tongue into the frame's cable slot; the lip under the cable hole is 2.6 mm, so the big chamfer ends on a 0.6 mm land |
| Tower cable hole | 45° top corners and a 4 mm flat | the deck-down print bridges 4 mm there, where the square hole asked for 11.6 |
| Tower encoder holes | flat roof 0.1 mm above the Ø7.5 circle, between 45° flanks | the bushing still fits the circle; the print bridges 2.9 mm instead of closing a round roof |
| Tower rear face beside the cover | 0.4 mm chamfer | the corner round leaves a flat 0.8 mm wide there, and the chamfer takes half of it |
| Frame front rim, inner edge | 0.5 mm chamfer | the edge beside the panel is the one a hand finds |
| Frame rear openings: vents and service window | 1 mm corners, 0.6 mm chamfer on the bed side | the bed edge of an opening prints with a burr otherwise |
| Knob rims | 0.6 mm chamfer on the face, 0.5 mm underneath | the flutes are cut after the chamfers; their ridges stay square for grip |

</details>

<details>
<summary><b>Power and cable route</b></summary>

<br>

The USB-C socket bolts to the inside of the tower's rear cover and shows through a 14 × 8 mm opening. Its lead runs up the tower, through the cable slot and along the back of the panel to the MatrixPortal at the panel's centre. The same slot carries the QT cable and the button leads the other way. A tongue on the tower keys into that slot and takes the shear.

Two tabs on the back edge of the frame pass through slots in the tower wall and are screwed from the rear into bosses inside the tower. The tab holes sit 0.15 mm off the insert axes, so the countersunk screws draw the seam shut. Nothing shows on the tower's outer side. Two plain Ø7 holes in the tower's rear cover line up with the screws, so the tower comes off without opening the cover; they are left unchamfered so they read as access holes rather than countersinks.

</details>

## 🛠️ Editing the CAD

Sources are native SolidCraft part files (`.scprt`) in [`source/`](source), one per part, linked into `source/assembly.scasm`. They open in SolidCraft 0.57 or newer. Purchased parts live in [`source/hardware/`](source/hardware), and the screws come from SolidCraft's standard-parts library. The assembly has a saved exploded view.

<details>
<summary><b>Which parameter to change</b> — values shared between files must be changed in both</summary>

<br>

| Change | Part · parameter | Also change |
|---|---|---|
| Panel size, depth, socket pattern | `display_frame` · `panel_w`, `panel_h`, `panel_t`, `mount_dx`, `mount_dy` | `control_tower` · `deck_h`, `panel_center_h` if the height changes |
| Room behind the panel | `display_frame` · `standoff_h` | — |
| Service window | `display_frame` · `window_x0`, `window_x1`, `window_h` | — |
| Corner radius | `display_frame` and `control_tower` · `corner_r` | both files |
| Button hole and land | `control_tower` · `button_hole_d`, `button_land_t`, `button_cb_d` | `fit_coupon` |
| Tower joint and cable slot | `display_frame` and `control_tower` · `joint_y_*`, `tab_t`, `tab_h`, `tab_hole_x`, `cable_slot_*` | both files |
| Rear cover fit | `tower_rear_cover` · `cover_fit`; `control_tower` · `cover_t`, `rim_t`, `post_s` | both files |
| Frame lift | `left_foot` · `foot_h` | `control_tower` · `deck_h` = `foot_h` + frame height |

</details>

> [!CAUTION]
> The fillets and chamfers followed every move tried in SolidCraft 0.63: the joint tabs, the foot block, the cable slot and the panel centre height. After a larger change, read the timeline for warnings before exporting.

`fit_coupon` (in `source/` and `stl/`) is a tuning piece, not part of the build: it carries the button land, the encoder wall and an insert pilot for checking fits on your printer before changing those parameters.

The renders are made in Blender from a glTF export of the assembly. The scripts are in [`images/blender/`](images/blender). The engineering record is in [`cad-review.md`](cad-review.md).

## 🚧 Status

| | |
|---|---|
| ❌ Printed or built | never; the remix rules need a build and a photo before this goes upstream |
| ✅ Firmware on hardware | flashed and run on a MatrixPortal S3: display, encoders, knob presses, randomizer button and 35 patterns loaded |
| ℹ️ MatrixPortal | velcroed across the panel's centre bar, as on the owner's build; the service window sits behind it |
| ⚠️ USB-C socket | modelled from a vendor drawing; flange width and nut depth are estimates |
| ℹ️ Knob LEDs | switched off in firmware: they sit under the encoder bodies and showed only a faint underglow at full level |
| ℹ️ No bezel | a 0.5 mm gap shows around the panel, and the LED face sits 1 mm below the rim |
| ℹ️ Open service window | the MatrixPortal is exposed at the back; no hatch is designed |

---

<p align="center">
  Hardware under <a href="../../../../LICENSE-CC-BY-SA">CC BY-SA 4.0</a> · a remix for <a href="https://patternflow.work">Patternflow</a> · horizontal layout after <a href="../mbchars-horizontal-desktop-printed/README.md">mbchars</a>
</p>
