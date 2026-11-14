// ═══════════════════════════════════════════════════════════
// Patternflow - board selection
//
// Included by config.h right after features/overrides.h and before any
// default is set, so a board profile can define the hardware values the rest
// of config.h then leaves alone (every one of them is #ifndef-guarded).
//
// PATTERNFLOW_BOARD is the ONLY switch. Set it from:
//   - Arduino IDE:  features/overrides.h  ->  #define PATTERNFLOW_BOARD BOARD_MATRIXPORTAL_S3
//   - PlatformIO:   pio run -e matrixportal_s3   (the env passes -DPATTERNFLOW_BOARD=...)
//
// The stock Patternflow PCB is the default, and its profile defines nothing:
// a stock build compiles exactly the values written in config.h, so this
// directory costs the stock firmware nothing and cannot drift from it.
//
// Everything a variant board needs lives in this directory (src/boards/).
// See src/boards/README.md for the list of upstream files that carry a hook.
//
// License: MIT
// ═══════════════════════════════════════════════════════════
#pragma once

// ── Board ids ───────────────────────────────────────────────────────────
#define BOARD_PATTERNFLOW_PCB 0   // official Patternflow PCB (ESP32-S3 DevKit N16R8), 128x64
#define BOARD_MATRIXPORTAL_S3 1   // Adafruit MatrixPortal S3 (product 5778), 64x32

// ── Encoder backends (PF_ENCODER_BACKEND) ───────────────────────────────
//   PF_ENC_GPIO    discrete encoders on GPIOs, ISR quadrature decode (stock)
//   PF_ENC_SEESAW  Adafruit I2C Quad Rotary Encoder breakout (product 5752)
//                  over I2C; see pf_encoders_seesaw.h
#define PF_ENC_GPIO   0
#define PF_ENC_SEESAW 1

// A panel geometry id outside the shared/constants.json range, so it can
// never collide with an upstream PANEL_GEOM_*. A profile that uses it
// defines PANEL_PHYS_W/H, PANEL_CHAIN and PANEL_RES_W/H itself; config.h's
// geometry table is skipped when PANEL_PHYS_W is already defined.
#define PF_BOARD_GEOM_64x32_SINGLE 101

#ifndef PATTERNFLOW_BOARD
#define PATTERNFLOW_BOARD BOARD_PATTERNFLOW_PCB
#endif

#if PATTERNFLOW_BOARD == BOARD_PATTERNFLOW_PCB
  #include "board_patternflow_pcb.h"
#elif PATTERNFLOW_BOARD == BOARD_MATRIXPORTAL_S3
  #include "board_matrixportal_s3.h"
#else
  #error "Unknown PATTERNFLOW_BOARD - pick one of the BOARD_* ids in src/boards/pf_board.h"
#endif

// ── Defaults for the board-only knobs (stock behaviour) ─────────────────
#ifndef PF_BOARD_NAME
#define PF_BOARD_NAME "Patternflow PCB"
#endif

#ifndef PF_ENCODER_BACKEND
#define PF_ENCODER_BACKEND PF_ENC_GPIO
#endif

// 1 = the info screens / notices / SELECT overlay use the compact layouts in
// pf_compact_ui.h (for panels shorter than the stock 64x128 portrait view).
#ifndef PF_OVERLAY_COMPACT
#define PF_OVERLAY_COMPACT 0
#endif
// Rotation the compact overlays draw in (0 = landscape, 1 = portrait).
#ifndef PF_OVERLAY_ROTATION
#define PF_OVERLAY_ROTATION 1
#endif

// Randomizer button (pf_randomizer.h): a momentary switch to GND, read with
// INPUT_PULLUP. -1 = not fitted (the stock PCB has none).
#ifndef PF_RANDOM_BTN_PIN
#define PF_RANDOM_BTN_PIN -1
#endif

// Onboard prev/next pattern buttons (switch to GND). -1 = absent.
#ifndef BOARD_BTN_UP_PIN
#define BOARD_BTN_UP_PIN -1
#endif
#ifndef BOARD_BTN_DOWN_PIN
#define BOARD_BTN_DOWN_PIN -1
#endif

// NeoPixels on the seesaw quad-encoder breakout (pf_neorotary_leds.h).
#ifndef PF_NEOROTARY_LEDS
#define PF_NEOROTARY_LEDS 0
#endif
