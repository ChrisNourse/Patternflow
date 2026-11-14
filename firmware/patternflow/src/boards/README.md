# Board profiles

Patternflow can be built for hardware other than the stock Patternflow PCB. A
**board profile** is a header in this directory that sets the hardware values
(pins, panel geometry and driver, display timing, encoder backend, extra inputs)
that `config.h` would otherwise default. One switch picks the board:
`PATTERNFLOW_BOARD`.

| `PATTERNFLOW_BOARD` | Hardware | Profile |
|---|---|---|
| `BOARD_PATTERNFLOW_PCB` (default) | Official Patternflow PCB (ESP32-S3 DevKit N16R8), 128x64 | `board_patternflow_pcb.h` (defines nothing: the stock build compiles exactly what `config.h` says) |
| `BOARD_MATRIXPORTAL_S3` | [Adafruit MatrixPortal S3](https://www.adafruit.com/product/5778), 64x32 FM6126A panel, [I2C Quad Rotary Encoder](https://www.adafruit.com/product/5752), arcade button | `board_matrixportal_s3.h` |

## Selecting a board

**PlatformIO (recommended):**

```bash
cd firmware/patternflow
pio run -e matrixportal_s3              # → .pio/build/matrixportal_s3/matrixportal_s3.bin
pio run -e matrixportal_s3 -t upload
```

The env sets `-DPATTERNFLOW_BOARD=BOARD_MATRIXPORTAL_S3`, the 8 MB flash, the
`qio_qspi` memory type (the MatrixPortal's 2 MB PSRAM is quad SPI, not the
DevKit's octal), `partitions/app3M_fat1M_8MB.csv` (two 3 MB OTA slots, as on the
16 MB table; the stock app is about 1.1 MB) and the Adafruit seesaw library.
The stock `firmware` env gains no dependency.

An edition works the same way: copy `firmware/bundles/<name>/*.h` into
`features/` and run the `matrixportal_s3` env. The env's `-D` wins over the
bundle's `overrides.h`, which does not set a board.

**Arduino IDE:** create `features/overrides.h` (gitignored) with

```cpp
#define PATTERNFLOW_BOARD BOARD_MATRIXPORTAL_S3
```

then pick **ESP32S3 Dev Module**, Flash Size **8MB**, PSRAM **QSPI PSRAM**, USB CDC
On Boot **Enabled**, and a partition scheme with two OTA app slots of at least
3 MB and a FAT partition labelled `ffat` (copy `partitions/app3M_fat1M_8MB.csv`
into the sketch folder as `partitions.csv` to use exactly the PlatformIO layout).
Install **Adafruit seesaw Library** (it pulls in Adafruit BusIO).

Flashing either layout replaces Adafruit's TinyUF2 bootloader layout, so the
double-tap-reset UF2 drive is gone afterwards. The ESP32-S3 ROM bootloader
(hold **BOOT**, tap **RESET**) is always there for USB flashing.

Any single value in a profile can still be changed from `features/overrides.h`:
every define in a profile, and every hardware default in `config.h`, is
`#ifndef`-guarded.

## MatrixPortal S3 wiring

**Panel.** The MatrixPortal plugs into the panel's HUB75 **input** socket. Power
the panel from its own 5 V supply (a 64x32 P5 panel can draw 2 A or more at full
white); the profile starts at 50 % brightness.

**Quad rotary encoder breakout (5752).** One STEMMA QT / Qwiic cable from the
MatrixPortal's STEMMA QT port (GPIO16 SDA, GPIO17 SCL, 3.3 V) to the breakout.
Leave its address jumpers open (0x49). Knob positions on the breakout map to
K1-K4 in the breakout's own encoder order 0-3. If a knob counts backwards, flip
it on the `/knobs` console page (per knob) or set `INVERT_ENCODER 1`.

| Breakout | Patternflow | Seesaw pin |
|---|---|---|
| Encoder 0 + switch | K1 (brightness on long-press) | switch 12 |
| Encoder 1 + switch | K2 (NETWORK on long-press) | switch 14 |
| Encoder 2 + switch | K3 (KNOB MAP on long-press) | switch 17 |
| Encoder 3 + switch | K4 (SELECT on long-press) | switch 9 |
| NeoPixels | one per knob | 18 |

One seesaw count is one detent and becomes one click at the default `/knobs`
step setting (4); setting a knob to 2 or 1 there doubles or quadruples it.

**Randomizer button (Sanwa OBSF-30 or any momentary switch).** The microswitch's
**COM** tab to **GND**, its **NO** tab to **A2** (GPIO9) on the MatrixPortal's
8-pin header (TX RX A1 A2 A3 A4 3V GND). A0 is only on the 3-pin JST socket. No resistor: the pin uses the internal pull-up. Change the pin with
`PF_RANDOM_BTN_PIN`; `-1` removes the feature.

- Short press: a random visible pattern (never the current one) and random
  values for all four knob parameters.
- Long press (0.7 s): new random values for the four knob parameters on the
  current pattern.

It acts only where knob input acts: in RUNNING mode with no menu or brightness
bar up, not asleep, not while a show claims the pattern. Presses closer than
0.6 s, or made while a pattern is still loading, are ignored.

The values go through the absolute parameter bus (`src/core_bus.h`), the path the
console's sliders and a show use, so each lands inside that parameter's own range
via `PFParams`. The hold is released a few frames later; the parameter stays
where it was put and the knobs take it from there.

**Onboard buttons.** Up / Down (GPIO6 / GPIO7) step to the next / previous pattern.

**NeoRotary LEDs (off by default).** The breakout's LEDs sit under the encoder
bodies and show only as a faint underglow, so `PF_NEOROTARY_LEDS` defaults to 0
on this board; define it as 1 to drive them. With the feature on: Each LED's hue is its knob's parameter position (blue at the
bottom of the range, red at the top) and flares while the knob turns; amber with
K4 breathing in SELECT, dim white on a menu screen, a rainbow chase on randomize,
off while asleep. Brightness follows the panel's, capped by `PF_NEOROTARY_MAX`.
The position is read from the bus when something holds the knob, from the lane
when audio drives it, and otherwise estimated from the clicks (two turns per full
range). It resets to the middle on a pattern change, because a pattern's own
default is not visible outside it. LED writes happen only on a change, at most
20 times a second, and never in the same loop pass as an encoder poll.

**Loadable patterns.** A `.pfm` module is built for one panel size, and the loader
refuses another. Build modules for this panel with

```bash
PF_MODULE_PANEL=64x32 python firmware/toolchain/build_module.py --all
```

Modules from the 128x64 packs on patternflow.work do not install on a 64x32 board.

## Files

Variant-owned (this directory; upstream never edits them):

| File | What it does |
|---|---|
| `pf_board.h` | Board and backend ids, `PATTERNFLOW_BOARD` default, includes the profile, defaults for the board-only knobs |
| `board_patternflow_pcb.h` | Stock profile (name only) |
| `board_matrixportal_s3.h` | MatrixPortal S3 profile |
| `pf_encoders_seesaw.h` | Seesaw encoder backend and NeoPixel transport; the only code that talks to the breakout |
| `pf_neorotary_leds.h` | LED colours |
| `pf_randomizer.h` | Randomizer button |
| `pf_board_runtime.h` | `PFBoard::begin()` / `PFBoard::loop()`, Up/Down buttons |
| `pf_compact_ui.h` | 64x32 layouts of the info screens, notices and SELECT overlay |
| `../../partitions/app3M_fat1M_8MB.csv` | 8 MB partition table |

Upstream files that carry a hook. Each change is mechanical and is a no-op on the
stock build (the stock `firmware` image is the same size as main's, and differs from it only in build timestamps):

| File | Hook |
|---|---|
| `config.h` | `#include "src/boards/pf_board.h"` after `features/overrides.h`; `#ifndef` guards around the geometry table, `PANEL_PROFILE`, the HUB75 pin block, the encoder pin block, `INVERT_ENCODER`, `DEFAULT_BRIGHTNESS` |
| `src/core_display.h` | `PF_DISP_I2S_SPEED` / `PF_DISP_MIN_REFRESH` / `PF_DISP_LATCH_BLANK`, defaulting to the stock values |
| `src/core_encoders.h` | Backend include after `encPos`; `PF_BUTTON_BEGIN` / `PF_BUTTON_READ` in `Button`; GPIO block of `initEncoders()` behind `PF_ENCODER_BACKEND` |
| `patternflow.ino` | Two includes, `PFBoard::begin()` after `initDisplay()`, `PFBoard::loop(frame)` after `PFFeatures::loop(frame)`, one `PF_COMPACT_SCREEN(...)` line at the top of each of the eight screen functions |
| `platformio.ini` | `[env:matrixportal_s3]` appended |
| `../toolchain/build_module.py` | `PF_MODULE_PANEL` environment variable for the module panel size |

## Merging upstream

1. `git merge upstream/main`. Conflicts can only be in the six files above, and
   only on the hooked lines.
2. Re-apply a hook by its description in the table above. The `#ifndef` guards wrap
   whole blocks; if upstream adds a value to a guarded block, it is inside the guard
   and the profile may need it too.
3. Check the things the compiler does not:
   - `grep -n "setRotation(1)" patternflow.ino`: a new screen function needs its own
     `PF_COMPACT_SCREEN` line and a layout in `pf_compact_ui.h`. When upstream adds a
     line to an existing screen, add it to the compact layout as well.
   - New hard-coded pins or panel values in `config.h` / `core_display.h`: guard them
     and set them in the profile.
   - Changes to `PFFeatureFrame`, `core_bus.h`, `PatternflowPatternsHttp::pendingSelectIdx`
     or the `Button` struct, which the board files use.
4. Build both envs: `pio run -e firmware` must match main's size, and
   `pio run -e matrixportal_s3` must compile.
