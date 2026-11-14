// ═══════════════════════════════════════════════════════════
// Patternflow - compact overlays for short panels (PF_OVERLAY_COMPACT)
//
// The stock info screens are laid out for a 64x128 portrait view (a 128x64
// panel stood on end): y coordinates run to 123. On a 64x32 panel that is a
// quarter of the screen, so a board profile that sets PF_OVERLAY_COMPACT gets
// these layouts instead - 64 px wide like the stock portrait line, but four
// text lines tall, drawn in PF_OVERLAY_ROTATION.
//
// Included by patternflow.ino just above its screens, after the drawing
// helpers and the palette it reuses. Each stock screen starts with one line,
//     PF_COMPACT_SCREEN(PFCompactUi::networkInfo());
// which expands to nothing on a stock build (the argument is not even
// compiled), and to "draw the compact version and return" here. Screens that
// have more to say than four lines alternate two pages; every one of them is
// already redrawn on a slow timer (NET_INFO_REDRAW_MS), which flips the page.
//
// Same content as the stock screens, same sources - only the layout differs.
// When upstream adds a line to a stock screen, add it here too.
//
// License: MIT
// ═══════════════════════════════════════════════════════════
#pragma once

#if PF_OVERLAY_COMPACT
#define PF_COMPACT_SCREEN(call) \
  do {                          \
    call;                       \
    return;                     \
  } while (0)
#else
#define PF_COMPACT_SCREEN(call) do {} while (0)
#endif

#if PF_OVERLAY_COMPACT

namespace PFCompactUi {

constexpr uint32_t PAGE_MS = 3000;
inline int page() { return (int)((millis() / PAGE_MS) & 1); }

// Line tops for four 8 px lines of the default 6x8 font.
constexpr int L0 = 0, L1 = 8, L2 = 16, L3 = 24;

struct Rot {   // draw in the overlay rotation, restore the caller's on exit
  uint8_t prev;
  Rot() : prev(dma_display->getRotation()) { dma_display->setRotation(PF_OVERLAY_ROTATION); }
  ~Rot() {
    PatternflowUiText::useDefaultFont();
    dma_display->setRotation(prev);
  }
};

// Centered on one line: the default font if it fits, else the narrower
// chrome font, else the tail of the text (an IP's last octets matter most).
inline void fitLine(const char* text, int y, uint16_t color) {
  const int w = dma_display->width();
  PatternflowUiText::useDefaultFont();
  if ((int)strlen(text) * 6 <= w) {
    drawCenteredText(text, y, color, 1);
    return;
  }
  int16_t x1, y1;
  uint16_t tw, th;
  PatternflowUiText::boundsWith(PatternflowUiText::useChromeFont, text, &x1, &y1, &tw, &th);
  if ((int)tw <= w) {
    PatternflowUiText::drawLine(PatternflowUiText::useChromeFont, text, y + 1, color);
    PatternflowUiText::useDefaultFont();
    return;
  }
  PatternflowUiText::useDefaultFont();
  size_t n = strlen(text), keep = (size_t)(w / 6);
  drawCenteredText(text + (n > keep ? n - keep : 0), y, color, 1);
}

inline void contentNotice() {
  Rot r;
  char name[MODULE_NAME_BYTES];
  asciiFold(currentContentName(), name, sizeof(name));
  PatternflowUiText::drawWrappedName(name, dma_display->height() / 2,
                                     dma_display->color565(255, 255, 255));
}

inline void brightnessNotice() {
  Rot r;
  char buf[16];
  int pct = (int)((currentBrightness * 100 + 127) / 255);
  snprintf(buf, sizeof(buf), "BRT %d%%", pct);
  const int h = dma_display->height();
  int16_t x1, y1;
  uint16_t w, th;
  dma_display->setTextSize(1);
  dma_display->getTextBounds(buf, 0, 0, &x1, &y1, &w, &th);
  int x = (dma_display->width() - (int)w) / 2;
  int y = h - 11;
  dma_display->fillRect(x - 2, y - 2, w + 4, th + 6, 0);
  dma_display->setTextColor(pfWhiteC());
  dma_display->setCursor(x, y);
  dma_display->print(buf);
  int by = y + (int)th + 1;
  dma_display->drawFastHLine(x, by, w, pfDimC());
  int fw = ((int)w * pct) / 100;
  if (fw > 0) dma_display->drawFastHLine(x, by, fw, pfLedC());
  if (PatternflowPower::limiting) {
    int allowedPct = (int)((PatternflowPower::allowedBrightness * 100 + 127) / 255);
    int aw = ((int)w * allowedPct) / 100;
    if (aw < fw) dma_display->drawFastHLine(x + aw, by, fw - aw, pfDimC());
    char lim[20];
    snprintf(lim, sizeof(lim), "PWR %umA", (unsigned)PatternflowPower::estimateMa);
    drawCenteredTextScrim(lim, y - 11, pfLedC(), 1);
  }
}

inline void networkInfo() {
  Rot r;
  dma_display->fillScreen(0);
  dma_display->setTextWrap(false);
  const int w = dma_display->width();

  constexpr int MAX_ROWS = 2;   // K2 and K3 toggle the first two, as on stock
  const char* names[MAX_ROWS];
  bool on[MAX_ROWS];
  int rows = 0;
  for (size_t t = 0; t < PFFeatures::toggleableCount() && rows < MAX_ROWS; t++) {
    size_t a = PFFeatures::toggleableAt(t);
    names[rows] = PFFeatures::shortName(a);
    on[rows++] = PFFeatures::runtimeEnabled(a);
  }

  if (page() == 0) {
    if (rows == 0) drawCenteredText("NETWORK", L0, pfWhiteC(), 1);
    for (int i = 0; i < rows; i++) {
      int y = i * 8;
      dma_display->setTextColor(pfWhiteC());
      dma_display->setCursor(2, y);
      dma_display->print(names[i]);
      const char* val = on[i] ? "ON" : "OFF";
      dma_display->setTextColor(on[i] ? pfGreenC() : pfRedC());
      dma_display->setCursor(w - 2 - 6 * (int)strlen(val), y);
      dma_display->print(val);
    }
    bool wifiUp = PatternflowWifi::isConnected();
    if (!wifiUp && PatternflowHotspot::up) {
      drawCenteredText("HOTSPOT", L2, pfGreenC(), 1);
      fitLine(PatternflowHotspot::name(), L3, pfWhiteC());
    } else {
      fitLine(PatternflowWifi::statusText(), L2, wifiUp ? pfGreenC() : pfBlueC());
      fitLine(PatternflowWifi::ipString().c_str(), L3, pfGrayC());
    }
  } else {
    const char* hints[4];
    uint16_t colors[4];
    int n = 0;
    if (rows > 0) { hints[n] = rows > 1 ? "K2/K3=TOGL" : "K2=TOGGLE"; colors[n++] = pfDimC(); }
    if (PatternflowSleep::isCompiledIn()) { hints[n] = "K1=SLEEP"; colors[n++] = pfLedC(); }
    if (PatternflowWebUpdate::isCompiledIn()) { hints[n] = "K4=UPDATE"; colors[n++] = pfDimC(); }
    hints[n] = "K2=EXIT"; colors[n++] = pfDimC();
    for (int i = 0; i < n; i++) drawCenteredText(hints[i], i * 8, colors[i], 1);
  }
  dma_display->setTextWrap(true);
}

inline void pausedScreen() {
  Rot r;
  dma_display->fillScreen(0);
  dma_display->setTextWrap(false);
  if (PatternflowPatternsHttp::isConsolePaused()) {
    drawCenteredText("CONSOLE", L0, pfLedC(), 1);
    drawCenteredText("PAUSED", L1, pfWhiteC(), 1);
    drawCenteredText("console", L2, pfDimC(), 1);
    drawCenteredText("is open", L3, pfDimC(), 1);
  } else {
    drawCenteredText("PATTERN", L0, pfLedC(), 1);
    drawCenteredText("FAILED", L1, pfRedC(), 1);
    const char* reason = PFModuleLoader::error();
    if (reason && reason[0]) {
      char line[11];
      snprintf(line, sizeof(line), "%s", reason);
      drawCenteredText(line, L2, pfGrayC(), 1);
    }
    drawCenteredText("TURN K4", L3, pfDimC(), 1);
  }
  dma_display->setTextWrap(true);
}

inline void updateScreen(int uploadPct) {
  Rot r;
  dma_display->fillScreen(0);
  dma_display->setTextWrap(false);
  const int w = dma_display->width();
  if (uploadPct >= 0 || PatternflowWebUpdate::isUploading()) {
    int pct = (uploadPct >= 0) ? uploadPct : (int)PatternflowWebUpdate::progressPercent();
    drawCenteredText("FLASHING", L0, pfGrayC(), 1);
    char buf[8];
    snprintf(buf, sizeof(buf), "%d%%", pct);
    drawCenteredText(buf, L1 + 1, pfWhiteC(), 1);
    int bx = 4, by = 18, bw = w - 8;
    dma_display->drawRect(bx, by, bw, 5, pfRuleC());
    int fill = ((bw - 2) * constrain(pct, 0, 100)) / 100;
    if (fill > 0) dma_display->drawFastHLine(bx + 1, by + 2, fill, pfLedC());
    drawCenteredText("KEEP POWER", L3, pfDimC(), 1);
  } else if (PatternflowWebUpdate::isRebootPending()) {
    drawCenteredText("DONE", L1, pfGreenC(), 1);
    drawCenteredText("REBOOTING", L2, pfWhiteC(), 1);
  } else {
    bool wifiUp = PatternflowWifi::isConnected();
    if (PatternflowWebUpdate::hasError()) {
      drawCenteredText("FAILED", L0, pfRedC(), 1);
    } else {
      drawCenteredText(wifiUp ? "READY" : "NO WIFI", L0, wifiUp ? pfGreenC() : pfRedC(), 1);
    }
    if (!wifiUp) {
      fitLine(PatternflowWifi::statusText(), L1, pfBlueC());
    } else if (page() == 0) {
      String host = String(PF_OTA_HOSTNAME) + ".local";
      fitLine(host.c_str(), L1, pfWhiteC());
      drawCenteredText("/update", L2, pfWhiteC(), 1);
    } else {
      drawCenteredText("or IP:", L1, pfDimC(), 1);
      fitLine(PatternflowWifi::ipString().c_str(), L2, pfGrayC());
    }
    drawCenteredText("K4=EXIT", L3, pfDimC(), 1);
  }
  dma_display->setTextWrap(true);
}

inline void knobMap() {
  Rot r;
  dma_display->fillScreen(0);
  dma_display->setTextWrap(false);
  const int w = dma_display->width();
  const int h = dma_display->height();
  const int rad = 6, inset = 8;
  drawCenteredText("KNOBS", h / 2 - 8, pfWhiteC(), 1);
  drawCenteredText("K3=X", h / 2 + 1, pfDimC(), 1);
  // Front-view corners, as on the stock screen.
  const int cx[4] = {w - inset, inset, w - inset, inset};
  const int cy[4] = {inset - 1, inset - 1, h - inset, h - inset};
  uint32_t now = millis();
  for (int i = 0; i < 4; i++) {
    bool active = knobMapActiveAtMs[i] != 0 && (now - knobMapActiveAtMs[i]) < KNOB_MAP_HILITE_MS;
    if (active) dma_display->fillCircle(cx[i], cy[i], rad, dma_display->color565(74, 27, 15));
    dma_display->drawCircle(cx[i], cy[i], rad, active ? pfLedC() : pfWhiteC());
    dma_display->setTextColor(pfWhiteC());
    dma_display->setCursor(cx[i] - 2, cy[i] - 3);
    dma_display->print((char)('1' + i));
  }
  dma_display->setTextWrap(true);
}

inline void selectingMode() {
  Rot r;
  dma_display->setTextWrap(false);
  const int w = dma_display->width();
  const int h = dma_display->height();
  int visN = 0, visI = 0;
  for (int i = 0; i < NUM_PATTERNS; i++) {
    if (patterns[i].hidden) continue;
    visN++;
    if (i <= currentPatternIdx) visI = visN;
  }
  char pageStr[16];
  snprintf(pageStr, sizeof(pageStr), "%d/%d", visI, visN);
  drawCenteredTextScrim(pageStr, 1, dma_display->color565(190, 190, 190), 1);

  {   // position track under the page number
    int trackW = 40, tx = (w - trackW) / 2, ty = 11;
    dma_display->fillRect(tx - 1, ty - 1, trackW + 2, 3, 0);
    dma_display->drawFastHLine(tx, ty, trackW, pfDimC());
    int mx = (visN > 1) ? tx + ((trackW - 3) * (visI > 0 ? visI - 1 : 0)) / (visN - 1) : tx;
    dma_display->fillRect(mx, ty - 1, 3, 3, pfLedC());
  }

  char name[MODULE_NAME_BYTES];
  asciiFold(patterns[currentPatternIdx].name, name, sizeof(name));
  int16_t x1, y1;
  uint16_t tw, th;
  PatternflowUiText::boundsWith(PatternflowUiText::useNameFont, name, &x1, &y1, &tw, &th);
  const bool oneLine = (int)tw <= w - 4;
  // A one-line name leaves room for the hint; a wrapped one gets the space.
  PatternflowUiText::drawWrappedName(name, oneLine ? 19 : 22,
                                     dma_display->color565(255, 255, 255));
  if (oneLine) {
    PatternflowUiText::drawChromeLine("HOLD=SELECT", h - 6, dma_display->color565(200, 200, 200));
  }
  dma_display->setTextWrap(true);
}

inline void bannerOverlay() {
  if (!PatternflowBanner::active()) return;
  char text[PatternflowBanner::MESSAGE_BYTES];
  asciiFold(PatternflowBanner::message(), text, sizeof(text));
  if (!text[0]) return;
  Rot r;
  const int w = dma_display->width();
  const int h = dma_display->height();
  int16_t x1, y1;
  uint16_t tw, th;
  PatternflowUiText::boundsWith(PatternflowUiText::useMessageFont, text, &x1, &y1, &tw, &th);
  int plateH = min(h, (int)th + 10);
  int plateY = (h - plateH) / 2;
  dma_display->fillRect(0, plateY, w, plateH, 0);
  dma_display->drawRect(0, plateY, w, plateH, pfLedC());
  PatternflowUiText::drawWrappedMessage(text, h / 2, dma_display->color565(255, 255, 255));
}

}  // namespace PFCompactUi

#endif  // PF_OVERLAY_COMPACT
