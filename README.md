# ESP32 Bluetooth Footswitch Controllers

Two Bluetooth Low Energy (BLE) footswitch implementations for the original Espressif ESP32 development board, designed to work with [QSO One](https://qso1.net/) and similar applications.

<p align="center">
  <b>Station:</b> N8PWM &nbsp;|&nbsp; <b>Verified:</b> Windows 11 & iOS
</p>

## Overview

This repository contains two approaches to implementing a wireless PTT (push-to-talk) footswitch using an ESP32:

| Project | Method | How It Works | Best For |
|---------|--------|--------------|----------|
| [**ESP32-BLE-HID**](./ESP32-BLE-HID/) | BLE HID Keyboard | Emulates spacebar keypress | General BLE keyboard compatibility |
| [**ESP32-BLE-GATT**](./ESP32-BLE-GATT/) | BLE GATT Notifications | Custom notification service | Native QSO One PTT button integration |

Both implementations:
- Use the **original ESP32 Dev Module** (ESP32-WROOM-32)
- Work with **Windows 11** and **iOS** (iPhone/iPad expected)
- Support Android, macOS, and Linux (not yet tested)
- Feature **GPIO4 momentary footswitch input** with internal pull-up
- Include **25 ms software debounce** for clean switching
- Provide **onboard blue LED (GPIO 2) transmit indicator**
- Output **USB serial diagnostics at 115200 baud**

## Quick Start

1. **Choose your approach:**
   - Use [ESP32-BLE-HID](./docs/README-BLE-HID.md) for standard HID keyboard compatibility
   - Use [ESP32-BLE-GATT](./docs/README-BLE-GATT.md) for native QSO One standalone PTT button support

2. **Wire your footswitch:**
   - Footswitch Tip → GPIO4
   - Footswitch Sleeve → GND
   - (Ring not connected for TRS jacks)

3. **Install Arduino IDE and libraries:**
   - [Arduino IDE 2.x](https://www.arduino.cc/en/software)
   - [ESP32 board support](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html)
   - [NimBLE-Arduino 2.5.2](https://github.com/h2zero/NimBLE-Arduino)
   - For HID: [HijelHID_BLEKeyboard 0.6.0](https://github.com/HijelHub/HijelHID_BLEKeyboard)

4. **Upload firmware and pair:**
   - Select **ESP32 Dev Module** in Arduino IDE
   - Upload the sketch from your chosen project folder
   - Pair with your device following the project-specific instructions

## Project Structure

```
esp32-bluetooth-foot-switch/
├── ESP32-BLE-HID/           # HID keyboard implementation
│   └── ESP32-BLE-HID.ino
├── ESP32-BLE-GATT/          # GATT notification implementation
│   └── ESP32-BLE-GATT.ino
├── docs/
│   ├── README-BLE-HID.md    # Detailed HID documentation
│   └── README-BLE-GATT.md   # Detailed GATT documentation
├── ATTRIBUTION.md           # Third-party credits and license analysis
├── CHANGELOG.md             # Version history
└── LICENSE                  # MIT License
```

## Feature Comparison

| Feature | BLE-HID | BLE-GATT |
|---------|---------|----------|
| **Interface Type** | HID Keyboard | GATT Notifications |
| **Device Name** | "Foot Switch PTT" | "PTT-FootSwitch" |
| **OS Pairing Required** | Yes (Bluetooth settings) | No (app-level only) |
| **QSO One Detection** | As keyboard | As standalone PTT button |
| **Libraries Required** | NimBLE + HijelHID | NimBLE only |
| **Key/Button Value** | Spacebar (KEY_SPACE) | 0x01/0x00 notifications |
| **Best Platform** | Universal HID support | QSO One native integration |

## Hardware Requirements

- Original ESP32 development board (ESP32-WROOM-32 with CP2102 USB-to-UART)
- Normally open, momentary footswitch with isolated contacts
- 3.5 mm TS/TRS jack or hookup wires
- USB data cable (for programming and power)
- Host device with Bluetooth LE support

## Wiring

| Footswitch | ESP32 | Purpose |
|------------|-------|---------|
| Tip (T) | GPIO4 | PTT input (INPUT_PULLUP) |
| Sleeve (S) | GND | Ground reference |
| Ring (R) | — | Not connected |

The onboard blue LED (GPIO 2) indicates transmit status automatically.

## Platform Support

| Platform | BLE-HID Status | BLE-GATT Status |
|----------|----------------|-----------------|
| Windows 11 | ✅ Verified | ✅ Verified |
| iOS (iPhone) | ✅ Verified | ✅ Verified |
| iPadOS | Expected | Expected |
| Android | Expected | Expected |
| macOS | Expected | Expected |
| Linux | Expected | Expected |

## Documentation

- **[BLE-HID Guide](./docs/README-BLE-HID.md)** — Complete setup, pairing, and troubleshooting for the HID keyboard implementation
- **[BLE-GATT Guide](./docs/README-BLE-GATT.md)** — Complete setup and configuration for the GATT notification implementation
- **[ATTRIBUTION.md](./ATTRIBUTION.md)** — Credits and third-party license information
- **[CHANGELOG.md](./CHANGELOG.md)** — Version history and release notes

## Firmware Versions

Both projects currently at **v1.0.0** — see [CHANGELOG.md](./CHANGELOG.md) for details.

## Troubleshooting

Each project has platform-specific troubleshooting in its documentation. Common issues:

- **Upload fails:** Hold BOOT, press EN, release BOOT, then upload
- **No COM port:** Install [CP210x driver](https://www.silabs.com/software-and-tools/usb-to-uart-bridge-vcp-drivers)
- **Library not found:** Install all dependencies and restart Arduino IDE

## Acknowledgments

- **qetuo** — Original ESP32-S3 USB HID baseline
- **h2zero** — NimBLE-Arduino BLE stack
- **HijelHub** — HijelHID_BLEKeyboard library (BLE-HID only)
- **Espressif** — Arduino ESP32 core

See [ATTRIBUTION.md](./ATTRIBUTION.md) for complete credits and license analysis.

## License

This project is licensed under the MIT License — see [LICENSE](./LICENSE) for details.

---

<p align="center"><b>73 de N8PWM</b></p>
