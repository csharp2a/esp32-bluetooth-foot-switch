# Attribution & Third-Party Notices

## Baseline Implementation

This project is derived from the **ESP32-S3 PTT Foot Switch** by **qetuo**:

| Detail | Information |
|--------|-------------|
| **Original Repository** | <https://github.com/qetuo/ESP32-S3-Foot-Switch> |
| **Author** | qetuo (GitHub) |
| **Original File** | `esp32-s3_foot_switch_ptt.ino` |
| **Accessed** | December 2026 |
| **License** | No explicit license in source repository (see [License Status](#license-status)) |

---

## What Was Adapted

The following concepts and code patterns from the baseline were used as a starting point:

| Element | Baseline (ESP32-S3 USB HID) | This Project (ESP32 BLE HID) |
|---------|------------------------------|------------------------------|
| **Target Hardware** | ESP32-S3 Super Mini (native USB) | Original ESP32 Dev Module (BLE only) |
| **HID Transport** | USB HID (TinyUSB) | BLE HID (NimBLE-Arduino + HijelHID_BLEKeyboard) |
| **Key Code** | Raw HID `0x68` (F13) | `KEY_SPACE` (spacebar) |
| **GPIO Pin** | GPIO4 with `INPUT_PULLUP` | GPIO4 with `INPUT_PULLUP` |
| **Debounce** | 25 ms, edge-detect + settling timer | 25 ms, edge-detect + settling timer |
| **Switch Logic** | `SWITCH_ACTIVE_LOW` configuration | `SWITCH_ACTIVE_LOW` configuration |
| **Device Name** | "Foot Switch PTT" | "Foot Switch PTT" |
| **Serial Diagnostics** | 115200 baud, press/release logging | 115200 baud, connection/PTT state logging |
| **Wiring** | Tip → GPIO4, Sleeve → GND | Tip → GPIO4, Sleeve → GND |
| **LED Feedback** | Onboard RGB (GPIO48) red while pressed | None (original ESP32 has no RGB LED) |

### Specific Code Patterns Reused

- **Debounce algorithm**: Edge detection with `millis()` settling timer (25 ms)
- **`readPedal()` helper**: Active-low/active-high abstraction via `SWITCH_ACTIVE_LOW`
- **State variables**: `stablePressed`, `lastReading`, `lastChangeMs`
- **Configuration constants**: `FOOT_PIN`, `PTT_KEY`, `DEBOUNCE_MS`, `SWITCH_ACTIVE_LOW`
- **Wiring documentation**: Identical pinout table format

---

## Major Modifications

This project is **not a direct port** — it is a ground-up rewrite for a different hardware platform and transport:

| Change | Description |
|--------|-------------|
| **Transport Layer** | Replaced USB HID (TinyUSB) with BLE HID (NimBLE + HijelHID_BLEKeyboard) |
| **Target MCU** | ESP32-S3 → Original ESP32 (no native USB, no PSRAM, no RGB LED) |
| **Key Code** | F13 (0x68) → Spacebar (`KEY_SPACE`) for QSO One compatibility |
| **Connection Handling** | Added BLE pairing/authentication gating, armed state, reconnection logic |
| **All-Keys Release** | Added `keyboard.releaseAll()` on new authenticated connection |
| **Manufacturer String** | "DIY" → Operator callsign placeholder (`MYCALL`) |
| **Diagnostics** | Extended to log BLE connection state, armed state, PTT state |
| **Build System** | Arduino IDE board: `ESP32 Dev Module` (not `ESP32S3 Dev Module`) |
| **Dependencies** | Added NimBLE-Arduino 2.5.2, HijelHID_BLEKeyboard 0.6.0 |

---

## License Status

### Original Work (qetuo/ESP32-S3-Foot-Switch)

> **⚠️ No explicit license found in the source repository.**
>
> The repository contains no `LICENSE` file, no `COPYING` file, and no license header in the source code. The README states only: *"Code was made with the help of AI."*
>
> **Implication:** Under copyright law, the default is "all rights reserved." However, as a public GitHub repository, there is an implicit license to view, fork, and learn from the code. **This does not grant explicit permission for derivative works.**

### This Project

| File | License |
|------|---------|
| `esp32-bluetooth_foot_switch_ptt/esp32-bluetooth_foot_switch_ptt.ino` | MIT License (see `LICENSE`) |
| `README.md` | CC-BY-4.0 (documentation) |
| `CHANGELOG.md` | CC-BY-4.0 |
| `ATTRIBUTION.md` | CC-BY-4.0 |

**Recommendation for downstream users:** If you fork this project, consider contacting the original author (qetuo) to clarify licensing intent for the baseline concepts.

---

## Third-Party Libraries (This Project)

| Library | Version | License | Source |
|---------|---------|---------|--------|
| NimBLE-Arduino | 2.5.2 | Apache-2.0 | <https://github.com/h2zero/NimBLE-Arduino> |
| HijelHID_BLEKeyboard | 0.6.0 | MIT | <https://github.com/HijelHub/HijelHID_BLEKeyboard> |
| Arduino ESP32 Core | 3.x | LGPL-2.1 | <https://github.com/espressif/arduino-esp32> |

---

## Acknowledgments

- **qetuo** — For the clean, well-documented ESP32-S3 USB HID baseline that demonstrated the debounce pattern, GPIO4 wiring, and F13 keycode approach
- **h2zero** — NimBLE-Arduino BLE stack
- **HijelHub** — HijelHID_BLEKeyboard BLE HID abstraction
- **Espressif** — Arduino ESP32 core and BLE examples

---

## Compliance Checklist

- [x] Source repository credited with URL
- [x] Author credited (GitHub handle)
- [x] Specific adaptations documented
- [x] Major modifications enumerated
- [x] License status of original work disclosed
- [x] This project's license declared
- [x] Third-party dependencies listed with licenses
- [ ] Original author contacted for license clarification (recommended)

---

*Generated December 2026. Update if upstream licensing changes.*