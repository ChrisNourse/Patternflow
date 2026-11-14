// ═══════════════════════════════════════════════════════════
// Patternflow board profile: Adafruit MatrixPortal S3 (product 5778)
// License: MIT
// ═══════════════════════════════════════════════════════════
//
// Selected with PATTERNFLOW_BOARD == BOARD_MATRIXPORTAL_S3 (src/boards/pf_board.h).
//
// The MatrixPortal S3 is an ESP32-S3 with 8 MB flash and 2 MB QSPI PSRAM (not
// the 16 MB / 8 MB OPI of the DevKit) and the HUB75 connector wired on the
// board, so it plugs straight into the panel's input socket.
//
// Tested target: one 64x32 P5 panel with FM6126A-family drivers (320x160 mm),
// the Adafruit I2C Quad Rotary Encoder breakout (product 5752, "NeoRotary 4")
// on the STEMMA QT port, and a momentary arcade button (Sanwa OBSF-30) to GND
// on A2 as the randomizer.
//
// Every value below is #ifndef-guarded, so features/overrides.h (or a -D flag)
// can still change any single one of them.
//
// PlatformIO:  pio run -e matrixportal_s3
// Arduino IDE: features/overrides.h -> #define PATTERNFLOW_BOARD BOARD_MATRIXPORTAL_S3,
//              ESP32S3 Dev Module, 8MB flash, QSPI PSRAM, USB CDC On Boot
//              Enabled, partitions/app3M_fat1M_8MB.csv as partitions.csv, and
//              the "Adafruit seesaw Library". Details: src/boards/README.md.
#pragma once

#define PF_BOARD_NAME "Adafruit MatrixPortal S3"

// ── Panel geometry: one 64x32 module ───────────────────────────────────
// A board-local geometry id (pf_board.h); config.h skips its own table when
// PANEL_PHYS_W is already defined. Patterns follow PANEL_RES_W/H. Loadable
// .pfm modules must be BUILT for 64x32 (-DPF_PANEL_W=64 -DPF_PANEL_H=32): the
// loader rejects a module whose panel size differs from the firmware's.
#ifndef PANEL_GEOMETRY
#define PANEL_GEOMETRY PF_BOARD_GEOM_64x32_SINGLE
#endif
#if PANEL_GEOMETRY == PF_BOARD_GEOM_64x32_SINGLE
#define PANEL_PHYS_W 64
#define PANEL_PHYS_H 32
#define PANEL_CHAIN  1
#define PANEL_RES_W  64
#define PANEL_RES_H  32
#endif

// 50%: modest current on USB power. K1 long-press + turn to change it.
#ifndef DEFAULT_BRIGHTNESS
#define DEFAULT_BRIGHTNESS 128
#endif

// ── Panel driver IC ────────────────────────────────────────────────────
// The common 64x32 P5 panels use FM6126A-family chips that need their
// register-init sequence on EVERY cold power-up or they stay dark. A plain
// SHIFTREG config only appears to work right after a warm reset (the chips
// keep the previous init), then goes dark the first time power is fully cut.
// PANEL_HIGHREFRESH is config.h's name for that init. Set PANEL_STANDARD for
// a genuine 74HC595 panel.
#ifndef PANEL_PROFILE
#define PANEL_PROFILE PANEL_HIGHREFRESH
#endif

// ── HUB75 pins (fixed by the board) ────────────────────────────────────
#ifndef R1_PIN
#define R1_PIN  42
#define G1_PIN  41
#define B1_PIN  40
#define R2_PIN  38
#define G2_PIN  39
#define B2_PIN  37
#define PIN_A   45
#define PIN_B   36
#define PIN_C   48
#define PIN_D   35
#define PIN_E   21
#define LAT_PIN 47
#define OE_PIN  14
#define CLK_PIN 2
#endif

// ── Display timing (core_display.h) ────────────────────────────────────
// Brought up on the 64x32 P5 panel with the earlier HUB75 library: stable at
// the "HZ_10M" setting (which is really 8 MHz - see core_display.h), flickery
// at 16 MHz; latch blanking 1; no forced minimum refresh. The vendored driver
// in src/hub75 now pads every frame to 300 Hz and picks its bit-plane chain by
// brightness, so the refresh floor no longer costs colour depth either way.
// Caveat from src/hub75/VENDORED.md ("The blit must stay slower than the
// scan"): at 64 px wide and 8 MHz the scan's row time (~96 us) is longer than
// the blit's (~55 us), the case that document says can tear. If you see
// tearing on fast motion, try PF_DISP_I2S_SPEED HUB75_I2S_CFG::HZ_15M.
#ifndef PF_DISP_I2S_SPEED
#define PF_DISP_I2S_SPEED   HUB75_I2S_CFG::HZ_10M
#endif
#ifndef PF_DISP_LATCH_BLANK
#define PF_DISP_LATCH_BLANK 1
#endif
#ifndef PF_DISP_MIN_REFRESH
#define PF_DISP_MIN_REFRESH 0     // 0 = leave the driver's default
#endif

// ── Overlays ───────────────────────────────────────────────────────────
// The stock screens are laid out for a 64x128 portrait view. On 64x32 they
// draw landscape (64 wide, like stock portrait) with compact layouts.
#ifndef PF_OVERLAY_COMPACT
#define PF_OVERLAY_COMPACT 1
#endif
#ifndef PF_OVERLAY_ROTATION
#define PF_OVERLAY_ROTATION 0
#endif

// ── Encoders: Adafruit I2C Quad Rotary Encoder breakout (5752) ─────────
// On the STEMMA QT connector (GPIO16 SDA / GPIO17 SCL). The onboard LIS3DH
// accelerometer shares the bus at 0x19; the breakout's default is 0x49.
#ifndef PF_ENCODER_BACKEND
#define PF_ENCODER_BACKEND PF_ENC_SEESAW
#endif
#ifndef PF_SEESAW_I2C_SDA
#define PF_SEESAW_I2C_SDA 16
#endif
#ifndef PF_SEESAW_I2C_SCL
#define PF_SEESAW_I2C_SCL 17
#endif
#ifndef PF_SEESAW_ADDR
#define PF_SEESAW_ADDR 0x49
#endif

#if PF_ENCODER_BACKEND == PF_ENC_SEESAW
// No GPIO encoders. The push-switches are "virtual pins" the seesaw backend
// resolves from its I2C cache (pf_encoders_seesaw.h), so core_encoders.h's
// Button machinery (debounce, click, long press) is reused unchanged.
#define PF_SEESAW_VPIN_BASE 100
#define ENC1_A  -1
#define ENC1_B  -1
#define ENC1_SW (PF_SEESAW_VPIN_BASE + 0)
#define ENC2_A  -1
#define ENC2_B  -1
#define ENC2_SW (PF_SEESAW_VPIN_BASE + 1)
#define ENC3_A  -1
#define ENC3_B  -1
#define ENC3_SW (PF_SEESAW_VPIN_BASE + 2)
#define ENC4_A  -1
#define ENC4_B  -1
#define ENC4_SW (PF_SEESAW_VPIN_BASE + 3)

// The breakout's four NeoPixels, one per knob (pf_neorotary_leds.h). Off by
// default: they sit under the encoder bodies, so even at full level only a
// faint underglow shows (tried on hardware). Set to 1 to drive them.
#ifndef PF_NEOROTARY_LEDS
#define PF_NEOROTARY_LEDS 0
#endif
#endif

// ── Randomizer button ──────────────────────────────────────────────────
// A2 = GPIO9, on the 8-pin header (TX RX A1 A2 A3 A4 3V GND) and free on this
// board: not HUB75, not I2C (16/17), not the
// Up/Down buttons (6/7), NeoPixel (4), status LED (13), LIS3DH INT (15) or the
// boot strap (0). A0 (GPIO12) is only on the 3-pin JST socket and A1 (GPIO3) is
// a strapping pin, so the default is A2. Wire the arcade button's COM tab to
// GND and its NO tab to A2.
#ifndef PF_RANDOM_BTN_PIN
#define PF_RANDOM_BTN_PIN 9
#endif

// ── Onboard Up/Down buttons: previous / next pattern ───────────────────
#ifndef BOARD_BTN_UP_PIN
#define BOARD_BTN_UP_PIN 6
#endif
#ifndef BOARD_BTN_DOWN_PIN
#define BOARD_BTN_DOWN_PIN 7
#endif
