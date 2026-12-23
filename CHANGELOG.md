# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Added
- None yet

### Changed
- None yet

### Deprecated
- None yet

### Removed
- None yet

### Fixed
- None yet

### Security
- None yet

---

## [1.0.0] - 2026-12-22

### Added
- BLE HID keyboard implementation using NimBLE-Arduino and HijelHID_BLEKeyboard libraries
- GPIO4 momentary footswitch input with internal pull-up and 25 ms software debounce
- Authenticated connection requirement before sending keyboard events
- Stable pedal release arming after startup or reconnection
- All-keys-released report on new authenticated connection
- USB serial diagnostics at 115200 baud
- Device advertises as "Foot Switch PTT"
- Spacebar (KEY_SPACE) emulation for QSO One PTT control

### Changed
- Migrated from ESP32-S3 native USB HID prototype to original ESP32 BLE HID
- Replaced F13 key with spacebar for QSO One compatibility (Windows 11 and iPhone verified)

### Fixed
- CP2102 USB-to-UART driver resolution documented for reliable flashing

---

## [0.1.0] - 2026-12-22

### Added
- Initial ESP32-S3 USB HID prototype (abandoned — incompatible with original ESP32 hardware)

[1.0.0]: https://github.com/csharp2a/esp32-bluetooth-foot-switch/releases/tag/v1.0.0
[0.1.0]: https://github.com/csharp2a/esp32-bluetooth-foot-switch/releases/tag/v0.1.0