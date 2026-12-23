# Changelog

Reverse chronological log of notable changes to this project.

---

## 2026-12-23

- Added MIT LICENSE (Copyright 2026 Craig Sharp / N8PWM)
- Added ATTRIBUTION.md crediting qetuo/ESP32-S3-Foot-Switch baseline with license analysis
- Firmware: Replaced N8PWM with MYCALL placeholder in header comment, serial output, and BLE manufacturer string
- Firmware: Updated header comments and serial messages from F13 to KEY_SPACE / SPACE
- Firmware: Added onboard blue LED (GPIO 2) indicator — lights when pedal is pressed (PTT active)
- README: Added note that MYCALL is a placeholder for operator's callsign
- README: Added Project Files section linking LICENSE, CHANGELOG.md, ATTRIBUTION.md
- README: Fixed sign-off to "73 de N8PWM" (author's actual callsign)
- README: Project header "Station:" changed from MYCALL to N8PWM
- README: Compatibility section "tests by MYCALL" changed to "tests by N8PWM"
- README: Table of Contents restructured with nested subsections
- README: Documented LED indicator in Features and Wiring sections
- README: Updated firmware note about LED usage

## 2026-12-22

- BLE HID keyboard implementation using NimBLE-Arduino 2.5.2 and HijelHID_BLEKeyboard 0.6.0
- GPIO4 momentary footswitch input with internal pull-up and 25 ms software debounce
- Authenticated connection requirement before sending keyboard events
- Stable pedal release arming after startup or reconnection
- All-keys-released report on new authenticated connection
- USB serial diagnostics at 115200 baud
- Device advertises as "Foot Switch PTT"
- Spacebar (KEY_SPACE) emulation for QSO One PTT control (verified Windows 11 and iPhone)
- Migrated from ESP32-S3 native USB HID prototype to original ESP32 BLE HID
- Documented CP2102 USB-to-UART driver resolution for reliable flashing

## 2026-12-22 (initial prototype)

- Initial ESP32-S3 USB HID prototype using TinyUSB (abandoned — incompatible with original ESP32 hardware)
- Used raw HID usage code 0x68 (F13) for PTT key
- Onboard RGB LED feedback (red while pressed)
- Targeted ESP32-S3 Super Mini with USB-OTG (TinyUSB)