# Changelog

All notable changes to this project will be documented here.

Format: [Semantic Versioning](https://semver.org/) — `MAJOR.MINOR.PATCH`

---

## [0.1.0] - 2026-08-14

### Added
- Initial template release
- Four PlatformIO build environments covering the full CYD variant matrix:
  `cyd_st7789`, `cyd_ili9341`, `cyd_st7789_bl27`, `cyd_ili9341_bl27`
- `[cyd_base]` and `[cyd_flags_common]` shared config sections in `platformio.ini`
- `include/config.h` — all GPIO pin definitions and dimension constants
- `include/display.h` — fully doc-commented public API (five functions)
- `src/display.cpp` — TFT_eSPI + XPT2046 on separate HSPI bus, boot diagnostic
- `src/main.cpp` — minimal setup/loop orchestrator with BLE/WiFi stubs
- `src/spiffs.c` — TFT_eSPI 2.5.33 linker stub
- `README.md` — quick-start guide with variant selection table
- `AGENTS.md` — project context and dpx agent directives
- `CLAUDE.md` — Claude entry point
- All five CYD gotchas documented and pre-solved in code and comments

---
