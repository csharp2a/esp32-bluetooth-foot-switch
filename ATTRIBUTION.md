# Attribution & Third-Party Notices

## Baseline Implementation

This project is derived from the **ESP32-S3 PTT Foot Switch** by **qetuo**:

| Detail | Information |
|--------|-------------|
| **Original Repository** | <https://github.com/qetuo/ESP32-S3-Foot-Switch> |
| **Author** | qetuo (GitHub) |
| **Original File** | `esp32-s3_foot_switch_ptt.ino` |
| **Accessed** | December 2026 |
| **License Status** | Author contacted and approved use |

---

## What Was Adapted

The following concepts and code patterns from the baseline were used as a starting point:

| Element | Baseline (ESP32-S3 USB HID) | This Project |
|---------|------------------------------|--------------|
| **Target Hardware** | ESP32-S3 Super Mini (native USB) | Original ESP32 Dev Module (BLE) |
| **GPIO Pin** | GPIO4 with `INPUT_PULLUP` | GPIO4 with `INPUT_PULLUP` |
| **Debounce** | 25 ms, edge-detect + settling timer | 25 ms, edge-detect + settling timer |
| **Switch Logic** | `SWITCH_ACTIVE_LOW` configuration | `SWITCH_ACTIVE_LOW` configuration |
| **Serial Diagnostics** | 115200 baud, press/release logging | 115200 baud, connection/PTT state logging |
| **Wiring** | Tip → GPIO4, Sleeve → GND | Tip → GPIO4, Sleeve → GND |
| **LED Feedback** | Onboard RGB (GPIO48) red while pressed | Onboard blue LED (GPIO2) while pressed |

### Specific Code Patterns Reused

- **Debounce algorithm**: Edge detection with `millis()` settling timer (25 ms)
- **`readPedal()` helper**: Active-low/active-high abstraction via `SWITCH_ACTIVE_LOW`
- **State variables**: `stablePressed`, `lastReading`, `lastChangeMs`
- **Configuration constants**: `FOOT_PIN`, `DEBOUNCE_MS`, `SWITCH_ACTIVE_LOW`
- **Wiring documentation**: Identical pinout table format

---

## Major Modifications

This project consists of **two independent implementations** for different BLE approaches:

### ESP32-BLE-HID

| Change | Description |
|--------|-------------|
| **Transport Layer** | Replaced USB HID (TinyUSB) with BLE HID (NimBLE + HijelHID_BLEKeyboard) |
| **Target MCU** | ESP32-S3 → Original ESP32 (no native USB) |
| **Key Code** | F13 (0x68) → Spacebar (`KEY_SPACE`) for QSO One compatibility |
| **Connection Handling** | Added BLE pairing/authentication gating, armed state, reconnection logic |
| **All-Keys Release** | Added `keyboard.releaseAll()` on new authenticated connection |
| **Build System** | Arduino IDE board: `ESP32 Dev Module` |
| **Dependencies** | NimBLE-Arduino 2.5.2, HijelHID_BLEKeyboard 0.6.0 |

### ESP32-BLE-GATT

| Change | Description |
|--------|-------------|
| **Transport Layer** | Native BLE GATT service (no HID abstraction) |
| **Communication** | GATT notifications (0x01/0x00) instead of keyboard reports |
| **Service UUIDs** | Standard FFE0 service / FFE1 characteristic |
| **OS Pairing** | Not required — app-level connection only |
| **QSO One Integration** | Detected as standalone PTT button |
| **Dependencies** | NimBLE-Arduino 2.5.2 only |

---

## License Status

### Original Work (qetuo/ESP32-S3-Foot-Switch)

> **✅ Author contacted and approved use.**
>
> The original repository contained no explicit LICENSE file. The author (qetuo) was contacted and granted approval for this derivative work. A new MIT License applies to the code in this repository.

### This Project

| File | License |
|------|---------|
| `ESP32-BLE-HID/*.ino` | MIT License (see `LICENSE`) |
| `ESP32-BLE-GATT/*.ino` | MIT License (see `LICENSE`) |
| `README.md` | CC-BY-4.0 (documentation) |
| `docs/*.md` | CC-BY-4.0 (documentation) |
| `CHANGELOG.md` | CC-BY-4.0 |
| `ATTRIBUTION.md` | CC-BY-4.0 |

---

## Third-Party Libraries

### ESP32-BLE-HID

| Library | Version | License | Source |
|---------|---------|---------|--------|
| NimBLE-Arduino | 2.5.2 | Apache-2.0 | <https://github.com/h2zero/NimBLE-Arduino> |
| HijelHID_BLEKeyboard | 0.6.0 | MIT | <https://github.com/HijelHub/HijelHID_BLEKeyboard> |
| Arduino ESP32 Core | 3.x | LGPL-2.1 | <https://github.com/espressif/arduino-esp32> |

### ESP32-BLE-GATT

| Library | Version | License | Source |
|---------|---------|---------|--------|
| NimBLE-Arduino | 2.5.2 | Apache-2.0 | <https://github.com/h2zero/NimBLE-Arduino> |
| Arduino ESP32 Core | 3.x | LGPL-2.1 | <https://github.com/espressif/arduino-esp32> |

---

## Acknowledgments

- **qetuo** — For the clean, well-documented ESP32-S3 USB HID baseline that demonstrated the debounce pattern, GPIO4 wiring, and overall architecture
- **h2zero** — NimBLE-Arduino BLE stack
- **HijelHub** — HijelHID_BLEKeyboard BLE HID abstraction (BLE-HID only)
- **Espressif** — Arduino ESP32 core and BLE examples

---

## Compliance Checklist

- [x] Source repository credited with URL
- [x] Author credited (GitHub handle)
- [x] Specific adaptations documented
- [x] Major modifications enumerated
- [x] License status of original work disclosed
- [x] Original author contacted for license clarification
- [x] This project's license declared
- [x] Third-party dependencies listed with licenses
- [x] Both codebases (HID and GATT) documented

---

*Generated December 2026. Update if upstream licensing changes.*
