# CAD review record — arcade horizontal enclosure

Skill sections read (mechanical-cad 1.0.23): SKILL.md; engineering-guidance.md (all sections);
fdm-design-for-print.md; solidcraft.md (application workflow, FDM checks). SolidCraft 0.41.0, live session.

## Requested outcome
New from-scratch horizontal enclosure (SolidCraft native) for: Adafruit MatrixPortal S3 (5778) on a
64×32 P5 HUB75 panel (320×160 mm), Adafruit I2C Quad Rotary Encoder breakout (5752, "NeoRotary 4"),
and a Sanwa OBSF-30 snap-in arcade button used as a randomizer that people will slam.
Horizontal format after `mbchars-horizontal-desktop-printed`. Printer: Elegoo Neptune 4 Max
(420 × 420 × 480 mm, 0.4 mm nozzle) — large single-piece parts are allowed.

## Process assumptions (unverified until a coupon is printed)
PLA (or PETG), 0.4 mm nozzle, 0.20 mm layers, 4 walls, Orca/Elegoo slicer, 15–20 % gyroid.
Heat-set inserts: M3, Ø5 × 5 mm, 4.5 mm printed pilot (same insert as the mbchars remix BOM).
Snap-in land, encoder wall and insert pilots are **not physically verified** — print `fit_coupon` first.

## Purchased-part interfaces (sources)
| Interface | Value | Source |
|---|---|---|
| 5752 PCB | 76.2 × 21.59 mm; encoders in one row, pitch 19.05 mm (x = ±9.525, ±28.575) | Adafruit Eagle .brd (GitHub adafruit/Adafruit-I2C-Quad-Rotary-Encoder-Breakout-PCB) |
| 5752 mounting holes | 4 × M2.5 at (±19.05, ±8.255) | same .brd |
| 5752 NeoPixels | reverse-mount, directly under each encoder shaft → visible only through clear-shaft encoders + translucent knobs | same .brd + product page |
| 5752 STEMMA QT | right-angle JST SH at both board ends (x = ±32.3) → keep 12 mm clear past board ends | same .brd |
| Encoder | PEC11-pinout, M7 × 0.75 bushing, 6 mm D shaft; body height (PCB → bushing shoulder) **assumed 6.5 mm — measure** | Bourns PEC11R family (assumed) |
| OBSF-30 | Ø30 mounting hole; snap-in, panel 2–4 mm (retailer figure); bezel ≈ Ø33; body + microswitch ≈ 40 mm below panel (assumed) | retailer listings; no official drawing found |
| Panel | 320 × 160 mm; module depth incl. back shell **assumed 15 mm**; hole pattern unknown → retention does not use it | user (64×32 P5) |
| MatrixPortal S3 | plugs onto panel HUB75 input; ≤ 20 mm proud of panel back (assumed) | Adafruit 5778 |

## Datums
- Assembly: X = width (left → right, front view), Y = up (desk at Y = 0), Z = depth (front face Z = 0, +Z to rear).
- `display_frame`: origin at panel centre on the front face; front face on XY (print bed), depth +Z.
  Model = print orientation (face down) — the visible face prints on the bed.
- `control_tower`: origin at deck (top face) centre-front edge; deck on XY (print bed), height +Z
  (= assembly −Y). Printed deck-down so the deck→wall junction is continuous material and
  the slam load (normal to the deck) is carried in compression through the stacked walls.
- Small parts: flat face on XY.

## Structural concept for the slam load
Load path: button bezel → 3.0 mm deck land → Ø46/Ø40 load sleeve under the deck → four ribs to the
tower walls → walls in compression → base plate → desk. The button axis is inside the tower footprint,
so a vertical slam produces no tipping moment (a front-face button would push the unit backwards).
Hand estimate (300 N slam, ring load on the 5 mm land between Ø30 hole and Ø40 sleeve):
σ ≈ 6 MPa bending in-plane of the deck layers; without the sleeve the 60 × 74 mm deck plate would see
≈ 14 MPa plus visible flex. Physical strength untested.

## Parts (one native file each, linked in `assembly.sc`)
display_frame, rear_cover, panel_clip (×6), control_tower, tower_base, left_foot, knob (×4), fit_coupon.

## Obligations (checked revision: source/*.sc saved 2026-11-14)
| Criterion | Affected | Planned check | Status | Evidence |
|---|---|---|---|---|
| Datums express function | all parts | definitions vs. sketches | pass | Frame origin = panel centre on front face; tower origin = deck front-centre, deck on bed; small parts flat on bed. Assembly is Z-up (desk = XY, front faces +Y); placements recorded in `assembly.sc` |
| Driving dims named, shared interfaces as parameters | joint, panel pocket, encoder layout | parameters.list, sketch dof | pass, with deviation | Every sketch dof 0. Interfaces shared across files are user parameters with comments (joint_*, cable_slot_*, foot_z_*, enc_*). **Deviation:** repeated boss/pad/point layouts are fixed by parameter-expression coordinates rather than visible sketch dimensions; the edit path is one hop to the named parameter. Coupon sketches use `+ 0*deck_t` to fix literal positions (test part only) |
| Repeated features patterned/mirrored | bosses, pads, holes, standoffs, flutes, vents | timeline review | pass | Frame pads/bosses: 2 mirror features. Encoder holes: rectangular pattern ×4 at `enc_pitch`. Standoffs: 2×2 pattern. Knob flutes: circular ×12. Cover vents: pattern ×5 + mirror |
| Edit behaviour | control_tower | check_parameters enc_pitch 20, joint_y_upper 50, button_hole_d 30.4 | pass | Holes moved to Z 63/83/103/123; joint pilots to Z 43; button r 15.2; no feature errors; restored |
| Panel installs from rear; window overlap | display_frame | measure | pass | Window 318.5 × 158.5 (0.75/side overlap); pocket 321 × 161 by locator pads (0.5/side) |
| Panel retention independent of panel hole pattern | frame + clips | assembly | pass | 6 swivel clips overlap the panel back rim by 4.2 mm; clip half-width 4 < hole offset 4.65, so a clip swung 90° clears the panel |
| Encoder nut engagement | control_tower | wall thickness | pass (CAD) / open (physical) | Front wall `enc_wall_t` 2.5 mm; physical nut engagement on `fit_coupon` |
| OBSF-30 land and keep-out | control_tower | clearance vs REF body | pass (CAD) | Ø30.2 in 3.0 land; Ø40 bore 31 mm deep; REF Ø30 × 40 body clears tower by 0.10 mm radial |
| Joint screw driver access | tower↔frame | installation path | pass after revision | First revision put the screw heads inside the tower, 158 mm up a 64 × 74 mm cavity: unreachable. Reversed: inserts in tower bosses, M3×16 countersunk driven from the open frame cavity before the panel is installed; heads flush in the joint ribs, 1.0 mm from the panel edge |
| Joint shear | tower↔frame | design | pass | Locating tongue (0.2 mm/side) keys into the frame cable slot and carries shear; screws clamp |
| Cable pass-through aligned | both | assembly | pass | Tongue hole 19.6 × 7.6 inside the frame slot 24 × 12; no overlap |
| Deck flush with frame top | tower, base, foot | bbox | pass | Tower body = `deck_h - base_t`; frame top Z 201 = deck Z 201 (bumpers equal both sides) |
| Overhangs in print orientation | each STL | mesh inventory (> 45° down, off bed) | pass | No supports needed. Bridges: frame cable slot 24 mm, bumper recesses Ø10, tower cable hole 7.6 mm; foot counterbore uses 0.2 mm sacrificial bridge layers. Tower joint bosses add ~176 mm² of curved underside (5 mm horizontal cylinders), accepted |
| Interior root transitions | frame pads/bosses, tower ribs | review | open (accepted exception) | Sharp roots retained: low loads (clip preload, panel weight); sleeve ribs are compression members. Revisit if a print cracks at a root |
| Build envelope | frame | bbox | pass | 346 × 186 × 40 on 420 × 420 bed |
| Assembly interference | assembly | inspect.clearance, 0.5 mm | pass | 23 pairs, 0 overlaps; all contacts are intended mating faces |
| Export validity | stl/ | trimesh | pass | 8 STLs watertight, winding consistent, 1 body each, volumes = native |
| Physical fit / strength | all | coupon + build | open (user) | Not printed or built |

## Assumptions to measure before the big print
`panel_t` 15 mm (frame) · MatrixPortal stack ≤ 20 mm behind panel · `enc_body_h` 6.5 mm (tower, coupon) ·
OBSF-30 snap range at 3.0 mm land · knob bore 6.1 / flat 4.6.
