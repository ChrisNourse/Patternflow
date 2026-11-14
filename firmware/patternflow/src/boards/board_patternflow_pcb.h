// ═══════════════════════════════════════════════════════════
// Patternflow board profile: the official Patternflow PCB (default)
// License: MIT
// ═══════════════════════════════════════════════════════════
//
// Deliberately (almost) empty. The PCB's pins, panel geometry, display timing
// and driver live where they always have, in config.h and core_display.h,
// and a stock build must compile exactly those. Duplicating them here would
// create a second copy that upstream changes silently stop updating.
//
// Arduino IDE settings: see firmware/README.md (ESP32S3 Dev Module, OPI PSRAM,
// 16MB flash, app3M_fat9M_16MB partitions).
#pragma once

#define PF_BOARD_NAME "Patternflow PCB"
