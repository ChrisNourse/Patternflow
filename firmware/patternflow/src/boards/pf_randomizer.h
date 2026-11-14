// ═══════════════════════════════════════════════════════════
// Patternflow - randomizer button
//
// One momentary switch to GND on PF_RANDOM_BTN_PIN (INPUT_PULLUP, debounced by
// core_encoders.h's Button). Included from pf_board_runtime.h when the pin
// is >= 0; the stock PCB has none and compiles none of this.
//
//   short press   jump to a random visible pattern (never the current one)
//                 and set all four knob parameters to random values
//   long press    reroll the four knob parameters on the current pattern
//
// Parameters are set through the absolute bus (src/core_bus.h), the same path
// the console's sliders, MQTT and a show use: PFParams::apply lands each value
// inside that parameter's own declared range (lerp / int / index / unit), so
// the randomizer never needs to know a pattern's ranges. A pattern that only
// reads knob deltas gets the move as clicks, as with any absolute writer.
//
// The hold is ours only for a moment: once the pattern has run a few frames
// with the values applied, the channels are released again. PFParams leaves
// the parameter where the absolute value put it, so nothing jumps - and the
// knobs, audio lanes and remote sets work exactly as before.
//
// Works only where knob input works: in RUNNING mode with no menu screen or
// brightness bar up, not asleep, not while a show (or other feature) claims
// the pattern, not while the console has the module evicted. Rate-limited so
// mashing the button cannot queue loads faster than they finish.
//
// License: MIT
// ═══════════════════════════════════════════════════════════
#pragma once

#ifndef PF_RANDOM_LONG_MS
#define PF_RANDOM_LONG_MS 700
#endif
#ifndef PF_RANDOM_MIN_GAP_MS
#define PF_RANDOM_MIN_GAP_MS 600
#endif

namespace PFRandomizer {

enum State : uint8_t { IDLE, WAIT_ACTIVE, HOLDING };

constexpr uint32_t WAIT_ACTIVE_TIMEOUT_MS = 8000;  // a heavy module's setup() can take seconds
constexpr uint32_t HOLD_MS = 150;
constexpr int HOLD_FRAMES = 5;

inline Button btn;
inline State state = IDLE;
inline int target = -1;
inline uint32_t stateAtMs = 0;
inline uint32_t lastActionMs = 0;
inline int holdFrames = 0;
inline uint16_t mine[4] = {0, 0, 0, 0};
inline bool ownHold[4] = {false, false, false, false};

inline void begin() {
  btn.begin(PF_RANDOM_BTN_PIN);
  Serial.printf("[RAND] randomizer button on GPIO%d\n", PF_RANDOM_BTN_PIN);
}

inline void releaseOwn() {
  for (int i = 0; i < 4; i++) {
    // Only if nobody else (a hand, the console, a show) has written since.
    if (ownHold[i] && PatternflowBus::isHeld(i) && PatternflowBus::heldValue(i) == mine[i]) {
      PatternflowBus::releaseAbsoluteNow(i);
    }
    ownHold[i] = false;
  }
}

inline void applyRandomParams(uint32_t now) {
  for (int i = 0; i < 4; i++) {
    uint16_t v = (uint16_t)(esp_random() % (PF_BUS_MAX + 1));
#if PF_NEOROTARY_LEDS
    // Seed the hold with where the knob appears to be, so a delta-only
    // pattern moves by the difference instead of not at all.
    if (!PatternflowBus::isHeld(i)) {
      PatternflowBus::applyRemoteParam(i, (long)PFNeoRotary::estimate[i]);
    }
    PFNeoRotary::setValue(i, v);
#else
    if (!PatternflowBus::isHeld(i)) PatternflowBus::applyRemoteParam(i, PF_BUS_MAX / 2);
#endif
    PatternflowBus::applyRemoteParam(i, v);
    mine[i] = v;
    ownHold[i] = true;
  }
  state = HOLDING;
  stateAtMs = now;
  holdFrames = 0;
  Serial.printf("[RAND] params %u %u %u %u\n", mine[0], mine[1], mine[2], mine[3]);
}

// A random visible pattern other than `current`, or -1 if there is none.
inline int pickPattern(int current) {
  int candidates = 0;
  for (int i = 0; i < NUM_PATTERNS; i++)
    if (i != current && !patterns[i].hidden) candidates++;
  if (candidates == 0) return -1;
  int n = (int)(esp_random() % (uint32_t)candidates);
  for (int i = 0; i < NUM_PATTERNS; i++) {
    if (i == current || patterns[i].hidden) continue;
    if (n-- == 0) return i;
  }
  return -1;
}

inline void loop(const PFFeatureFrame& frame) {
  const uint32_t now = millis();

  // Scan and consume every frame, so a press made in a menu cannot stay
  // latched and fire after the menu closes.
  btn.pressed();
  const bool click = btn.clicked();
  const bool hold = btn.longPressed(PF_RANDOM_LONG_MS);

  const bool usable = frame.running && !frame.chromeVisible &&
                      !PatternflowSleep::isSleeping() && !PFFeatures::patternClaimed() &&
                      !PatternflowPatternsHttp::isConsolePaused();

  // Finish whatever is in flight.
  if (state == WAIT_ACTIVE) {
    if (frame.patternIndex != target || (uint32_t)(now - stateAtMs) > WAIT_ACTIVE_TIMEOUT_MS) {
      state = IDLE;   // superseded (knob, console, show) or never loaded
    } else if (activePatternIdx == target && !loadInFlight) {
      applyRandomParams(now);
    }
  } else if (state == HOLDING) {
    if (usable) holdFrames++;
    if (frame.patternIndex != target && target >= 0) {
      releaseOwn();   // somebody switched away: our values must not follow
      state = IDLE;
    } else if (holdFrames >= HOLD_FRAMES && (uint32_t)(now - stateAtMs) >= HOLD_MS) {
      releaseOwn();
      state = IDLE;
    }
  }

  if (!(click || hold) || !usable || loadInFlight) return;
  if ((uint32_t)(now - lastActionMs) < PF_RANDOM_MIN_GAP_MS) return;
  if (state != IDLE) return;
  lastActionMs = now;

#if PF_NEOROTARY_LEDS
  PFNeoRotary::celebrate(now);
#endif

  int next = click ? pickPattern(frame.patternIndex) : -1;
  if (next >= 0) {
#if PF_PATTERNS_HTTP_ENABLED
    // The sketch's own "select this pattern" queue (GET /api/patterns/select
    // uses it): loop() activates it this frame, shows the name, and
    // remembers it in NVS. Written on the frame task, like its consumer.
    PatternflowPatternsHttp::pendingSelectIdx = next;
    target = next;
    state = WAIT_ACTIVE;
    stateAtMs = now;
    Serial.printf("[RAND] pattern -> %s\n", patterns[next].name);
    return;
#endif
  }
  target = frame.patternIndex;
  applyRandomParams(now);
}

}  // namespace PFRandomizer
