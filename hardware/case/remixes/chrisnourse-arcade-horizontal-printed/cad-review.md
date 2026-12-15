# CAD review record — arcade horizontal enclosure (revision 5)

Skill sections read (mechanical-cad 1.0.23): SKILL.md; engineering-guidance.md (all sections);
fdm-design-for-print.md; solidcraft.md (application workflow, FDM checks). Revisions 1 to 4 were made in SolidCraft 0.41.0.
Checked revision: `source/*.scprt`, `source/assembly.scasm` and `stl/*.stl` as saved by SolidCraft 0.63.0 on 2026-12-13.
The tables below record revisions 1 to 4 as they were written. The review of 2026-12-13 is at the end, and where it disagrees with a table the review is the current state.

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

## Revision 2 defects found by the owner (fixed in revision 3)
| Defect | Class | Resolution |
|---|---|---|
| Interior root transitions waived as an "accepted exception" | guidance not applied | Root radii added: frame floor (walls, ribs, foot block), frame boss roots, frame pocket corners, tower deck junction and post corners. The remaining sharp junctions are listed with their reason under Obligations |
| Round outer corners (R6) over sharp inner corners | junction | Frame pocket corners R1.2, the largest that clears the module's square corner; outer corners R4.4 = 1.2 + wall, concentric; tower outer corners match |
| Tower rear cover: a bare plate laid over a square-edged rear | styling, junction | Tower shell runs the full depth with all four corners rounded; the cover sits flush in a 3 mm recess on the rear posts, with rounded corners and chamfered edges |
| Screws modelled as plain black cylinders | assembly inspection | ISO 4762 and ISO 10642 M3 screws from SolidCraft's standard-parts library (`parts.insert`), stainless appearance |
| Heat-set inserts modelled as bare cylinders | assembly inspection | `hardware/m3_heatset_insert.sc`, ten linked placements |
| USB-C cable left hanging out of a notch | function | Flanged panel-mount USB-C socket (owner's part) bolted inside the tower's rear cover; notch removed |
| Renders with large empty margins | presentation | Blender (Cycles) renders framed to the model; assembly guide folded into the README |

## Revision 4 (owner requests after flashing the board)
| Request | Resolution |
|---|---|
| No access holes in the tower's outer side | joint moved to two rear-driven screws through tabs on the frame; the four side inserts and the access holes are gone |
| Printability, stress risers and print-path corners on the new brackets | radii, reliefs and 45° faces listed under Obligations |
| Knob LEDs and glow rings | removed after the hardware trial |
| Button pin | A0 is not on the board's header; the firmware default is now A2 (GPIO9) |

Firmware run on hardware (MatrixPortal S3, 5752 breakout, button): display, encoders, knob presses and randomizer confirmed by the owner; 35 pattern modules built for 64×32 and loaded from FATFS.

Session note: one batch of modelling commands was sent while another project's document was the active tab. Every command was refused and the save was blocked by the folder allow-list; that document was not changed. Each script now opens its target file first.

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
| USB-C panel-mount socket | flange 37 mm long, M3 nuts 28 mm apart, 8.3 mm thick, lead leaves sideways; flange width ≈ 10 mm and nut depth **estimated** | vendor drawing supplied by the owner |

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
| frame · Cable slot (tower-side face) | cable slot | slot cut |
| frame · Tower joint tabs (Z = 0, rear face) | two tab outlines, two screw points | join; countersunk holes |
| tower · Interior (Z = `deck_t`) | one polygon: cavity with the four corner posts left standing | one cut |
| tower · Button mount (Z = 0) | hole and latch counterbore, concentric | two cuts with start offsets |
| tower · Encoder bank layout (front face) | first hole | cut → pattern ×4 |
| tower · Frame joint interface (frame-side face) | tongue, cable hole | join; cut |
| tower · Frame joint interface (frame-side face), extended | two tab slots | slot cut |
| tower · Joint bosses (seat plane, Y = frame depth − tab thickness) | two boss profiles, two insert points | join; pilots |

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
| Edit behaviour after the radii were added (revision 3) | frame, tower | check_parameters. Tower: `enc_pitch` 20, `button_hole_d` 30.4, `joint_y_lower` −50, `deck_h` 190, `corner_r` 5; then `deck_t` 7, `post_s` 11. Frame: `joint_y_upper` 30, `mount_dx` 150, `window_h` 50 | pass, with a limit | no feature errors or warnings in any set; both restored clean. Not measured: whether each position-picked fillet (tower post radii, frame rib and foot-block radii, tongue chamfer) landed on the moved edge rather than a neighbour. Re-pick those after moving their features |
| Panel mounts by its own sockets | frame + panel | geometry | pass (CAD) | six Ø3.6 clearance holes on the drawing's pattern; 6 mm land; M3 × 10 gives 4 mm in the socket |
| Glow rings | tower | hardware trial | withdrawn | built in CAD, then removed at the owner's decision after the firmware was run on the real breakout: with the LEDs forced to full level only a faint underglow showed, because they sit under the encoder bodies. The tower has plain Ø7.5 bushing holes again and the LED feature is off in firmware |
| Joint bracket printability (owner review) | frame tabs, tower bosses and slots | mesh inventory, feature health | pass | tabs lie on the bed with the frame's rear wall (5 mm tall, no overhang); bosses have a 45° underside in the tower's deck-down orientation and a 45° root above; slot ceilings are 5.3 mm bridges. Tower and frame STLs watertight |
| Joint bracket stress risers and print-path corners (owner review) | same | fillet features | pass, one exception | tabs: R3 end corners, R2 roots at the wall, R1.5 root on the front face, 0.6 mm bed-edge chamfer. Slots: R0.8 rear corners, 2.4 mm relief on three outer edges and 2 mm on the front edge (added after the clearance check found 15 mm³ of overlap with the tab's front root). Bosses: R2 on the free corner and the front root. Exception: a blend on the boss's upper root was refused twice, so that root is a 45° step drawn in the boss profile instead of a radius. A 0.8 mm chamfer on the tabs' front edges was refused by the kernel check and is omitted: those edges meet the slot's square front corners |
| Panel insertion path | frame | assembly | pass | panel enters from the open front, 0.5 mm per side; nothing in front of it |
| Screw driver access | all joints | installation path | pass (CAD) | panel screws: straight from the rear, Ø6.5 × 17 mm counterbores. Tower joint: two M3 × 10 countersunk at the frame's rear face, 43 mm inside the tower's rear opening, on an axis 3.8 mm clear of the rear post; nothing between the opening and the screw heads once the cover (which carries the USB-C socket) is off. Foot: from below. Tower cover: from the rear |
| Service access | tower | review | pass (CAD) | rear opening 43.6 mm wide between the posts, full height; button, switch, encoder board, cable plugs and joint screws all inside it |
| Button release | tower | review | pass (CAD) / open (physical) | no sleeve; 5 mm annulus under the land open to the cavity |
| Cable crossing | frame ↔ tower | assembly | pass | tongue 23.6 × 15.6 mm in a 24 × 16 mm slot (0.2 per side); hole 19.6 × 11.6 mm; aligned with the assumed USB-C port |
| Tower joint (owner request: no holes in the tower's outer side) | frame tabs, tower slots and bosses | assembly, clearance, mesh | pass (CAD) / open (physical) | two 24 × 14 × 5 mm tabs on the frame's rear face pass through slots in the tower's frame-side wall and bear on bosses inside; M3 × 10 countersunk from the rear into inserts in the bosses. The tab countersinks are 0.3 mm nearer the frame than the inserts (drawbore) so the screws close the seam. The tongue in the cable slot still keys shear at mid-depth. Assembly direction is sideways for tabs and tongue alike. The front of the seam has no fastener: opening it bends the tabs across a 3.2 mm span; not tested |
| Tower joint access from the rear cover (owner request) | tower_rear_cover | sketch points from the shared joint parameters, clearance | pass (CAD) | two plain Ø7 holes, no chamfer (owner: they must not read as countersinks), on the insert axes: 18 mm from the cover's frame-side edge, 52.35 and 132.35 mm from its deck end. The cover now carries `panel_center_h`, `joint_y_upper`, `joint_y_lower` and `tab_hole_x`, so the joint position is shared by three files. Straight 43 mm path to each screw head; the lower hole is 3 mm from the USB-C flange. No overlap in the assembly. Tower removal is 2 screws plus three plugs at the MatrixPortal |
| MatrixPortal position (owner information) | assembly, display_frame | placement, clearance | pass (CAD) | velcroed across the panel's centre bar with a HUB75 ribbon to the input (owner's build). Board centred on the panel; service window moved to x ±35, y ±25 behind it, clear of the mount bosses (y ±70) and the vent rows (y ±50). The panel model's power connector, a guess not on the maker drawing, collided with the pad at the centre and was moved down the bar. Cable runs from the tower to the centre: USB-C lead ≈ 230 mm, so ≥ 250 mm is required |
| Deck flush with frame top | tower, frame, foot | bbox | pass | tower 182.1 = foot 15 + frame 167.1; both stand on 0.6 mm bumper recesses |
| Overhangs in print orientation | each STL | mesh inventory (> 45° down, off the bed) | pass | no supports. Frame: 24 mm slot bridge, six counterbore bridge layers, horizontal Ø4.5 pilots. Tower: horizontal holes Ø3.4–7.5, 11.6 mm cable-hole bridge, chamfered tongue |
| Upright-to-base junctions | frame: walls, ribs, foot block, bosses | fillet features, no errors | pass | one R1.0 floor radius runs round the pocket, both joint ribs and the foot block (ribs and block are joined before it); six boss roots R1.0; pocket corners R1.2; rib and block corners R1.2. The first attempt was refused: the ribs were joined after the floor radius, and the foot block stood 1.6 mm from a corner boss where two R1.0 roots need 2.0. The block was moved 12 mm (`foot_x` −128) |
| Upright-to-base junctions | tower: deck, walls, posts | fillet features, no errors | pass | R2.0 on the ten vertical post and wall corners and a continuous R2.0 deck-to-wall radius, both placed directly after the cavity cut |
| Junctions left sharp, with reason | frame, tower | review | accepted | frame pocket floor radius limited to 1.0 by the R1.2 corners, themselves limited by the module's square corners; cover seat corners in the tower left sharp so the cover's own R1.5 corners and 0.4 mm lead-in seat on flat faces; tongue root sharp (it sits inside the frame slot) |
| Rear cover fit | tower + cover | assembly | pass | cover 59.2 × 175.9 × 3 in a 59.6-wide, 3 mm deep recess: 0.2 mm per side and under the deck, outer face flush |
| USB-C inlet | cover + socket | assembly | pass (CAD) / open (physical) | two M3 countersunk holes 28 mm apart and a 14 × 8 mm opening; socket body (37 × 10 × 8.3) sits between the rear posts (43.6 mm apart), lead upward. Flange width and nut depth estimated from the vendor drawing |
| Build envelope | frame | bbox | pass | 327 × 167 × 37 on a 420 × 420 bed |
| Assembly interference | assembly | inspect.clearance, 0.3 mm | pass | no printed part overlaps another printed part. Intended interference: ten Ø5 inserts in Ø4.5 pilots. Modelling artefacts of the simplified hardware: screw shanks in the solid panel and USB-socket bodies, round shafts in the knobs' D bores, 0.4 mm marker discs for the panel sockets. The cover countersinks were opened from Ø6.6 to Ø7.0 after the library screw heads showed 1.5 mm³ of overlap |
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

## Review of 2026-12-13 (revision 5)

Scope: review of revision 4 as committed, conversion to part and assembly files, the warnings SolidCraft 0.63.0 raises, and the workarounds revision 4 recorded. The review read mechanical-cad 1.0.23 and took the conversion steps from 1.2.3 of the same skills. The first half ran headless on copies (0.45.0), the second half in the visible application (0.63.0).

### Conversion
| Step | Result |
|---|---|
| Fourteen parts opened in 0.63.0 and saved as `.scprt` | every part rebuilt with 0 errors; each volume equals the 0.41.0 file to 0.01 mm³ (frame 265 225.21, tower 225 436.38, cover 30 186.01, foot 47 785.48, knob 2 622.11) |
| From-scratch rebuild of every part on copies, 0.63.0 | same volumes; two warnings, both below |
| Assembly relinked to the `.scprt` files | 13 relinks, no joint conflict, no moved occurrence |
| Bumpers (two sets) and the velcro pad moved out of the assembly | `hardware/bumpers_tower_10mm.scprt`, `hardware/bumpers_foot_10mm.scprt`, `hardware/velcro_pad.scprt`; the sixteen library screws stay in the assembly |
| Assembly saved as `assembly.scasm` | 16 links resolve; interference result unchanged (45 pairs, the same hardware artefacts, no printed part in a printed part) |

### Warnings in 0.63.0
| Warning | Cause | Resolution |
|---|---|---|
| frame · "Vent slot (top row, first)": the cut removes no material | the tray blank took the slot as an island of its outline, so the slot was already a hole and the cut only seeded the pattern | the blank's profile now names the slot region as well; the cut does the work. Volume unchanged, warning gone |
| fit_coupon · "Insert pilot": the cut removes no material | the boss was a ring for the same reason, so the pilot ran the whole boss and was 8 mm deep, not 6 | the boss profile now names both regions; the pilot is 6 mm deep as in the parts. `d24` is `8 mm` (was `8 mm + 0 * deck_t`). `stl/fit_coupon.stl` exported again |

### Workarounds recorded in revisions 3 and 4, tried in 0.63.0
| Workaround | Result |
|---|---|
| Fillets and chamfers "picked by position, re-pick after moving" | they are stored by edge name. `foot_x` −100, `mount_dx` 150, `joint_y_upper` 30 (frame and tower), `cable_slot_z0` 14 and `panel_center_h` 95 each rebuilt with no warning and the volume unchanged to 0.01 mm³, so every blend moved with its feature. The README caution is reworded |
| 0.8 mm chamfer on the tabs' front edges, refused in 0.41.0 | still refused with the tangent chain; builds with `tangent_chain: false` on the five edges, at 0.8 and at 0.5 mm. Not added: the slot's front corners are square, so the fit does not need it |
| Tower joint boss, upper root: 45° step in the profile after a blend was refused twice | not tried: it needs the boss sketch redrawn. Open |
| Frame pocket and cavity layout in two sketches because a profile pick was unreliable | 0.63.0 finds a profile again by its curves on each rebuild, so the reason no longer holds. The merge is not made. Open |

### Findings
| # | Finding | Class | Evidence | Status |
|---|---|---|---|---|
| 1 | The encoder board passes the upper joint boss with 0.2 mm to spare while its shafts are already in the wall | installation path | board half width 10.8 mm; boss inner face at x = 11.0 (`boss_reach` 20.8); boss spans y 20 to 32; the shaft tips reach the wall when the board is at y ≈ 29. The bosses came in revision 4, after the board's path was checked in revision 2 | fixed. `boss_reach` is `tab_hole_x - wall_t + 5 mm`, so the boss face is at x = 13.0 and the board has 2.2 mm. `tab_len` went from 24 to 22 so the tab ends with the boss, 5 mm past the screw axis |
| 2 | The joint screw does not fit its tab hole as drawn | fit | `draw_offset` 0.3 mm against 0.2 mm of radial clearance (Ø3.4 hole, M3). The assembly shows the screw 4.5 mm³ inside the insert, which is the same 0.3 mm. The seam has no gap to close at nominal | fixed. `draw_offset` is 0.15 mm. The assembly's joint screws moved with the hole |
| 3 | Joint inserts go in 48 mm inside the rear opening, 3.8 mm from the rear post | assembly access | insert axis x = 18, post face x = 21.8, post from y 67 to 77 | eased. `tab_hole_x` went from 17 to 17.5 in the frame and the tower, so the axis is 4.3 mm from the post. The iron to be used is 6 mm at its thickest and 75 mm long: 1.3 mm beside the post |
| 4 | The frame's cable slot roof is a 24 mm bridge and the tongue has 0.2 mm under it | print, fit | flat ceiling at z = 21 in the frame's print orientation, 24 × 3.2 mm | fixed in the frame. `slot_roof_relief` 0.4 mm raises the roof alone: 0.6 mm over the tongue there, 0.2 mm on the other three sides. The tower's tongue is unchanged |
| 5 | The fit coupon tests no joint fit | verification | it carries the button land, the encoder wall and an insert pilot. `tab_fit` 0.3, `tongue_fit` 0.2 and `cover_fit` 0.2 are untested | open |
| 6 | The front of the tower seam is held by tab bending alone | strength | hand estimate: two 14 × 5 mm tabs give about 4.6 N·m at 40 MPa; the frame and panel held out sideways from the tower, unit on its back, ask about 1.1 N·m. Not tested | accepted, as in revision 4 |
| 7 | README: frame footprint 327 mm, tower 214 cm³ | documentation | measured 351.1 mm over the tabs and 225.4 cm³ before the fixes; 349.1 mm and 223.8 cm³ after them | fixed |
| 8 | Dead and stale definitions | structure | frame `root_r` has no consumer; `rib_w` and `root_r` comments name ribs that revision 4 removed; knob `knob_top_t` comment names the NeoPixel glow; coupon `button_cb_d` comment names a sleeve; six diameters `d3` to `d8` each equal `boss_d` where equal constraints would do | open |
| 9 | Twelve values are typed by hand into two or three files | structure | joint, cable slot, foot, deck and cover values. All agree today | accepted |
| 10 | Encoder nut on a 5 mm bushing | fit | 2.5 mm wall + 0.5 mm washer + 2 mm nut = 5.0 mm | open. Measure the bushing; leave the washer out if it is short |

Print check on the 0.63.0 meshes, each in its print orientation: every STL is one closed body; faces more than 45° from vertical and off the bed total 300 mm² on the frame and 319 mm² on the tower, all of them hole roofs, the counterbore bridge layers, the 24 mm slot bridge and the 11.6 mm cable hole bridge. The committed STLs of the five build parts match the sources (volume within 0.03 cm³, same bounds).

After the three fixes the frame is 264 915.93 mm³ and the tower 223 810.54 mm³, each with the face count it had and no warning. The assembly shows no printed part in a printed part. `stl/display_frame.stl` and `stl/control_tower.stl` are exported again and closed.

Hardware models. The 17 screws were already parts from SolidCraft's library. The eight inserts were a bare Ø5 × 5 cylinder; they are now `hardware/heatset_insert_m3x5_7.scprt`, the CNC Kitchen M3 × 5.7 built by the Heat-set inserts plugin (0.3.0). The pilots in the frame (2) and the tower (6) are the plugin's holes on the same sketch points, in the same place in the history, tied to `insert_pilot_d` 4.0 and `insert_depth` 6.7. The coupon's pilot has the same two values. The encoder nut and washer stay a local model because the library has no M7.

The narrower pilot left room to move the joint screw. The boss ends where it did, 2.2 mm from the encoder board, with 2.5 mm of wall beside the pilot; the tab ends where it did, 4.5 mm past the screw axis. Tower 223 877.93 mm³ (+67.39), frame 264 938.39 mm³ (+22.46), coupon 23 777.29 mm³ (+11.23): each is the change in pilot volume to the last digit, with the face count it had and no warning. All three STLs are exported again.


Rear cover screws (owner request: the countersunk heads' edges showed on the rear panel, and the screws need not be flush). The six holes in `tower_rear_cover` are plain Ø3.4 holes, and the four cover screws and two USB-C screws are M3 × 8 button heads (ISO 7380, head Ø5.7 × 1.65) from the library, seated on the outer face. They stand 1.65 mm proud and reach 5 mm past the cover, as the countersunk ones did. Each head has 0.15 mm of flat face between it and the cover's 0.8 mm edge chamfer. The cover is 30 325.99 mm³ (+139.98, six countersink cones), 50 faces (56 less six cones), no warning.

The same edit found the cover's `tab_hole_x` still at 17 mm after the frame and tower went to 17.5. It is 17.5 now, so the two Ø7 access holes sit on the insert axes again. The assembly shows no printed part in a printed part and no screw in the cover (51 pairs, 274 checked, 0 unchecked). `stl/tower_rear_cover.stl` is exported again and closed. The two joint screws stay countersunk.


Cable routes (owner request, SolidCraft 0.63.0 cable routes). Three routes in `assembly.scasm`, each with a swept cable body. Anchors sit on the part at each end and on the tower and frame between; every corner is rounded.

| Route | Cable | From | To | Bend radius | Length as routed |
|---|---|---|---|---|---|
| USB-C lead | Ø4.5 | top of the socket's boot, going up | MatrixPortal USB-C, entering along the board | 20 mm | 239.5 mm |
| STEMMA QT cable | Ø2.5 bundle | encoder board's upper QT connector, going up | MatrixPortal, tower-side edge above the USB-C port | 5 to 10 mm | 211.9 mm |
| Button lead pair | Ø3 bundle | between the switch terminals | MatrixPortal, bottom edge | 8 to 10 mm | 251.7 mm |

The three pass the tongue's 19.6 × 11.6 mm hole side by side along its height: button pair at z 92, USB-C at 98.55, QT at 105. Clearance, cable bodies against every printed part and every hardware body in the tower and behind the panel (17 pairs tested, 0 unchecked): no overlap, nothing nearer than 1.0 mm but each cable at its own connector. Cable to cable: no overlap, nothing nearer than 1.0 mm. Nearest wall is the hole's rear edge, 1.3 mm from the USB-C lead and the button pair. The assembly's interference count is unchanged at 51 with 276 checked.

Found while routing:
- The first QT lane ran into the upper joint boss, which reaches 22 mm into the tower (x = 185.55). The lane moved out, and the cable now passes 3.2 mm clear of it.
- A 250 mm USB-C lead has 10 mm to spare over the route, and the cover has to come away with the socket on it. The README asks for 300 mm.
- The socket model's own 45 mm cable stub is suppressed in `usb_c_panel_mount_flanged.scprt`; the route is the cable now.

Assumed, not measured: where the QT connector and the A2 and GND pads sit on the MatrixPortal (Adafruit's guide puts the QT connector on the USB-C edge and the A1 to A4 pads along the bottom, with no dimensions), the direction the QT plug enters on both boards, and the cable diameters. Adafruit's board file gives the MatrixPortal as 63.5 × 44.45 mm with the USB-C port low on its edge; the model is 66 × 45.8 with the port centred. Not corrected here. The routes do not model the plugs, the quick-disconnects or the inline connector, and they show a tidy lay with no slack.

Sketch audit (mechanical-engineer-skills 1.2.4): `assembly.scasm` is flagged for the three cable bodies, which SolidCraft only makes in the top assembly and which have no sketch by construction. `usb_c_panel_mount_flanged.scprt` (eight primitives) and `tower_rear_cover.scprt` (twelve points fixed by expressions, no driving dimension) fail as they did before this work.

Not checked: physical fit, strength, any slicer preview.
