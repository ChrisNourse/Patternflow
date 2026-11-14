// ═══════════════════════════════════════════════════════════
// Patternflow - board runtime hooks
//
// The two calls patternflow.ino makes into the board layer:
//
//   PFBoard::begin()       in setup(), right after initDisplay()
//   PFBoard::loop(frame)   every frame, next to PFFeatures::loop(), before
//                          readInputFrame() - so a polled encoder backend has
//                          fresh counts for the frame that reads them
//
// On the stock PCB both are empty inline functions and compile to nothing.
// Everything else a variant board does (seesaw polling, NeoPixels, the
// randomizer button, onboard Up/Down buttons) hangs off these two, so the
// sketch never names any of it.
//
// Included by patternflow.ino after the pattern registry and the HTTP
// modules, because the randomizer and the Up/Down buttons queue a pattern
// switch through the sketch's own select queue.
//
// License: MIT
// ═══════════════════════════════════════════════════════════
#pragma once

#if PF_NEOROTARY_LEDS && PF_ENCODER_BACKEND == PF_ENC_SEESAW
#include "pf_neorotary_leds.h"
#else
#undef PF_NEOROTARY_LEDS
#define PF_NEOROTARY_LEDS 0
#endif

#if PF_RANDOM_BTN_PIN >= 0
#include "pf_randomizer.h"
#endif

namespace PFBoard {

#if BOARD_BTN_UP_PIN >= 0 || BOARD_BTN_DOWN_PIN >= 0
#define PF_BOARD_HAS_STEP_BUTTONS 1
// Onboard prev/next buttons step the pattern directly, no SELECT mode
// needed, so the board is usable with no encoders at all. Same gate as the
// knobs: ignored in menus and while asleep.
inline Button btnUp, btnDown;

inline void stepPattern(int dir, int current) {
#if PF_PATTERNS_HTTP_ENABLED
  if (NUM_PATTERNS <= 0) return;
  int c = (current >= 0) ? current : 0;
  for (int guard = 0; guard < NUM_PATTERNS; guard++) {
    c = ((c + dir) % NUM_PATTERNS + NUM_PATTERNS) % NUM_PATTERNS;
    if (!patterns[c].hidden) {
      if (c != current) PatternflowPatternsHttp::pendingSelectIdx = c;
      return;
    }
  }
#else
  (void)dir; (void)current;
#endif
}
#else
#define PF_BOARD_HAS_STEP_BUTTONS 0
#endif

inline void begin() {
#if PF_ENCODER_BACKEND == PF_ENC_SEESAW
  PFSeesaw::begin();
#endif
#if PF_BOARD_HAS_STEP_BUTTONS
#if BOARD_BTN_UP_PIN >= 0
  btnUp.begin(BOARD_BTN_UP_PIN);
#endif
#if BOARD_BTN_DOWN_PIN >= 0
  btnDown.begin(BOARD_BTN_DOWN_PIN);
#endif
#endif
#if PF_RANDOM_BTN_PIN >= 0
  PFRandomizer::begin();
#endif
#if PATTERNFLOW_BOARD != BOARD_PATTERNFLOW_PCB
  Serial.printf("[BOARD] %s, panel %dx%d\n", PF_BOARD_NAME, PANEL_RES_W, PANEL_RES_H);
#endif
}

inline void loop(const PFFeatureFrame& frame) {
  (void)frame;
#if PF_ENCODER_BACKEND == PF_ENC_SEESAW
  PFSeesaw::poll();
#endif
#if PF_BOARD_HAS_STEP_BUTTONS
  {
    bool up = false, down = false;
#if BOARD_BTN_UP_PIN >= 0
    up = btnUp.pressed();
    btnUp.clicked();
#endif
#if BOARD_BTN_DOWN_PIN >= 0
    down = btnDown.pressed();
    btnDown.clicked();
#endif
    int dir = (up ? 1 : 0) - (down ? 1 : 0);
    if (dir != 0 && frame.running && !frame.chromeVisible &&
        !PatternflowSleep::isSleeping() && !PFFeatures::patternClaimed() && !loadInFlight) {
      stepPattern(dir, frame.patternIndex);
    }
  }
#endif
#if PF_RANDOM_BTN_PIN >= 0
  PFRandomizer::loop(frame);
#endif
#if PF_NEOROTARY_LEDS
  PFNeoRotary::loop(frame);
#endif
}

}  // namespace PFBoard
