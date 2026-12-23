# ESP32 Bluetooth GATT Footswitch

A Bluetooth Low Energy (BLE) GATT notification footswitch for QSO One. The ESP32 exposes a custom GATT service that QSO One detects as a standalone PTT button, sending notifications (0x01 pressed, 0x00 released) without requiring OS-level HID keyboard pairing.

**Project:** ESP32 Bluetooth GATT Footswitch  
**Reference firmware:** v1.0.0  
**Station:** N8PWM  
**Verified:** Windows 11 and iPhone (iOS), December 2026

> [!IMPORTANT]
> This method uses **BLE GATT notifications** rather than HID keyboard emulation. This is how QSO One locates and communicates with standalone PTT buttons. No OS pairing or keyboard driver is required.

## Table of Contents

- [ESP32 Bluetooth GATT Footswitch](#esp32-bluetooth-gatt-footswitch)
  - [Table of Contents](#table-of-contents)
  - [Features](#features)
  - [Compatibility](#compatibility)
  - [Hardware Requirements](#hardware-requirements)
  - [Wiring and Connections](#wiring-and-connections)
  - [Install Arduino IDE and ESP32 Support](#install-arduino-ide-and-esp32-support)
    - [1. Install Arduino IDE](#1-install-arduino-ide)
    - [2. Add the Espressif board package](#2-add-the-espressif-board-package)
  - [Install the Required Libraries](#install-the-required-libraries)
    - [Method A — Arduino Library Manager](#method-a--arduino-library-manager)
    - [Method B — Manual ZIP installation](#method-b--manual-zip-installation)
  - [Configure Arduino IDE](#configure-arduino-ide)
    - [Windows USB-to-UART driver (CP2102)](#windows-usb-to-uart-driver-cp2102)
  - [Prepare the Firmware](#prepare-the-firmware)
  - [Compile and Upload](#compile-and-upload)
  - [Configure QSO One](#configure-qso-one)
  - [Daily Operation and Switching Hosts](#daily-operation-and-switching-hosts)
  - [Troubleshooting](#troubleshooting)
  - [Verification Checklist](#verification-checklist)
  - [Reference Firmware](#reference-firmware)
  - [References](#references)

## Features

- Native BLE GATT notification interface; QSO One detects it as a standalone PTT button.
- No OS-level Bluetooth pairing or HID keyboard driver required.
- Momentary operation: press to transmit, hold to continue, release to receive.
- GPIO4 input with internal pull-up resistor.
- 25 ms software debounce to suppress mechanical contact bounce.
- Advertises as **PTT-FootSwitch**.
- Uses standard BLE Service UUID `FFE0` and Characteristic UUID `FFE1`.
- Sends 0x01 notification on pedal press, 0x00 notification on pedal release.
- Requires notification subscription (client connection) before sending PTT events.
- Requires a stable pedal release before arming after startup or reconnection.
- Diagnostics available over USB serial at 115200 baud.
- **Onboard blue LED (GPIO 2) lights when the pedal is pressed (PTT active)**, providing visual transmit status.
- No ESP32-S3, TinyUSB, external pull-up resistor or USB HID support required.

## Compatibility

| Platform | BLE GATT support | QSO One PTT status |
| --- | --- | --- |
| Windows 11 | Yes | **Verified working** |
| iPhone / iOS | Yes | **Verified working** |
| iPad / iPadOS | Expected | Not yet tested |
| Android | Expected | Not yet tested |
| macOS | Expected | Not yet tested |
| Linux | Expected | Not yet tested |

The Windows and iPhone results are based on actual tests by N8PWM. Other platforms have not been independently verified for this project.

| ESP32 board | Arduino IDE target | Notes |
| --- | --- | --- |
| Original ESP32 development board (e.g., ESP32-WROOM-32) | ESP32 Dev Module | Target of this guide; tested with CP2102 USB-to-UART bridge |
| ESP32-S3 | ESP32S3 Dev Module | Different target; not covered by these board settings |
| Other ESP32 variants | Board-specific | Check Bluetooth support, pinout and library compatibility |

## Hardware Requirements

- An original ESP32 development board with USB-to-UART interface (the tested board uses a Silicon Labs CP2102).
- A normally open, momentary footswitch with isolated, voltage-free contacts.
- Two hookup wires or a 3.5 mm mono (TS) or stereo (TRS) jack matching the pedal.
- A USB **data** cable suited to the development board, for programming and power.
- A Windows computer with Bluetooth LE support, or an iPhone running QSO One.
- Optional: project enclosure, strain relief, terminal block and insulating mounting hardware.

## Wiring and Connections

Disconnect USB power before making connections. Locate the board's actual GPIO labels; do not count physical header positions.

| Footswitch contact | ESP32 connection | Purpose |
| --- | --- | --- |
| Tip (T) | GPIO4 (may be marked IO4, D4 or 4) | Momentary PTT input |
| Sleeve (S) | GND | Ground |
| Ring (R, TRS only) | Leave unconnected | Not used |

The onboard blue LED (GPIO 2) is used as a transmit indicator and requires no external wiring.

```text
           Normally open footswitch
          (closes when pedal is down)

GPIO4 -----------o / o----------- GND
  |                                 |
  +--- 3.5 mm jack TIP               +--- 3.5 mm jack SLEEVE

      3.5 mm jack RING: not connected
```

The firmware configures GPIO4 using `INPUT_PULLUP`. No external resistor is necessary for a short, simple switch connection.

| Pedal state | Switch contact | GPIO4 level | GATT notification |
| --- | --- | --- | --- |
| Released | Open | HIGH (approximately 3.3 V) | 0x00 |
| Pressed | Closed to ground | LOW (approximately 0 V) | 0x01 |
| Held | Closed to ground | LOW | 0x01 (no repeat) |

> [!CAUTION]
> GPIO4 is a 3.3 V logic input. Connect only a passive, isolated switch between GPIO4 and GND. Do not apply 5 V, 12 V, microphone bias, radio keying voltage or other external voltage to this pin. This is a computer PTT controller, not a direct electrical interface to a transmitter or amplifier.

If the footswitch is unfamiliar, use a multimeter in continuity mode with the pedal disconnected from the ESP32. A normally open pedal should show no continuity between tip and sleeve when released and continuity when pressed. If it has normally closed contacts, change `SWITCH_ACTIVE_LOW` to `false` in the firmware.

## Install Arduino IDE and ESP32 Support

### 1. Install Arduino IDE

Download and install [Arduino IDE](https://www.arduino.cc/en/software). Arduino IDE 2.x is recommended.

### 2. Add the Espressif board package

1. Launch Arduino IDE.
2. Open **File → Preferences** (on macOS, use the Arduino IDE application preferences).
3. In **Additional Boards Manager URLs**, add the official stable Espressif package index:

   ```text
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```

4. Keep any other board manager URLs already configured.
5. Save the preferences.
6. Open **Tools → Board → Boards Manager**, or use the Boards Manager sidebar.
7. Search for `esp32`.
8. Install **esp32 by Espressif Systems**, using a stable 3.x version.
9. Restart the IDE if needed and select **Tools → Board → esp32 → ESP32 Dev Module**.

## Install the Required Libraries

| Dependency | Recommended version | Purpose |
| --- | --- | --- |
| esp32 by Espressif Systems | Stable 3.x | ESP32 Arduino board support |
| NimBLE-Arduino by h2zero | 2.5.2 | Bluetooth Low Energy stack |

### Method A — Arduino Library Manager

1. Open **Sketch → Include Library → Manage Libraries**, or click the Library Manager sidebar icon.
2. Search for `NimBLE-Arduino` (or `NimBLE`).
3. Select the library by **h2zero**, choose version **2.5.2**, and click **Install**.
4. Restart Arduino IDE.

### Method B — Manual ZIP installation

Download from Arduino's library download server:

- [NimBLE-Arduino 2.5.2 ZIP](https://downloads.arduino.cc/libraries/github.com/h2zero/NimBLE_Arduino-2.5.2.zip)

1. Leave the downloaded library ZIP file intact; do not extract it.
2. In Arduino IDE, select **Sketch → Include Library → Add .ZIP Library...**
3. Select `NimBLE_Arduino-2.5.2.zip` and complete the installation.
4. Restart Arduino IDE.
5. Check **Sketch → Include Library** to confirm the library is installed.

## Configure Arduino IDE

Connect the board by USB. Select the original ESP32 target and use the following starting values under **Tools**.

| Setting | Value |
| --- | --- |
| Board | ESP32 Dev Module |
| Port | The COM port associated with the ESP32 USB-to-UART bridge |
| Upload Speed | 115200 |
| CPU Frequency | 240 MHz |
| Flash Frequency | 80 MHz |
| Flash Mode | DIO |
| Flash Size | 4 MB (32 Mb), if appropriate for your board |
| Partition Scheme | Default for the selected flash size |
| PSRAM | Disabled, unless the board specifically has PSRAM |
| Core Debug Level | None |
| Erase All Flash Before Sketch Upload | Disabled for normal updates |
| Serial Monitor baud rate | 115200 |

If a setting is not listed, retain the board package default.

### Windows USB-to-UART driver (CP2102)

On the tested board, Windows detected the CP2102 interface but initially did not provide its usable virtual serial port. Installing the correct driver resolved the issue.

1. Download the [CP210x Universal Windows Driver](https://www.silabs.com/software-and-tools/usb-to-uart-bridge-vcp-drivers?tab=downloads) from Silicon Labs.
2. Extract the **driver** ZIP archive.
3. Find `silabser.inf` in the extracted package.
4. Right-click it and select **Install**, or open an administrator PowerShell session in that directory and run:

   ```powershell
   pnputil.exe /add-driver ".\silabser.inf" /install
   ```

5. Disconnect and reconnect the ESP32.
6. In Device Manager, expand **Ports (COM & LPT)**. Identify the new Silicon Labs CP210x COM port.
7. Select the matching port in Arduino IDE.

## Prepare the Firmware

Open the project sketch in Arduino IDE from the `ESP32-BLE-GATT/` folder.

Check the configuration near the top of the sketch:

```cpp
constexpr uint8_t FOOT_PIN = 4;
constexpr uint8_t LED_PIN = 2;
constexpr uint32_t DEBOUNCE_MS = 25;
constexpr bool SWITCH_ACTIVE_LOW = true;

#define DEVICE_NAME "PTT-FootSwitch"
#define SERVICE_UUID "FFE0"
#define CHARACTERISTIC_UUID "FFE1"
```

- `FOOT_PIN` — GPIO number connected to the footswitch tip.
- `LED_PIN` — GPIO for the onboard blue LED (transmit indicator).
- `DEBOUNCE_MS` — duration required for a stable input.
- `SWITCH_ACTIVE_LOW` — `true` for normally open contacts, `false` for normally closed contacts.
- `DEVICE_NAME` — Bluetooth device name shown in QSO One.
- `SERVICE_UUID` — BLE service UUID (FFE0 is the standard PTT service).
- `CHARACTERISTIC_UUID` — BLE characteristic UUID (FFE1 is the standard PTT characteristic).

Replace `"MYCALL"` in the serial output with your operator callsign:

```cpp
Serial.println("Station: MYCALL");
```

The reference firmware uses the onboard blue LED (GPIO 2) as a transmit indicator.

## Compile and Upload

1. Connect the ESP32 directly to the computer with a known-good USB data cable.
2. Select **ESP32 Dev Module** and the correct COM port.
3. Click **Verify** (checkmark). Resolve compilation errors before proceeding.
4. Close Serial Monitor and any other program using the COM port.
5. Click **Upload** (right arrow).
6. Wait for flashing and verification.
7. Open **Tools → Serial Monitor**, set the baud rate to **115200**.

Expected startup output:

```text
================================
ESP32 Native BLE GATT Foot Switch
Version: 1.0.0
Station: MYCALL
================================
BLE GATT server initialized.
Device: PTT-FootSwitch
Service UUID: FFE0
Characteristic UUID: FFE1
Waiting for BLE client...
```

## Configure QSO One

1. Launch [QSO One](https://qso1.net/) on your Windows computer or iPhone.
2. Open QSO One settings and navigate to the PTT or footswitch configuration.
3. QSO One should detect the **PTT-FootSwitch** device automatically when the ESP32 is powered on.
4. Select **PTT-FootSwitch** as the PTT source.
5. Connect to an appropriate test destination, such as your own quiet Beacon room.
6. Press the pedal, make a short identified test transmission, and verify that releasing the pedal immediately stops transmission.

| Pedal action | Expected result |
| --- | --- |
| Press | QSO One enters transmit mode |
| Hold | QSO One remains in transmit mode |
| Release | QSO One returns to receive mode |
| Reconnect while held | Firmware waits for release before arming |

The reference firmware logs:

```text
BLE client connected.
Waiting for notification subscription.
PTT notifications enabled.
Footswitch ready.
PTT ON - 0x01
PTT OFF - 0x00
```

> [!WARNING]
> A Bluetooth interruption during transmit may prevent a notification from reaching QSO One. The firmware resets local state on disconnection, but cannot guarantee that the application immediately unkeys when the wireless link fails. Enable the application's transmit timeout where available.

## Daily Operation and Switching Hosts

- USB supplies power; Bluetooth carries the GATT PTT notifications.
- Keep the pedal released when powering on or reconnecting.
- When switching hosts, close QSO One on the current device before opening it on the new device.
- The design targets **one active host at a time**.
- If the target cannot connect, restart the ESP32 and try again.

## Troubleshooting

### Compilation error: library header not found

If `NimBLEDevice.h` is not found, install the NimBLE-Arduino library and restart the IDE.

### QSO One does not detect the device

1. Confirm the ESP32 boots normally and Serial Monitor shows startup messages.
2. Ensure Bluetooth is enabled and the host is within range.
3. Check that no other QSO One instance is already connected to the footswitch.
4. Restart the ESP32; leave the pedal released.
5. In QSO One settings, look for **PTT-FootSwitch** in the available devices list.

### Device detected but PTT does not work

1. Open Serial Monitor at **115200 baud**.
2. Verify `BLE client connected.` and `PTT notifications enabled.` appear.
3. Release the pedal fully so the firmware displays `Footswitch ready.`
4. Momentarily jumper the **GPIO4** pin to **GND**, then remove the jumper.
5. Look for `PTT ON - 0x01` and `PTT OFF - 0x00` messages.

If the jumper works but the footswitch does not, verify tip/sleeve contacts, normally open versus normally closed wiring, and continuity.

### Connection drops or is unstable

- Ensure the ESP32 has adequate power (use a quality USB cable).
- Check for Bluetooth interference from other 2.4 GHz devices.
- Keep the ESP32 within 3-5 meters of the host device for best reliability.

## Verification Checklist

- [ ] GATT firmware compiled for the original ESP32.
- [ ] CP2102 detected and Windows driver issue resolved.
- [ ] Firmware uploaded and flash hash verified.
- [ ] QSO One detects **PTT-FootSwitch** on Windows 11.
- [ ] QSO One detects **PTT-FootSwitch** on iPhone.
- [ ] PTT works correctly with press/hold/release on both platforms.
- [ ] Pedal release is required before arming after reconnect.
- [ ] Onboard LED lights when pedal is pressed.

## Reference Firmware

See the `ESP32-BLE-GATT/` folder for the complete sketch.

## References

- [Arduino IDE downloads](https://www.arduino.cc/en/software)
- [Espressif — Install Arduino ESP32 board support](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html)
- [Silicon Labs — CP210x VCP drivers](https://www.silabs.com/software-and-tools/usb-to-uart-bridge-vcp-drivers?tab=downloads)
- [NimBLE-Arduino](https://github.com/h2zero/NimBLE-Arduino)
- [QSO One](https://qso1.net/)

---

73 de **N8PWM**
