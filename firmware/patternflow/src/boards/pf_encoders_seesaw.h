// ═══════════════════════════════════════════════════════════
// Patternflow - seesaw encoder backend
// Adafruit I2C Quad Rotary Encoder breakout (product 5752, "NeoRotary 4")
//
// Included by src/core_encoders.h when PF_ENCODER_BACKEND == PF_ENC_SEESAW,
// right after encPos is declared. The breakout's own MCU decodes the four
// encoders; this file polls the counts and the four push-switches over I2C
// and feeds them into the same encPos / Button machinery the GPIO backend
// uses, so the rest of the firmware cannot tell the difference.
//
// It also owns the breakout's four NeoPixels (seesaw pin 18), because they
// are the same chip on the same bus: every transaction to the breakout goes
// through this file, on the frame task (loop()), never from the network core.
// pf_neorotary_leds.h decides the colours; writePixels() here sends them.
//
// Seesaw pin numbers are from Adafruit's PID5752_QuadEncoder_demo example
// (Adafruit_Seesaw/examples/encoder): switches 12, 14, 17, 9; NeoPixels 18.
//
// Needs the "Adafruit seesaw Library" (and Adafruit BusIO).
//
// License: MIT
// ═══════════════════════════════════════════════════════════
#pragma once

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_seesaw.h>
#include <seesaw_neopixel.h>

#ifndef PF_SEESAW_VPIN_BASE
#define PF_SEESAW_VPIN_BASE 100
#endif
#ifndef PF_SEESAW_I2C_HZ
#define PF_SEESAW_I2C_HZ 400000   // drop to 100000 on a long STEMMA QT chain
#endif
// Poll period. Each poll is the switch bank plus two of the four encoders
// (alternating), about 1 ms of I2C with the library's 250 us read delay, so
// every knob is read every 2 * PF_SEESAW_POLL_MS - far inside what a hand
// notices, and a tenth of the frame time rather than a fifth.
#ifndef PF_SEESAW_POLL_MS
#define PF_SEESAW_POLL_MS 10
#endif
// A read that moves a knob by more than this many detents in one poll is an
// I2C glitch, not a hand; the count is resynchronised without moving.
#ifndef PF_SEESAW_MAX_STEP
#define PF_SEESAW_MAX_STEP 40
#endif

namespace PFSeesaw {

constexpr uint8_t SWITCH_PIN[4] = {12, 14, 17, 9};
constexpr uint8_t NEOPIXEL_PIN = 18;
constexpr uint32_t SWITCH_MASK = (1UL << 12) | (1UL << 14) | (1UL << 17) | (1UL << 9);

// read() is protected in Adafruit_seesaw; the public getters ignore its
// result and return an uninitialised buffer on a failed transfer, which reads
// as a wild jump of the knob. This exposes the checked form.
class Device : public Adafruit_seesaw {
 public:
  explicit Device(TwoWire* w) : Adafruit_seesaw(w) {}
  bool readEncoder(uint8_t e, int32_t* out) {
    uint8_t b[4];
    if (!read(SEESAW_ENCODER_BASE, SEESAW_ENCODER_POSITION + e, b, 4)) return false;
    *out = (int32_t)(((uint32_t)b[0] << 24) | ((uint32_t)b[1] << 16) |
                     ((uint32_t)b[2] << 8) | (uint32_t)b[3]);
    return true;
  }
  bool readGpio(uint32_t* out) {
    uint8_t b[4];
    if (!read(SEESAW_GPIO_BASE, SEESAW_GPIO_BULK, b, 4)) return false;
    *out = ((uint32_t)b[0] << 24) | ((uint32_t)b[1] << 16) |
           ((uint32_t)b[2] << 8) | (uint32_t)b[3];
    return true;
  }
};

inline Device ss(&Wire);
inline seesaw_NeoPixel pixels(4, NEOPIXEL_PIN, NEO_GRB + NEO_KHZ800, &Wire);

inline bool present = false;      // breakout answered at boot
inline bool pixelsOk = false;
inline bool swHigh[4] = {true, true, true, true};   // released = pulled-up high
inline int32_t lastPos[4] = {0, 0, 0, 0};
inline uint32_t lastPollMs = 0;
inline uint8_t nextPair = 0;
// True when this loop iteration already spent its I2C budget on a poll, so
// the LED writer waits for the next iteration instead of stacking on it.
inline bool busyThisLoop = false;

inline int switchLevel(int idx) { return swHigh[idx & 3] ? HIGH : LOW; }

// Called from PFBoard::begin(), AFTER initDisplay(). On the S3, bringing up
// I2C before the HUB75 driver claimed LCD_CAM/GDMA corrupted the panel scan
// (only the address-0 row pair lit) - found bringing this board up.
inline void begin() {
  Wire.begin(PF_SEESAW_I2C_SDA, PF_SEESAW_I2C_SCL);
  Wire.setClock(PF_SEESAW_I2C_HZ);

  // Both begin()s soft-reset the chip; the PID5752 example does the same,
  // and the switch pull-ups are configured after the second one.
  present = ss.begin(PF_SEESAW_ADDR);
  if (!present) {
    // No retry: a missing seesaw costs ~100 ms of probing per begin(), which
    // would be a visible hitch every time. Knobs read idle; Up/Down buttons,
    // the randomizer, OSC and the console keep working.
    Serial.printf("[ENC] seesaw quad encoder not found at 0x%02X - knobs disabled\n",
                  PF_SEESAW_ADDR);
    return;
  }
  uint32_t product = (ss.getVersion() >> 16) & 0xFFFF;
  if (product != 5752) {
    Serial.printf("[ENC] seesaw at 0x%02X reports product %lu, expected 5752\n",
                  PF_SEESAW_ADDR, (unsigned long)product);
  }
  // Always, even with PF_NEOROTARY_LEDS off: the breakout keeps its last
  // colours through an ESP reset, so they are cleared here once.
  pixelsOk = pixels.begin(PF_SEESAW_ADDR);
  if (pixelsOk) {
    pixels.setBrightness(0);   // 0 = no library scaling; levels are ours
    pixels.clear();
    pixels.show();
  }
  ss.pinModeBulk(SWITCH_MASK, INPUT_PULLUP);
  for (int i = 0; i < 4; i++) {
    int32_t p;
    if (ss.readEncoder(i, &p)) lastPos[i] = p;
  }
  Serial.println("[ENC] seesaw quad encoder ready (K1-K4 over I2C)");
}

// Frame task only. Throttled; see PF_SEESAW_POLL_MS.
inline void poll() {
  busyThisLoop = false;
  if (!present) return;
  uint32_t now = millis();
  if ((uint32_t)(now - lastPollMs) < PF_SEESAW_POLL_MS) return;
  lastPollMs = now;
  busyThisLoop = true;

  uint32_t levels;
  if (ss.readGpio(&levels)) {
    for (int i = 0; i < 4; i++) swHigh[i] = (levels >> SWITCH_PIN[i]) & 1;
  }

  for (int k = 0; k < 2; k++) {
    int i = nextPair * 2 + k;
    int32_t p;
    if (!ss.readEncoder(i, &p)) continue;
    int32_t d = p - lastPos[i];
    lastPos[i] = p;
    if (d == 0 || d > PF_SEESAW_MAX_STEP || d < -PF_SEESAW_MAX_STEP) continue;
    // One seesaw count is one detent. encPos is in quadrature edges, so a
    // detent becomes PF_SHARED_EDGES_PER_DETENT of them: getClicks() then
    // gives one click per detent at the default /knobs setting (4), and the
    // per-knob invert on /knobs (and INVERT_ENCODER) apply as usual.
    encPos[i] += (long)d * PF_SHARED_EDGES_PER_DETENT;
  }
  nextPair ^= 1;
}

// Send up to four colours (0x00RRGGBB). Only changed pixels are written; the
// caller has already throttled. Returns false when the bus was busy this
// loop iteration and nothing was sent (try again next iteration).
inline bool writePixels(const uint32_t* rgb, uint32_t* shown) {
  if (!present || !pixelsOk) return true;
  if (busyThisLoop) return false;
  bool any = false;
  for (int i = 0; i < 4; i++) {
    if (rgb[i] == shown[i]) continue;
    pixels.setPixelColor(i, rgb[i]);
    shown[i] = rgb[i];
    any = true;
  }
  if (any) pixels.show();
  busyThisLoop = true;
  return true;
}

}  // namespace PFSeesaw

// core_encoders.h's initEncoders() calls this instead of attaching GPIO
// ISRs. Nothing to do yet: the bus starts in PFBoard::begin(), after the
// display (see begin() above).
inline void pfEncoderBackendInit() {}

// Switches on the breakout are "virtual pins" >= PF_SEESAW_VPIN_BASE (the
// profile's ENCn_SW); anything below is an ordinary GPIO.
#define PF_BUTTON_BEGIN(p)                                                  \
  do {                                                                      \
    if ((p) >= 0 && (p) < PF_SEESAW_VPIN_BASE) pinMode((p), INPUT_PULLUP);  \
  } while (0)
#define PF_BUTTON_READ(p)                                                   \
  (((p) >= PF_SEESAW_VPIN_BASE) ? PFSeesaw::switchLevel((p) - PF_SEESAW_VPIN_BASE) \
                                : digitalRead(p))
