# CAD review record — arcade horizontal enclosure (revision 2)

Skill sections read (mechanical-cad 1.0.23): SKILL.md; engineering-guidance.md (all sections);
fdm-design-for-print.md; solidcraft.md (application workflow, FDM checks). SolidCraft 0.41.0, live session.
Checked revision: `source/*.sc` and `stl/*.stl` saved 2026-11-14 (revision 2).

## Requested outcome
Horizontal enclosure for an Adafruit MatrixPortal S3 on a 64×32 P5 HUB75 panel, an Adafruit 5752 quad
encoder breakout and a Sanwa OBSF-30 snap-in button that people will slam. Printer: Elegoo Neptune 4 Max.

Revision 2 scope, from the owner's review of revision 1: redesign for printability, assembly and
serviceability; write an assembly document; mount the panel by its own six M3 sockets
(maker drawing `RGB-Matrix-P5-64x32-2D.dwg`, confirmed by the owner); README with renders and an
exploded view that includes the boards, the panel and the fasteners.

## Revision 1 defects found in this review
| Defect | Class | Resolution |
|---|---|---|
| Encoder board fixed by 4 × M2.5 screws 105 mm up a closed 64 × 74 mm tower, reachable only from the open bottom | assembly | Tower rear is open behind a 4-screw cover; standoffs removed; board held by its four bushing nuts |
| Board located by both standoffs and bushing nuts | over-constraint | Standoffs removed |
| OBSF-30 latches enclosed by the Ø40 load sleeve: the button could not be released | service | Sleeve and ribs removed; deck thickened 4 → 6 mm; Ø40 counterbore leaves latch access from the rear opening |
| Joint screws driven from inside the frame before the panel: tower removal required panel removal | service | Screws driven through access holes in the tower's outer wall |
| Panel held by 6 clips on 6 inserts; the panel's own sockets ignored | assembly | Panel drops in from the front and is screwed from the rear into its sockets |
| Separate rear cover on 6 more inserts; MatrixPortal buttons behind it | assembly, service | Frame and rear wall are one part; open service window behind the MatrixPortal |
| Tower base plate screws hidden under bumpers | service | Base plate removed; tower open at the bottom |
| Horizontal insert bosses and standoffs cantilevered inside the tower | print | Removed; nothing cantilevers inside the tower |
| Assembly built with the tower on the viewer's left while the README said right | documentation / geometry | Rebuilt with the tower on the right; assembly re-based (front faces −Y, +X right, Z up) |
| Frame margin of 13 mm left no room for a USB-C plug at the MatrixPortal | fit | Cable slot enlarged and aligned with the assumed port so the plug enters from the tower |

## Process assumptions (unverified until a coupon is printed)
PLA or PETG, 0.4 mm nozzle, 0.20 mm layers, 4 walls, 15–20 % infill. Heat-set inserts M3 × Ø5 × 5 mm in
4.5 mm printed pilots, 6 mm deep.

## Purchased-part interfaces
| Interface | Value | Source |
|---|---|---|
| Panel outline | 319.7 × 159.7 mm, frame depth 13.0 mm, 17.0 mm over two Ø3 locating pins | maker drawing |
| Panel mounts | 6 × M3 sockets at x = 0, ±152 and y = ±70 from the centre | maker drawing; owner confirmed six M3 |
| Panel locating pins | Ø3 × 4 mm at (−110, +73) and (+110, −73) seen from the back | maker drawing; they stand in the open cavity |
| Panel socket depth | **assumed ≥ 4 mm — measure** | — |
| HUB75 input end and MatrixPortal USB-C position | **assumed**: input at the tower end, port ≈ 4 mm inside the panel edge, 24.6–27.9 mm behind the front rim | Adafruit 5778 general layout |
| 5752 PCB | 76.2 × 21.59 mm; encoder pitch 19.05 mm | Adafruit Eagle .brd |
| Encoder | M7 × 0.75 bushing (5 mm), 6 mm D shaft, tip 20 mm from the shoulder (**assumed**) | Bourns PEC11R family |
| OBSF-30 | Ø30 hole; snap-in; bezel ≈ Ø33; body + switch ≈ 40 mm below the deck (**assumed**) | retailer listings; no maker drawing found |

## Datums
- Assembly: X to the viewer's right, Y depth (front rim at Y = 0, rear +Y), Z up (bumper plane at Z = 0).
- `display_frame`: origin at the panel centre on the rear outer face; rear face on XY (print bed), +Z to the front.
  +X is the tower side as seen from the front. The panel mount pattern is the functional datum.
- `control_tower`: origin at the deck (top) centre-front edge; deck on XY (print bed), +Z down, +Y to the rear,
  +X is the frame side. Deck-down so the slam load is carried in-layer by the deck and in compression by the walls.
- Small parts: flat face on XY.

## Sketch / consumer map
| Layout | Function | Consumers |
|---|---|---|
| frame · Tray outline and rear-wall openings (Z = 0) | outer outline, service window, first vent slot | blank; vent slot → pattern ×5 → mirror |
| frame · Panel pocket (Z = `rear_t`) | pocket boundary | pocket cut |
| frame · Cavity layout (Z = `rear_t`) | 6 mount bosses, 2 joint ribs, foot block | three joins, all `standoff_h` |
| frame · Panel mount screw positions (Z = 0) | 6 points on the socket pattern | counterbored hole feature |
| frame · Tower joint interface (tower-side face) | 4 insert points, cable slot | pilots; slot cut |
| tower · Interior (Z = `deck_t`) | one polygon: cavity with the four corner posts left standing | one cut |
| tower · Button mount (Z = 0) | hole and latch counterbore, concentric | two cuts with start offsets |
| tower · Encoder bank layout (front face) | first hole | cut → pattern ×4 |
| tower · Frame joint interface (frame-side face) | tongue, cable hole | join; cut |
| tower · Frame joint screw positions (outer face) | 4 points | one counterbored hole: clearance in the frame-side wall, access in the outer wall |

**Exception recorded:** the frame's pocket and its cavity layout are on the same plane but in two sketches.
The ribs and foot block must overlap the pocket boundary by 0.5 mm to fuse with the wall, and that overlap
splits the pocket region, so its profile could not be selected reliably from one sketch.

## Obligations
| Criterion | Affected | Check | Status | Evidence |
|---|---|---|---|---|
| Datums express function | all | definitions | pass | as above |
| Sketches fully constrained | frame, tower, tower cover | sketch.inspect | pass | dof 0 on every new sketch; positions are parameter expressions |
| Shared interfaces are named parameters | joint, slot, foot, deck height | parameters | pass | `joint_y_*`, `joint_z_*`, `cable_slot_*`, `foot_z_*`, `deck_h`, `rc_edge`, `cover_t` carry "same value" comments in both files |
| Repeats patterned | vents, encoder holes | timeline | pass | pattern + mirror; mount bosses and holes are one feature each over six profiles/points |
| Edit behaviour | frame | check_parameters: `panel_t` 15, `mount_dx` 150, `standoff_h` 22, `joint_y_upper` 30, `foot_x` −130, `panel_w` 320, `cable_slot_h` 14 | pass | mount holes at ±150; joint pilots at y 30 / −55, z 12 / 22; foot pilots at −130; no errors; restored |
| Edit behaviour | tower | check_parameters: `deck_h` 190, `joint_y_lower` −50, `enc_pitch` 20, `button_hole_d` 30.4, `deck_t` 7 | pass, one known weakness | no errors; restored. The tongue chamfer is picked by a literal point and does not follow `cable_slot_*` or `panel_center_h`; re-pick after moving them |
| Panel mounts by its own sockets | frame + panel | geometry | pass (CAD) | six Ø3.6 clearance holes on the drawing's pattern; 6 mm land; M3 × 10 gives 4 mm in the socket |
| Panel insertion path | frame | assembly | pass | panel enters from the open front, 0.5 mm per side; nothing in front of it |
| Screw driver access | F1–F4 | installation path | pass (CAD) | panel screws: straight from the rear, Ø6.5 × 17 mm counterbores. Joint screws: Ø6.5 access holes in the outer wall, coaxial; the path at y 19 / 29 clears the encoder board (≤ 13.6 mm behind the front face) and passes 5.5 mm below the assumed button keep-out. Foot: from below. Tower cover: from the rear |
| Service access | tower | review | pass (CAD) | rear opening 45.6 mm wide, full height; button, switch, encoder board, cable plugs and joint screws all inside it |
| Button release | tower | review | pass (CAD) / open (physical) | no sleeve; 5 mm annulus under the land open to the cavity |
| Cable crossing | frame ↔ tower | assembly | pass | tongue 23.6 × 15.6 mm in a 24 × 16 mm slot (0.2 per side); hole 19.6 × 11.6 mm; aligned with the assumed USB-C port |
| Joint shear | frame ↔ tower | design | pass | tongue keys the slot; four screws clamp |
| Deck flush with frame top | tower, frame, foot | bbox | pass | tower 182.1 = foot 15 + frame 167.1; both stand on 0.6 mm bumper recesses |
| Overhangs in print orientation | each STL | mesh inventory (> 45° down, off the bed) | pass | no supports. Frame: 24 mm slot bridge, six counterbore bridge layers, horizontal Ø4.5 pilots. Tower: horizontal holes Ø3.4–7.5, 11.6 mm cable-hole bridge, chamfered tongue |
| Interior root transitions | bosses, ribs, posts | review | open (accepted exception) | sharp roots; loads are low except the deck, whose junctions are continuous layers |
| Build envelope | frame | bbox | pass | 327 × 167 × 37 on a 420 × 420 bed |
| Assembly interference | assembly | inspect.clearance, 0.3 mm | pass | no printed part overlaps another printed part. Remaining overlaps are modelling artefacts of the simplified hardware: screw shanks in solid inserts and sockets, nuts on solid bushings, round shafts in D bores, and 0.4 mm marker discs for the panel sockets against the boss tops |
| Export validity | stl/ | trimesh | pass | 6 STLs watertight, one body each |
| Physical fit / strength | all | coupon + build | open (owner) | not printed or built |

## Slam load
Path: bezel → 3 mm land → 6 mm deck → three walls and four corner posts in compression → bumpers.
Hand estimates at 300 N: land as a 4.2 mm cantilever ring, σ ≈ 8.5 MPa; deck as a clamped plate of 32 mm
radius, deflection ≈ 0.1 mm, σ ≈ 3 MPa. Both act within the layers because the tower prints deck-down.
The rear cover is not counted as structure. Not tested.

## Open items for the owner
Measure the items in the README's "Measure before you print the big parts"; print `fit_coupon`;
confirm the MatrixPortal position before printing the frame.
