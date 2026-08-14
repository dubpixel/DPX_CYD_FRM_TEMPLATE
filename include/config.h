// ================================================================================
// FIRMWARE - Hardware Configuration
// ================================================================================
// Pin definitions and constants for the Sunton ESP32-2432S028 (CYD)
// ================================================================================
// PROJECT: dpx-cyd-template
// ================================================================================
//
// File:         config.h
// Purpose:      Central source of truth for all GPIO assignments and sizing
//               constants. All source files should include this; no pin numbers
//               should appear anywhere else.
// Dependencies: none (included by display.cpp, main.cpp, etc.)
//
// NOTE: Display driver flag and TFT_BL pin are set per build environment in
//       platformio.ini, NOT here. See platformio.ini for the variant table.
//
// ================================================================================

#pragma once

// ─── CYD Pin Definitions (Sunton ESP32-2432S028 / Cheap Yellow Display) ────────
//
// BUILD VARIANT SELECTION — choose the right env in platformio.ini before flashing:
//
//   pio run -e cyd_st7789       most 2024+ units            (default)
//   pio run -e cyd_ili9341      pre-2024 / older boards
//   pio run -e cyd_st7789_bl27  ST7789 + BL on GPIO 27     (some "2USB" / R2 boards)
//   pio run -e cyd_ili9341_bl27 ILI9341 + BL on GPIO 27
//
// Display driver and backlight pin are set by the build env — do not hardcode
// them here. The remaining pin definitions below are the same across all variants.

// ─── Display SPI bus (VSPI) ──────────────────────────────────────────────────────
// Driver flag (ST7789_DRIVER / ILI9341_2_DRIVER) and TFT_BL come from the
// build environment in platformio.ini, not from this file.
#define TFT_MISO        12      // VSPI data IN  (display status reads)
#define TFT_MOSI        13      // VSPI data OUT (to display)
#define TFT_SCLK        14      // VSPI clock
#define TFT_CS          15      // Display chip select
#define TFT_DC           2      // Data/Command line (register selection)
#define TFT_RST         -1      // RST tied to EN pin. DO NOT CHANGE.
// TFT_BL is set per-variant in platformio.ini (-DTFT_BL=21 or -DTFT_BL=27).
// Standard Sunton board = GPIO 21. Some "2USB"/R2 variants = GPIO 27.
// Backlight symptom: display shows image but stays completely dark → wrong BL pin.

// ─── Touch controller (XPT2046) ──────────────────────────────────────────────────
//
// READ THIS BEFORE "SIMPLIFYING" IT: touch does NOT share the display's SPI bus.
//
// Every CYD pinout diagram lists Touch CS right alongside the display pins, which
// makes it look like one bus with a second chip select. It is not. The touch
// controller has its own four pins and shares nothing with the display.
//
// The consequence is nastier than a normal wiring bug, because the wrong version
// still compiles, still runs, and still prints a cheerful "Touch OK":
//
//     touch.begin();              // WRONG -- binds to global SPI = display pins
//     touch.begin(touchSPI);      // right -- its own bus, see display.cpp
//
// Symptom of getting it wrong: display perfect, boot log clean, taps do nothing,
// forever, with no error anywhere to tell you why.
#define TOUCH_CS        33      // Touch chip select
#define TOUCH_IRQ       36      // Touch interrupt (input-only pin)

#define TOUCH_SCLK      25      // Touch clock   -- NOT TFT_SCLK
#define TOUCH_MISO      39      // Touch data IN -- input-only pin, NOT TFT_MISO
#define TOUCH_MOSI      32      // Touch data OUT-- NOT TFT_MOSI

// Starting points for touch calibration, not the values actually used -- the
// live ones live in appCfg and are set per unit by the calibration wizard
// ('k' on serial). Resistive panels vary too much for one constant to fit all.
//
// These are MEASURED from a real ESP32-2432S028R rather than copied from an
// example. The values this project shipped with were 200..3700 on both axes,
// which put the top edge about 29 px down the screen and compressed the whole
// vertical range -- every hit target sat lower than it looked. Nobody could have
// noticed, because touch was on the wrong SPI bus and never returned a reading.
//
// Still only a starting point. Run the wizard on each new board.
#define TOUCH_X_MIN_DEFAULT  547
#define TOUCH_X_MAX_DEFAULT 3647
#define TOUCH_Y_MIN_DEFAULT  619
#define TOUCH_Y_MAX_DEFAULT 3409

// ─── Display Dimensions ──────────────────────────────────────────────────────────
// Panel native orientation is portrait 240x320. These constants describe the
// PANEL, not what you draw against.
#define SCREEN_W        240
#define SCREEN_H        320

// Usable surface after setRotation(1) or (3) -- landscape. Lay your UI out
// against these, not SCREEN_W/SCREEN_H, or anything below y=240 lands off the
// bottom edge and silently never appears.
#define VIEW_W          320
#define VIEW_H          240

// ─── Device Configuration ────────────────────────────────────────────────────────
#define SERIAL_BAUD     115200
#define FW_VERSION      "1.0.0"
