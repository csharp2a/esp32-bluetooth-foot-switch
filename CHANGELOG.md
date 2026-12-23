# Changelog

Reverse chronological log of notable changes to this project.

All versions are tracked across both codebases:
- **[ESP32-BLE-HID](./ESP32-BLE-HID/)** — BLE HID keyboard implementation
- **[ESP32-BLE-GATT](./ESP32-BLE-GATT/)** — BLE GATT notification implementation

---

## 2026-12-23

### Project Restructure

- Renamed project to "ESP32 Bluetooth Footswitch Controllers" to reflect dual-implementation design
- Split codebase into two independent implementations in `ESP32-BLE-HID/` and `ESP32-BLE-GATT/`
- Created `docs/` directory with dedicated README for each implementation
  - `docs/README-BLE-HID.md` — Complete documentation for HID keyboard approach
  - `docs/README-BLE-GATT.md` — Complete documentation for GATT notification approach
- Replaced root `README.md` with project landing page describing both approaches, GitHub-format table alignment

### Documentation

- Created dedicated documentation for each codebase following consistent documentation standards
- Added feature comparison table between HID and GATT approaches
- Updated ATTRIBUTION.md to cover both codebases, checked off license approval checkbox
- LICENSE file preserved (MIT)

---

## 2026-12-22

### ESP32-BLE-HID (BLE HID Keyboard)

- BLE HID keyboard implementation using NimBLE-Arduino 2.5.2 and HijelHID_BLEKeyboard 0.6.0
- GPIO4 momentary footswitch input with internal pull-up and 25 ms software debounce
- Authenticated connection requirement before sending keyboard events
- Stable pedal release arming after startup or reconnection
- All-keys-released report on new authenticated connection
- USB serial diagnostics at 115200 baud
- Device advertises as "Foot Switch PTT"
- Spacebar (KEY_SPACE) emulation for QSO One PTT control (verified Windows 11 and iPhone)
- Migrated from ESP32-S3 native USB HID prototype to original ESP32 BLE HID
- Added onboard blue LED (GPIO 2) indicator — lights when pedal is pressed (PTT active)
- MYCALL placeholder system for operator callsign
- Documented CP2102 USB-to-UART driver resolution for reliable flashing

### ESP32-BLE-GATT (BLE GATT Notifications) — v1.0.0

- Native BLE GATT notification implementation using NimBLE-Arduino 2.5.2 only
- GPIO4 momentary footswitch input with internal pull-up and 25 ms software debounce
- Standard BLE Service UUID `FFE0` and Characteristic UUID `FFE1`
- Sends 0x01 notification on pedal press, 0x00 on pedal release
- No OS-level pairing required — app-level GATT connection only
- QSO One detects device as standalone PTT button
- Stable pedal release arming after startup or reconnection
- USB serial diagnostics at 115200 baud
- Device advertises as "PTT-FootSwitch"
- Added onboard blue LED (GPIO 2) indicator — lights when pedal is pressed (PTT active)
- MYCALL placeholder system for operator callsign
- Verified working with Windows 11 and iPhone (iOS)

---

## 2026-12-22 (initial prototype, pre-split)

- Initial ESP32-S3 USB HID prototype using TinyUSB (abandoned)
- Used raw HID usage code 0x68 (F13) for PTT key
- Onboard RGB LED feedback (red while pressed)
- Targeted ESP32-S3 Super Mini with USB-OTG (TinyUSB)
- Later migrated to original ESP32 with BLE HID, then split into dual implementations

---

## Release Notes Template

Format for future entries:

```
## YYYY-MM-DD

- [BLE-HID or BLE-GATT or Both]: Description of change
- Documentation: Description of doc update
- Firmware: Description of firmware change
```

---

*This changelog follows the [Keep a Changelog](https://keepachangelog.com/en/1.1.0/) format.*
