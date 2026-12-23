# ESP32 Bluetooth HID Footswitch

A Bluetooth Low Energy (BLE) HID keyboard footswitch. The ESP32 presents itself to the host as a BLE keyboard and emulates the **spacebar** while a momentary footswitch is held down.

**Project:** ESP32 Bluetooth HID Footswitch  
**Reference firmware:** v1.0.0  
**Station:** N8PWM  
**Verified:** Windows 11 and iPhone (iOS), December 22, 2026

> [!IMPORTANT]
> This guide is for the original ESP32, not the ESP32-S3 Super Mini. The original ESP32 does not have native USB HID/USB-OTG hardware. USB is used for programming, serial diagnostics and power; keyboard events are sent over Bluetooth.
>
> Use **`KEY_SPACE`**, not `KEY_F13`. The F13 implementation did not key QSO One during testing. Changing to the spacebar resolved the problem on Windows, and the same Bluetooth firmware subsequently worked on an iPhone.

## Table of Contents

- [ESP32 Bluetooth HID Footswitch](#esp32-bluetooth-hid-footswitch)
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
  - [Pair with Windows 11](#pair-with-windows-11)
  - [Pair with iPhone and iPad](#pair-with-iphone-and-ipad)
  - [Configure and Test QSO One](#configure-and-test-qso-one)
  - [Daily Operation and Switching Hosts](#daily-operation-and-switching-hosts)
  - [Troubleshooting](#troubleshooting)
  - [Verification Checklist](#verification-checklist)
  - [Reference Firmware](#reference-firmware)
  - [References](#references)

## Features

- Standard BLE HID keyboard interface; no special PTT driver or companion program on the host.
- Momentary operation: press to transmit, hold to continue, release to receive.
- GPIO4 input with internal pull-up resistor.
- 25 ms software debounce to suppress mechanical contact bounce.
- Advertises as **Foot Switch PTT**.
- Requires an authenticated Bluetooth connection before sending keyboard events.
- Requires a stable pedal release before arming after startup or reconnection.
- Sends an all-keys-released report on a new authenticated connection.
- Diagnostics available over USB serial at 115200 baud.
- **Onboard blue LED (GPIO 2) lights when the pedal is pressed (PTT active)**, providing visual transmit status.
- No ESP32-S3, TinyUSB, external pull-up resistor or external USB HID controller required.

## Compatibility

| Platform | Bluetooth keyboard support | QSO One PTT status |
| --- | --- | --- |
| Windows 11 | Yes | **Verified working** |
| iPhone / iOS | Yes | **Verified working** |
| iPad / iPadOS | Expected | Not yet tested |
| Android | Expected | Not yet tested |
| macOS | Expected | Not yet tested |
| Linux | Expected | Not yet tested |

The Windows and iPhone results are based on actual tests by N8PWM. Other platforms, background operation, operation with a locked screen, and loss-of-connection behavior have not been independently verified for this project.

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

| Pedal state | Switch contact | GPIO4 level | HID report |
| --- | --- | --- | --- |
| Released | Open | HIGH (approximately 3.3 V) | Spacebar up |
| Pressed | Closed to ground | LOW (approximately 0 V) | Spacebar down |
| Held | Closed to ground | LOW | Spacebar remains held |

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
8. Install **esp32 by Espressif Systems**, using a stable 3.x version at least 3.3.7 for the specified keyboard library.
9. Restart the IDE if needed and select **Tools → Board → esp32 → ESP32 Dev Module**.

## Install the Required Libraries

| Dependency | Recommended version for this project | Purpose |
| --- | --- | --- |
| esp32 by Espressif Systems | Stable 3.x, ≥ 3.3.7 | ESP32 Arduino board support |
| NimBLE-Arduino by h2zero | 2.5.2 | Bluetooth Low Energy stack |
| HijelHID_BLEKeyboard by Hijel | 0.6.0 | BLE HID keyboard implementation |

### Method A — Arduino Library Manager

1. Open **Sketch → Include Library → Manage Libraries**, or click the Library Manager sidebar icon.
2. Search for `NimBLE-Arduino` (or `NimBLE`).
3. Select the library by **h2zero**, choose version **2.5.2**, and click **Install**.
4. Search for `HijelHID_BLEKeyboard` (or `HijelHID`).
5. Select the library by **Hijel**, choose version **0.6.0**, and click **Install**.
6. If automatic dependency installation is offered, confirm the required dependency is installed.

### Method B — Manual ZIP installation

Download the versioned packages from Arduino's library download server:

- [NimBLE-Arduino 2.5.2 ZIP](https://downloads.arduino.cc/libraries/github.com/h2zero/NimBLE_Arduino-2.5.2.zip)
- [HijelHID_BLEKeyboard 0.6.0 ZIP](https://downloads.arduino.cc/libraries/github.com/HijelHub/HijelHID_BLEKeyboard-0.6.0.zip)

1. Leave the downloaded library ZIP files intact; do not extract them.
2. In Arduino IDE, select **Sketch → Include Library → Add .ZIP Library...**
3. Select `NimBLE_Arduino-2.5.2.zip` and complete the installation.
4. Repeat the operation for `HijelHID_BLEKeyboard-0.6.0.zip`.
5. Restart Arduino IDE.
6. Check **Sketch → Include Library** or Library Manager to confirm the libraries are installed.

> [!NOTE]
> The older T-vK ESP32-BLE-Keyboard library is not the library used by this firmware. Its APIs differ, and some releases have compatibility issues with the newer Arduino ESP32 core.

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

Open the project sketch in Arduino IDE from the `ESP32-BLE-HID/` folder.

Check the configuration near the top of the sketch:

```cpp
constexpr uint8_t FOOT_PIN = 4;
constexpr uint8_t PTT_KEY = KEY_SPACE;
constexpr uint32_t DEBOUNCE_MS = 25;
constexpr bool SWITCH_ACTIVE_LOW = true;
```

> [!NOTE]
> The `HijelHID_BLEKeyboard` constructor uses the third parameter as the **manufacturer name** (shown in Bluetooth device info). Replace `"MYCALL"` with your **operator callsign** (e.g., `"K1ABC"`, `"W1XYZ"`).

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
ESP32 Bluetooth Foot Switch PTT
Version: 1.0.0
Station: MYCALL
Bluetooth keyboard initialized.
Device name: Foot Switch PTT
Waiting for Windows connection...
```

## Pair with Windows 11

1. Power the programmed ESP32 via USB, with the pedal released.
2. Open **Settings → Bluetooth & devices**.
3. Turn Bluetooth on.
4. Select **Add device → Bluetooth**.
5. Choose **Foot Switch PTT** from the discovered devices.
6. Complete pairing as prompted.

The ESP32 should be recognized as a Bluetooth keyboard.

Serial Monitor should display:

```text
Bluetooth connected.
Waiting for pedal release.
Footswitch ready.
```

## Pair with iPhone and iPad

1. Temporarily turn off Bluetooth on the previously connected Windows host.
2. Restart the ESP32, leaving the pedal released.
3. Open **Settings → Bluetooth** on the iPhone or iPad.
4. Turn Bluetooth on and wait for **Foot Switch PTT** under **Other Devices**.
5. Tap the device to pair.
6. Open Notes and place the cursor in a text field. Tap the pedal briefly to confirm that it inserts a space.
7. Close Notes and open QSO One. Test momentary PTT.

The iPhone or iPad may treat the footswitch as an external keyboard. This can change onscreen keyboard behavior.

## Configure and Test QSO One

1. Launch [QSO One](https://qso1.net/) on your paired device.
2. Connect to an appropriate test destination, such as your own quiet Beacon room.
3. Confirm that on-screen PTT works normally. On Windows, also confirm that holding the physical spacebar keys PTT and releasing it unkeys.
4. Keep QSO One in the foreground and use momentary/hold-to-talk PTT.
5. If your version offers a configurable keyboard/PTT binding, select the spacebar or use its learning function.
6. Press the pedal, make a short identified test transmission, and verify that releasing the pedal immediately stops transmission.

| Pedal action | Expected result |
| --- | --- |
| Press | QSO One enters transmit mode |
| Hold | QSO One remains in transmit mode |
| Release | QSO One returns to receive mode |
| Reconnect while held | Firmware waits for release before arming |

The reference firmware logs:

```text
PTT ON - SPACE DOWN
PTT OFF - SPACE UP
```

> [!WARNING]
> A Bluetooth interruption during transmit may prevent a key-up event from reaching QSO One. The firmware resets local state on disconnection and sends a release report on reconnection, but cannot guarantee that the application immediately unkeys when the wireless link fails. Enable the application's transmit timeout where available.

## Daily Operation and Switching Hosts

- USB supplies power; Bluetooth carries the PTT keyboard events.
- Keep the pedal released when powering on or reconnecting.
- Do not leave the pedal pressed when switching applications. The spacebar is also a normal keyboard key.
- The design targets **one active host at a time**.
- To change hosts, disconnect Bluetooth on the current device, restart the ESP32 if necessary, and connect from the desired host.

## Troubleshooting

### Compilation error: library header not found

If `HijelHID_BLEKeyboard.h` or `NimBLEDevice.h` is not found, install both libraries and restart the IDE.

### Bluetooth device not found or pairing fails

- Confirm the ESP32 boots normally and Serial Monitor shows startup messages.
- Ensure Bluetooth is enabled and the host is within range.
- Disconnect other hosts that may already be connected.
- Restart the ESP32; leave the pedal released.
- Forget/remove stale pairing entries on the target device, then pair again.

### Bluetooth is paired but the footswitch does not appear to respond

1. Open Serial Monitor at **115200 baud**.
2. Verify `Bluetooth connected.` and `Footswitch ready.` appear.
3. Release the pedal fully so the firmware can arm.
4. Momentarily jumper the **GPIO4** pin to **GND**, then remove the jumper.

### QSO One sees the button but does not transmit

Verify the firmware uses:

```cpp
constexpr uint8_t PTT_KEY = KEY_SPACE;
```

Test the keyboard report in Notepad (Windows) or Notes (iPhone) with QSO One out of the foreground. If the pedal inserts spaces, the BLE keyboard is working.

## Verification Checklist

- [ ] Bluetooth firmware compiled for the original ESP32.
- [ ] CP2102 detected and Windows driver issue resolved.
- [ ] Firmware uploaded and flash hash verified.
- [ ] QSO One PTT worked in Windows 11 with `KEY_SPACE`.
- [ ] The same spacebar-based firmware worked with QSO One on an iPhone.
- [ ] Verify automatic reconnection after ESP32 power cycle.
- [ ] Verify pedal release is required before arming after reconnect.

## Reference Firmware

See the `ESP32-BLE-HID/` folder for the complete sketch.

## References

- [Arduino IDE downloads](https://www.arduino.cc/en/software)
- [Espressif — Install Arduino ESP32 board support](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html)
- [Silicon Labs — CP210x VCP drivers](https://www.silabs.com/software-and-tools/usb-to-uart-bridge-vcp-drivers?tab=downloads)
- [NimBLE-Arduino](https://github.com/h2zero/NimBLE-Arduino)
- [HijelHID_BLEKeyboard](https://github.com/HijelHub/HijelHID_BLEKeyboard)
- [QSO One](https://qso1.net/)

---

73 de **N8PWM**
