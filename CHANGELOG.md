# Changelog

All notable changes to this project will be documented in this file.

## 1.1.0 - 2026-12-28

### Added
* Support for `INPUT_PULLUP` mode (active-low buttons) via the constructor.
* `begin()` method to safely initialize hardware `pinMode()` inside `setup()`.
* `isPressed()` method for continuous level detection while a button is held down.
* `setDebounce()` method to update the debounce delay at runtime.
* Cross-platform compatibility (`architectures=*` in `library.properties`).
* GitHub Actions CI workflow (`arduino-lint` and multi-board compilation for AVR and ESP32).
* Local `Makefile` for automated linting, tool setup, and example compilation.
* Comprehensive `README.md` with ASCII wiring diagrams, API reference, and usage examples.

### Changed
* Replaced custom debounce implementation with the standard non-blocking Arduino debounce algorithm.
* Updated default debounce time to `50ms` (`DEFAULT_BOUNCE_TIME`).
* Switched to standard fixed-width and unsigned types (`uint8_t`, `unsigned long`, `bool`) to improve memory efficiency.
* Updated `keywords.txt` to match the public API.

### Fixed
* Removed unreachable dead code inside `readValue()`.
* Fixed `millis()` 32-second integer overflow bug by changing `_lastDebounceTime` from `int` to `unsigned long`.
* Moved `pinMode()` out of the class constructor to prevent premature hardware initialization issues.

## - 2023-02-28

### Added
* Initial release of the `Buttons` library with basic `INPUT` debounce support.
