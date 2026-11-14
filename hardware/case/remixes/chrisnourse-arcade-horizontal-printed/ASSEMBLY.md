# Assembly and service guide — arcade horizontal enclosure

This guide covers printing, fastening, the build order and how to get back in to fix things. Nothing here has been built yet: it is the intended procedure from the CAD model. Left and right mean as seen from the front.

![Exploded view from the front](images/exploded-front.png)

## 1. Print

Every STL is already in print orientation. No part needs supports.

| Part | Face on the bed | Why this way up | Things to watch |
|---|---|---|---|
| `fit_coupon` | deck face | same orientation as the tower's deck and front wall | print it first |
| `display_frame` | rear wall | the bosses, ribs and walls all grow straight up; the rear wall gets the smooth bed finish | 327 × 167 mm footprint; the six screw counterbores each have a 0.2 mm bridge layer that the screw pushes through; one 24 mm bridge over the cable slot |
| `control_tower` | deck (top) | deck and walls are continuous layers, so a slam compresses the walls instead of peeling them | 182 mm tall on a 70 × 77 mm base; the encoder, joint and insert holes are horizontal and small (Ø3.4–7.5 mm) |
| `tower_rear_cover` | outer face | countersinks open onto the bed | flat plate, 3 mm |
| `left_foot` | desk face | counterbores open onto the bed | 0.2 mm bridge layers in the two counterbores |
| `knob` × 4 | top face | thin top skin prints flat on the bed | translucent filament |

Settings assumed: 0.4 mm nozzle, 0.20 mm layers, 4 walls, 15–20 % infill, PLA or PETG.

## 2. Check the coupon

Before printing the large parts, confirm these on `fit_coupon`:

1. The OBSF-30 snaps into the hole and its latches hold on the 3 mm land.
2. An encoder's bushing passes the 2.5 mm wall and the nut and washer engage fully.
3. An M3 insert presses cleanly into the pilot.

Then check the panel itself against the table in the README ("Measure before you print the big parts").

## 3. Fastener map

Every fastener, what it threads into, and how you reach it.

| # | Joint | Qty | Fastener | Threads into | Driven from | Tool |
|---|---|---:|---|---|---|---|
| F1 | Panel to frame | 6 | M3 × 10 socket head | the panel's own M3 sockets | the rear of the frame, in 17 mm deep counterbores | 2.5 mm hex driver |
| F2 | Tower to frame | 4 | M3 × 8 socket head | inserts in the frame's tower-side wall | outside the tower, through the four Ø6.5 mm holes in its outer wall | 2.5 mm hex driver, shaft ≥ 75 mm |
| F3 | Foot to frame | 2 | M3 × 8 socket head | inserts in the frame's bottom wall | below | 2.5 mm hex driver |
| F4 | Tower rear cover | 4 | M3 × 8 countersunk | inserts in the tower's rear posts | the rear | 2 mm hex key |
| F5 | Encoder board to tower | 4 | the encoders' own nuts and washers | the encoder bushings | the front | nut driver |
| F6 | Button to tower | — | snap-in latches | the 3 mm deck land | the top | none |
| F7 | Knobs | 4 | push fit | the D shafts | the front | none |

Heat-set inserts (10): four in the frame's tower-side wall (pressed in from the outside face), two in the frame's bottom wall, four in the tower's rear posts.

## 4. Build

### 4.1 Inserts

1. Frame: press four inserts into the tower-side outer face and two into the bottom wall at the left end.
2. Tower: press four inserts into the rear faces of the two rear corner posts.

All ten pilots are open to the outside of their part, so the iron goes straight in.

### 4.2 Tower subassembly (on the bench)

1. **Encoder board.** Pass the board in through the open rear, encoders first. Push the four bushings through the front wall. Fit the washers and nuts from the front and tighten them.
2. **QT cable.** Plug the STEMMA QT cable into the board and leave the free end hanging out of the rear.
3. **Button.** Push the two switch leads down through the deck hole, connect them to the switch tabs, and snap the OBSF-30 into the deck.
4. **Knobs.** Push the four knobs onto the shafts.

### 4.3 Frame, foot and tower

1. **Foot.** Screw the foot under the left end of the frame with 2 × M3 × 8 from below (F3).
2. **Tower.** Key the tower's tongue into the slot in the frame's right-hand wall.
3. **Joint screws.** Put each M3 × 8 on the tip of the hex driver, pass it through an access hole in the tower's outer wall, across the tower, and into the frame insert (F2). Four screws.

### 4.4 Cables

Feed these from the tower through the tongue into the frame, in this order:

1. the QT cable (its plug is the smallest);
2. the two button leads;
3. the USB-C plug, last. The hole is 19.6 × 11.6 mm.

### 4.5 Panel

1. Plug the MatrixPortal onto the panel's HUB75 input and connect the panel's power leads to it.
2. Lower the panel into the frame from the front until it sits on the six bosses.
3. From the rear, drive 6 × M3 × 10 into the panel's sockets (F1). The first turn breaks through the thin printed bridge in each counterbore. Tighten until snug; the threads are brass in plastic.
4. Through the service window, plug in the QT cable and connect the button leads to **A0** and **GND**.
5. Push the USB-C plug into the MatrixPortal from the tower side.

### 4.6 Close up

1. Lay the USB-C cable in the notch at the bottom of the tower's rear cover and fit the cover with 4 × M3 × 8 countersunk (F4).
2. Stick the six bumpers into their recesses: four under the tower's corner posts, two under the foot.

## 5. Service

![Rear view with the tower cover off](images/service-access.png)

| Job | Steps | Fasteners undone |
|---|---|---:|
| Press RESET or BOOT, re-seat a cable on the MatrixPortal | reach through the service window | 0 |
| Replace a knob | pull it off | 0 |
| Replace the button or its microswitch | remove the tower rear cover; pull the two leads off the switch; press the two latches under the deck and push the button up and out | 4 |
| Replace the encoder board | remove the tower rear cover and the knobs; unplug the QT cable; undo the four nuts from the front; take the board out through the rear | 4 + 4 nuts |
| Replace the MatrixPortal or the panel | remove the tower rear cover and pull the USB-C plug back into the tower; unplug the QT cable and button leads through the service window; undo the six panel screws; lift the panel out of the front | 10 |
| Take the tower off | remove the tower rear cover; pull the cables back through the slot; undo the four joint screws through the access holes | 8 |
| Remove the foot | two screws from below | 2 |

Notes:

- **Button latches.** The Ø40 mm counterbore under the deck leaves about 5 mm around the button body. Turn the button so its two latches face left and right, and press them with a flat screwdriver from the rear opening.
- **Cable disconnects.** Every cable that crosses from the tower to the frame has a plug at one end: the QT cable at both ends, the button leads at the switch tabs, and the USB-C at the MatrixPortal. An inline 2-pin connector on the button leads lets the tower come off without reaching the MatrixPortal.
- **Rear opening.** The tower's opening is 46 mm wide and the full height of the tower. It is sized for tools and fingers, not a whole hand.

## 6. What changed from the first revision, and why

| First revision | Problem | Now |
|---|---|---|
| Closed tower, parts installed through the open bottom | the encoder board and its four M2.5 screws sat 105 mm up a 64 × 74 mm shaft; the button latches were inside a sleeve and could not be released | the whole rear of the tower opens; no sleeve, no standoffs; the encoder board hangs on its four bushing nuts |
| Joint screws driven from inside the frame before the panel went in | removing the tower meant removing the panel | screws driven from outside through access holes |
| Six clips on six inserts, plus a separate rear cover on six more | seven printed pieces, 12 screws and 12 inserts to hold and cover one panel | six screws into the panel's own sockets; frame and back are one part |
| Tower base plate with four screws under the bumpers | hidden fasteners, an extra part | tower is open at the bottom; bumpers sit on the corner posts |
| Tower built on the left | the README said right | geometry rebuilt with the tower on the right |
| 22 inserts, 26 screws, 7 different printed parts | — | 10 inserts, 16 screws, 5 different printed parts |
