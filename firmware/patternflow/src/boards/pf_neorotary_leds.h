// ═══════════════════════════════════════════════════════════
// Patternflow - NeoRotary LEDs
// The four NeoPixels on the Adafruit quad rotary breakout (5752), one per knob.
//
// Included from pf_board_runtime.h when PF_NEOROTARY_LEDS is 1. Decides the
// colours only; every byte goes out through PFSeesaw::writePixels(), on the
// frame task, so the LEDs share the encoder poll's bus discipline: a write is
// never stacked on a poll in the same loop iteration, is sent only when a
// colour changed, and at most PF_NEOROTARY_HZ times a second.
//
// What they show:
//   running       each LED's hue is that knob's parameter position, blue at
//                 the bottom of the range to red at the top; a knob being
//                 turned flares brighter for a moment
//   SELECT mode   amber; K4 (the browse knob) breathes
//   menu screens  dim white (NETWORK, KNOB MAP, UPDATE, brightness bar)
//   randomize     a short rainbow chase
//   asleep        off
//
// "Parameter position" is what the firmware can know from outside the
// pattern: the held value when the absolute bus holds the knob (randomizer,
// console, show), the lane value when audio/weather drives it, otherwise an
// estimate integrated from the knob's clicks at the shared rate of two turns
// per full range (PF_SHARED_DETENTS_PER_TURN x PF_SHARED_TURNS_PER_FULL_RANGE),
// reset to mid-range when the pattern changes. A pattern's own private
// parameter is not readable, so after a pattern switch the LEDs start at the
// middle, not at the pattern's default.
//
// Overall level follows the panel brightness, capped at PF_NEOROTARY_MAX.
//
// License: MIT
// ═══════════════════════════════════════════════════════════
#pragma once

#ifndef PF_NEOROTARY_HZ
#define PF_NEOROTARY_HZ 20
#endif
// Per-channel ceiling (0-255). The breakout's LEDs sit under the encoder
// bodies, so what shows is underglow and it needs the full range. Full white
// on all four draws ~240 mA; the colours used here light one or two channels.
#ifndef PF_NEOROTARY_MAX
#define PF_NEOROTARY_MAX 255
#endif
#ifndef PF_NEOROTARY_MIN
#define PF_NEOROTARY_MIN 24
#endif

extern uint8_t currentBrightness;   // patternflow.ino

namespace PFNeoRotary {

constexpr float UNITS_PER_CLICK =
    1000.0f / (float)(PF_SHARED_DETENTS_PER_TURN * PF_SHARED_TURNS_PER_FULL_RANGE);
constexpr uint32_t TOUCH_FLARE_MS = 350;
constexpr uint32_t CHASE_MS = 700;

inline float estimate[4] = {500, 500, 500, 500};
inline long lastClicks[4] = {0, 0, 0, 0};
inline uint32_t touchedAtMs[4] = {0, 0, 0, 0};
inline uint32_t chaseAtMs = 0;
inline bool chaseOn = false;
inline int lastPattern = -2;
inline bool started = false;
inline uint32_t lastSendMs = 0;
inline uint32_t shown[4] = {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF};

// The randomizer tells us what it set, so the LEDs show it exactly.
inline void setValue(int i, uint16_t v) {
  if (i >= 0 && i < 4) estimate[i] = (float)v;
}
inline void celebrate(uint32_t now) {
  chaseOn = true;
  chaseAtMs = now;
}

inline uint32_t scale(uint8_t r, uint8_t g, uint8_t b, int level) {
  return ((uint32_t)((r * level) / 255) << 16) | ((uint32_t)((g * level) / 255) << 8) |
         (uint32_t)((b * level) / 255);
}

// h in 0..1, full saturation and value.
inline void hue(float h, uint8_t* r, uint8_t* g, uint8_t* b) {
  h -= floorf(h);
  float x = h * 6.0f;
  int s = (int)x;
  float f = x - (float)s;
  uint8_t up = (uint8_t)(f * 255.0f), dn = (uint8_t)((1.0f - f) * 255.0f);
  switch (s % 6) {
    case 0: *r = 255; *g = up;  *b = 0;   break;
    case 1: *r = dn;  *g = 255; *b = 0;   break;
    case 2: *r = 0;   *g = 255; *b = up;  break;
    case 3: *r = 0;   *g = dn;  *b = 255; break;
    case 4: *r = up;  *g = 0;   *b = 255; break;
    default: *r = 255; *g = 0;  *b = dn;  break;
  }
}

inline void loop(const PFFeatureFrame& frame) {
  const uint32_t now = millis();
  const bool sleeping = PatternflowSleep::isSleeping();
  const bool handsOn = frame.running && !frame.chromeVisible && !sleeping;

  // Track every frame, even when nothing is sent, so no click is missed.
  if (frame.patternIndex != lastPattern) {
    lastPattern = frame.patternIndex;
    for (int i = 0; i < 4; i++) estimate[i] = 500.0f;
  }
  for (int i = 0; i < 4; i++) {
    long c = getClicks(i);
    long d = started ? c - lastClicks[i] : 0;
    lastClicks[i] = c;
    if (d != 0 && handsOn) {
      estimate[i] = constrain(estimate[i] + (float)d * UNITS_PER_CLICK, 0.0f, 1000.0f);
      touchedAtMs[i] = now;
    }
    if (PatternflowBus::isHeld(i)) {
      estimate[i] = (float)PatternflowBus::heldValue(i);
    } else if (PatternflowBus::laneIsActive(i)) {
      estimate[i] = constrain(PatternflowBus::laneAt(i), 0.0f, 1.0f) * 1000.0f;
    }
  }
  started = true;

  if ((uint32_t)(now - lastSendMs) < (1000u / PF_NEOROTARY_HZ)) return;

  const int level = PF_NEOROTARY_MIN +
                    ((PF_NEOROTARY_MAX - PF_NEOROTARY_MIN) * (int)currentBrightness) / 255;
  uint32_t want[4];
  if (sleeping) {
    for (int i = 0; i < 4; i++) want[i] = 0;
  } else if (chaseOn && (uint32_t)(now - chaseAtMs) < CHASE_MS) {
    float t = (float)(now - chaseAtMs) / (float)CHASE_MS;
    for (int i = 0; i < 4; i++) {
      uint8_t r, g, b;
      hue(t * 2.0f + i * 0.25f, &r, &g, &b);
      want[i] = scale(r, g, b, min(255, level * 2));
    }
  } else if (!frame.running) {
    // SELECT: amber, the browse knob (K4) breathing.
    float breathe = 0.5f + 0.5f * sinf((float)(now % 1600) * (TWO_PI / 1600.0f));
    for (int i = 0; i < 4; i++) {
      int l = (i == 3) ? (int)(level * (0.35f + 0.65f * breathe)) : level / 4;
      want[i] = scale(255, 120, 0, l);
    }
  } else if (frame.chromeVisible) {
    for (int i = 0; i < 4; i++) want[i] = scale(255, 255, 255, level / 3);
  } else {
    chaseOn = false;
    for (int i = 0; i < 4; i++) {
      uint8_t r, g, b;
      hue(0.66f * (1.0f - estimate[i] / 1000.0f), &r, &g, &b);   // blue -> red
      bool flare = touchedAtMs[i] && (uint32_t)(now - touchedAtMs[i]) < TOUCH_FLARE_MS;
      want[i] = scale(r, g, b, flare ? min(255, level * 2) : level);
    }
  }
  if (PFSeesaw::writePixels(want, shown)) lastSendMs = now;
}

}  // namespace PFNeoRotary
