# ESP32 Bluetooth Footswitch PTT for QSO One

A simple, USB-powered Bluetooth push-to-talk (PTT) footswitch interface using the **original Espressif ESP32** development board. The ESP32 presents itself to the host as a Bluetooth Low Energy (BLE) HID keyboard and emulates the **spacebar** while a momentary footswitch is held down.

**Project:** ESP32 Bluetooth Footswitch PTT  
**Reference firmware:** v1.0.0  
**Station:** N8PWM  
**Verified:** Windows 11 and iPhone (iOS), December 22, 2026

> [!IMPORTANT]
> This guide is for the original ESP32, not the ESP32-S3 Super Mini. The original ESP32 does not have native USB HID/USB-OTG hardware. USB is used for programming, serial diagnostics and power; keyboard events are sent over Bluetooth.
>
> Use **`KEY_SPACE`**, not `KEY_F13`. The F13 implementation did not key QSO One during testing. Changing to the spacebar resolved the problem on Windows, and the same Bluetooth firmware subsequently worked on an iPhone.

## Table of Contents

- [ESP32 Bluetooth Footswitch PTT for QSO One](#esp32-bluetooth-footswitch-ptt-for-qso-one)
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
    - [Method B — Manual ZIP installation (used when the libraries were not listed)](#method-b--manual-zip-installation-used-when-the-libraries-were-not-listed)
  - [Configure Arduino IDE](#configure-arduino-ide)
    - [Windows USB-to-UART driver (CP2102)](#windows-usb-to-uart-driver-cp2102)
  - [Prepare the Firmware](#prepare-the-firmware)
  - [Compile and Upload](#compile-and-upload)
  - [Pair with Windows 11](#pair-with-windows-11)
  - [Pair with iPhone and iPad](#pair-with-iphone-and-ipad)
  - [Configure and Test QSO One](#configure-and-test-qso-one)
  - [Daily Operation and Switching Hosts](#daily-operation-and-switching-hosts)
  - [Troubleshooting](#troubleshooting)
    - [Compilation error: Set Tools \> USB Mode to 'USB-OTG (TinyUSB)'](#compilation-error-set-tools--usb-mode-to-usb-otg-tinyusb)
    - [Compilation error: library header not found](#compilation-error-library-header-not-found)
    - [Compilation error near delay(1) or an unexpected closing brace](#compilation-error-near-delay1-or-an-unexpected-closing-brace)
    - [ESP32 is not recognized by Windows](#esp32-is-not-recognized-by-windows)
    - [Failed to connect to ESP32: No serial data received](#failed-to-connect-to-esp32-no-serial-data-received)
    - [Bluetooth device not found or pairing fails](#bluetooth-device-not-found-or-pairing-fails)
    - [Bluetooth is paired but the footswitch does not appear to respond](#bluetooth-is-paired-but-the-footswitch-does-not-appear-to-respond)
    - [QSO One sees the button but does not transmit](#qso-one-sees-the-button-but-does-not-transmit)
    - [Transmit remains active or repeated key events occur](#transmit-remains-active-or-repeated-key-events-occur)
  - [Verification Checklist](#verification-checklist)
  - [Reference Firmware](#reference-firmware)
  - [Revision History](#revision-history)
  - [References](#references)
  - [Project Files](#project-files)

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

The exact Arduino ESP32 package version installed on the tested computer was not recorded. The dependency versions below are the versions selected for the successful setup; do not assume their combination has been tested on every ESP32 board.

## Install the Required Libraries

| Dependency | Recommended version for this project | Purpose |
| --- | --- | --- |
| esp32 by Espressif Systems | Stable 3.x, ≥ 3.3.7 | ESP32 Arduino board support |
| NimBLE-Arduino by h2zero | 2.5.2 | Bluetooth Low Energy stack |
| HijelHID_BLEKeyboard by Hijel | 0.6.0 | BLE HID keyboard implementation |

The original USB-based sketch's `USB.h` and `USBHIDKeyboard.h` libraries are not used. A separate installation of TinyUSB or the ESP32-S3 board package is unnecessary.

### Method A — Arduino Library Manager

1. Open **Sketch → Include Library → Manage Libraries**, or click the Library Manager sidebar icon.
2. Search for `NimBLE-Arduino` (or `NimBLE`).
3. Select the library by **h2zero**, choose version **2.5.2**, and click **Install**.
4. Search for `HijelHID_BLEKeyboard` (or `HijelHID`).
5. Select the library by **Hijel**, choose version **0.6.0**, and click **Install**.
6. If automatic dependency installation is offered, confirm the required dependency is installed.

### Method B — Manual ZIP installation (used when the libraries were not listed)

Download the versioned packages from Arduino's library download server:

- [NimBLE-Arduino 2.5.2 ZIP](https://downloads.arduino.cc/libraries/github.com/h2zero/NimBLE_Arduino-2.5.2.zip)
- [HijelHID_BLEKeyboard 0.6.0 ZIP](https://downloads.arduino.cc/libraries/github.com/HijelHub/HijelHID_BLEKeyboard-0.6.0.zip)

If a direct download is unavailable, use the projects' GitHub releases or Arduino library catalog pages listed in [References](#references).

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

If a setting is not listed, retain the board package default. Flash size, flash speed and PSRAM must match the physical module. **USB Mode → USB-OTG (TinyUSB)** and **USB CDC On Boot** are not required and are normally absent for the original ESP32.

### Windows USB-to-UART driver (CP2102)

On the tested board, Windows detected the CP2102 interface but initially did not provide its usable virtual serial port. Installing the correct driver resolved the issue.

1. Download the [CP210x Universal Windows Driver](https://www.silabs.com/software-and-tools/usb-to-uart-bridge-vcp-drivers?tab=downloads) from Silicon Labs.
2. Extract the **driver** ZIP archive. (Unlike Arduino library ZIPs, the driver must be extracted.)
3. Find `silabser.inf` in the extracted package.
4. Right-click it and select **Install**, or open an administrator PowerShell session in that directory and run:

   ```powershell
   pnputil.exe /add-driver ".\silabser.inf" /install
   ```

5. Disconnect and reconnect the ESP32.
6. In Device Manager, expand **Ports (COM & LPT)**. Identify the new Silicon Labs CP210x COM port.

   Alternatively:

   ```powershell
   Get-PnpDevice -Class Ports -PresentOnly |
       Format-Table Status, FriendlyName, InstanceId -AutoSize
   ```

7. Select the matching port in Arduino IDE. Do not assume an existing COM port necessarily belongs to the ESP32.

The CP210x driver is needed for USB programming or serial monitoring, not for the BLE keyboard on Windows or iOS. Other boards may use a CH340 or another USB-to-UART chip; install the driver appropriate to that actual chip.

## Prepare the Firmware

Open the project sketch in Arduino IDE. If the project still has the original ESP32-S3 USB sketch, create a separate sketch for the Bluetooth version, or replace the entire old sketch with the [reference firmware](#reference-firmware). Do not append one complete sketch to another.

A suitable name for a new sketch is:

```text
esp32_bluetooth_foot_switch_ptt/
└── esp32_bluetooth_foot_switch_ptt.ino
```

Arduino expects the primary `.ino` file and sketch folder to have the same base name. Do not place both independent sketches in the same sketch directory: Arduino compiles the `.ino` files together.

Check the configuration near the top of the Bluetooth sketch:

```cpp
constexpr uint8_t FOOT_PIN = 4;
constexpr uint8_t PTT_KEY = KEY_SPACE;
constexpr uint32_t DEBOUNCE_MS = 25;
constexpr bool SWITCH_ACTIVE_LOW = true;
```

- `FOOT_PIN` — GPIO number connected to the footswitch tip.
- `PTT_KEY` — spacebar; this is the working QSO One key assignment.
- `DEBOUNCE_MS` — duration required for a stable input.
- `SWITCH_ACTIVE_LOW` — `true` for normally open contacts, `false` for normally closed contacts.

> [!NOTE]
> The `HijelHID_BLEKeyboard` constructor uses the third parameter as the **manufacturer name** (shown in Bluetooth device info). Replace `"MYCALL"` with your **operator callsign** (e.g., `"K1ABC"`, `"W1XYZ"`). This is also printed to Serial Monitor on startup.

The reference firmware uses the onboard blue LED (GPIO 2) as a transmit indicator. Original ESP32 development boards typically have this LED; pin assignment may vary by board.

## Compile and Upload

1. Connect the ESP32 directly to the computer with a known-good USB data cable.
2. Select **ESP32 Dev Module** and the correct CP210x COM port (or the port for your board's USB bridge).
3. Click **Verify** (checkmark). Resolve compilation errors before proceeding.
4. Close Serial Monitor and any other program using the COM port.
5. Click **Upload** (right arrow).
6. Wait for flashing and verification. A successful upload normally ends with:

   ```text
   Verifying written data...
   Hash of data verified.

   Hard resetting via RTS pin...
   ```

7. Open **Tools → Serial Monitor**, set the baud rate to **115200**, and briefly press **EN** (reset) if startup messages are not visible.

Expected startup output in the reference firmware:

```text
ESP32 Bluetooth Foot Switch PTT
Version: 1.0.0
Station: MYCALL
Bluetooth keyboard initialized.
Device name: Foot Switch PTT
Waiting for Windows or mobile connection...
```

If upload fails at `Connecting...`, follow the bootloader and COM-port troubleshooting instructions below.

## Pair with Windows 11

1. Power the programmed ESP32 via USB, with the pedal released.
2. Open **Settings → Bluetooth & devices**.
3. Turn Bluetooth on.
4. Select **Add device → Bluetooth**.
5. Choose **Foot Switch PTT** from the discovered devices.
6. Complete pairing as prompted.

The ESP32 should be recognized as a Bluetooth keyboard. The firmware uses the library's default no-passkey pairing mode; pair it only with your intended host in a trusted environment.

Serial Monitor should display:

```text
Bluetooth connected.
Waiting for pedal release.
Footswitch ready.
```

Windows will generally reconnect after a restart or power cycle when both devices are available. Test reconnection on your actual system before relying on it.

## Pair with iPhone and iPad

The original ESP32 Bluetooth firmware with `KEY_SPACE` has been successfully tested on an iPhone. iPad use is expected to be similar but has not yet been verified.

1. Temporarily turn off Bluetooth on the previously connected Windows host or disconnect the footswitch from that host.
2. Restart the ESP32, leaving the pedal released.
3. Open **Settings → Bluetooth** on the iPhone or iPad.
4. Turn Bluetooth on and wait for **Foot Switch PTT** under **Other Devices**.
5. Tap the device to pair.
6. Open Notes and place the cursor in a text field. Tap the pedal briefly to confirm that it inserts a space.
7. Close Notes and open QSO One. Test momentary PTT.

No Arduino IDE, separate mobile keyboard driver or USB data connection to the phone is required during operation. The ESP32 still needs USB power from a computer or suitable USB power adapter.

The iPhone or iPad may treat the footswitch as an external keyboard. This can change onscreen keyboard behavior or how accessibility keyboard commands operate.

## Configure and Test QSO One

1. Launch [QSO One](https://qso1.net/) on your paired device.
2. Connect to an appropriate test destination, such as your own quiet Beacon room.
3. Confirm that on-screen PTT works normally. On Windows, also confirm that holding the physical spacebar keys PTT and releasing it unkeys.
4. Keep QSO One in the foreground and use momentary/hold-to-talk PTT rather than toggle mode if the app provides a choice.
5. If your version offers a configurable keyboard/PTT binding, select the spacebar or use its learning function to record the pedal.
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

If you changed only the key constant in an older sketch, the Serial Monitor may still say F13. Those strings are diagnostic labels only; update them to match the actual key.

> [!WARNING]
> A Bluetooth interruption during transmit may prevent a key-up event from reaching QSO One. The firmware resets local state on disconnection and sends a release report on reconnection, but cannot guarantee that the application immediately unkeys when the wireless link fails. Enable the application's transmit timeout where available. Verify release and timeout behavior on a quiet test destination, and disconnect or use the on-screen PTT control immediately if the app remains keyed.

## Daily Operation and Switching Hosts

- USB supplies power; Bluetooth carries the PTT keyboard events.
- Arduino IDE and Serial Monitor can be closed after programming.
- Keep the pedal released when powering on or reconnecting.
- Do not leave the pedal pressed when switching applications. The spacebar is also a normal keyboard key, so it can insert spaces or activate controls in unrelated applications.
- The design targets **one active host at a time**. Simultaneous control of multiple computers or phones is not a supported or tested feature.
- To change hosts, disconnect Bluetooth on the current device, restart the ESP32 if necessary, and connect from the desired host.
- If the target cannot connect, remove/forget the device on the previous and new hosts as needed, then pair again.
- Auto-reconnect, app focus, background operation and locked-screen behavior depend on the host OS and application.

## Troubleshooting

### Compilation error: Set Tools > USB Mode to 'USB-OTG (TinyUSB)'

```text
#error "Set Tools > USB Mode to 'USB-OTG (TinyUSB)' before uploading this sketch."
```

This means the original ESP32-S3 USB sketch is still being compiled. The original ESP32 cannot emulate a native USB keyboard. Replace that sketch with the BLE firmware, choose **ESP32 Dev Module**, and remove the USB-specific includes, compilation guard and S3 RGB LED dependencies. Do not merely remove the error directive from the USB sketch.

### Compilation error: library header not found

If `HijelHID_BLEKeyboard.h` or `NimBLEDevice.h` is not found, install both libraries using the manual ZIP instructions. Verify the exact names and versions above and restart the IDE. Check compiler output for duplicate libraries or an incompatible ESP32 core.

### Compilation error near delay(1) or an unexpected closing brace

```text
expected constructor, destructor, or type conversion before '(' token
expected declaration before '}' token
```

Ensure there is only one complete `setup()` and one complete `loop()`. A duplicate trailing `delay(1);` and closing brace outside the function caused this error in the earlier USB sketch. Replace the whole file instead of appending code.

### ESP32 is not recognized by Windows

1. Unplug the board.
2. Open PowerShell and run the following detection test:

   ```powershell
   $before = Get-PnpDevice -PresentOnly |
       Select-Object InstanceId, FriendlyName

   Read-Host "Connect the ESP32, wait a few seconds, and press Enter"

   $after = Get-PnpDevice -PresentOnly |
       Select-Object InstanceId, FriendlyName

   Compare-Object $before $after -Property InstanceId, FriendlyName |
       Format-Table -AutoSize
   ```

3. Look for a newly detected USB-to-UART interface. On the tested board it was:

   ```text
   USB\VID_10C4&PID_EA60\0001
   CP2102 USB to UART Bridge Controller
   ```

4. Check its device class and status:

   ```powershell
   Get-PnpDevice -PresentOnly |
       Where-Object { $_.InstanceId -like '*VID_10C4&PID_EA60*' } |
       Format-List Status, Class, FriendlyName, InstanceId, Problem
   ```

5. Check whether a COM port appears:

   ```powershell
   Get-PnpDevice -Class Ports -PresentOnly |
       Format-Table Status, FriendlyName, InstanceId -AutoSize
   ```

| Observation | Next step |
| --- | --- |
| No new PnP device | Try a known USB data cable, another USB port and direct connection without a hub |
| CP2102 detected but no matching COM port | Install the official Silicon Labs CP210x VCP driver |
| Unknown USB device | Check Device Manager error code, cable and hardware; identify the actual bridge chipset |
| COM port present but upload fails | Confirm the correct COM port and enter bootloader mode manually |
| Existing USB Serial Port, e.g., COM4 | Verify its instance ID; it may be another serial device |

### Failed to connect to ESP32: No serial data received

```text
A fatal error occurred: Failed to connect to ESP32: No serial data received.
Failed uploading: uploading error: exit status 2
```

This is an upload or bootloader communication failure, not a C++ compilation error.

1. Verify **ESP32 Dev Module**, the correct COM port and upload speed **115200**.
2. Close Serial Monitor and other serial applications.
3. Disconnect the footswitch temporarily and try a known-good data cable.
4. Start an upload. When Arduino displays `Connecting...`:
   - Hold **BOOT** (GPIO0).
   - Briefly press and release **EN** (reset) while still holding BOOT.
   - Release BOOT once the chip is detected or writing begins.
5. After a successful upload, release both buttons and briefly press EN if the firmware does not start automatically.

On some boards, it is easier to enter the bootloader before initiating the upload: hold BOOT, press and release EN, release BOOT, then start the upload. Do not use random header pins to enter boot mode.

If the error specifically says ESP32-S3 while using the original ESP32, select the proper board target. See [Espressif esptool troubleshooting](https://docs.espressif.com/projects/esptool/en/latest/esp32/troubleshooting.html).

### Bluetooth device not found or pairing fails

- Confirm the ESP32 boots normally and Serial Monitor shows startup messages.
- Ensure Bluetooth is enabled and the host is within range.
- Disconnect other hosts that may already be connected.
- Restart the ESP32; leave the pedal released.
- Forget/remove stale pairing entries on the target device, then pair again.
- If the device appears but authentication does not complete, consult the library's pairing and bond-management documentation. Clearing firmware bonds removes stored pairings and requires pairing again; do not clear them on every normal startup.
- If the device still will not advertise, verify that this is the original Bluetooth-capable ESP32 and that the correct reference firmware was uploaded.

### Bluetooth is paired but the footswitch does not appear to respond

1. Open Serial Monitor at **115200 baud**.
2. Verify `Bluetooth connected.` and `Footswitch ready.` appear.
3. Release the pedal fully so the firmware can arm.
4. Momentarily jumper the **GPIO4** pin to **GND**, then remove the jumper. Use only these two verified pins.
5. Look for PTT ON and PTT OFF messages.

If the jumper works but the footswitch does not, verify tip/sleeve contacts, normally open versus normally closed wiring, and continuity. If the log changes but the host does not respond, test the HID key independently before changing GPIO wiring.

### QSO One sees the button but does not transmit

This was observed with the original `KEY_F13` assignment.

1. Test QSO One's on-screen PTT and, on Windows, the physical keyboard's spacebar.
2. Verify the firmware uses:

   ```cpp
   constexpr uint8_t PTT_KEY = KEY_SPACE;
   ```

3. Recompile and upload if it still uses F13.
4. Test the keyboard report in Notepad (Windows) or Notes (iPhone) with QSO One out of the foreground or disconnected.
5. If the pedal inserts spaces, the BLE keyboard itself is working. Focus QSO One, confirm the configured PTT mode/binding and test again on a quiet destination.

For a more precise Windows test, the following PowerShell script monitors the spacebar's current pressed/released state. Close or disconnect QSO One before running the test to avoid unintentionally keying a live connection. Press Ctrl+C to stop.

```powershell
if (-not ("PTTKeyboardTest" -as [type])) {
    Add-Type @"
using System.Runtime.InteropServices;
public class PTTKeyboardTest {
    [DllImport("user32.dll")]
    public static extern short GetAsyncKeyState(int vKey);
}
"@
}

$previous = $false
Write-Host "Monitoring SPACE. Press Ctrl+C to exit."

while ($true) {
    $pressed = ([PTTKeyboardTest]::GetAsyncKeyState(0x20) -band 0x8000) -ne 0
    if ($pressed -ne $previous) {
        if ($pressed) {
            Write-Host "SPACE PRESSED"
        } else {
            Write-Host "SPACE RELEASED"
        }
        $previous = $pressed
    }
    Start-Sleep -Milliseconds 10
}
```

### Transmit remains active or repeated key events occur

- Ensure the app is in momentary/hold-to-talk mode, not latching/toggle mode.
- Check that releasing the pedal produces a PTT OFF message and a spacebar release on the host.
- Verify the pedal is momentary rather than latching and that GPIO4 returns HIGH on release.
- Confirm the 25 ms debounce setting remains in place.
- Remember that normal keyboard auto-repeat may insert multiple spaces in a text editor if the pedal is held down.
- Use the on-screen PTT or disconnect if the app stays keyed; enable a transmit timeout.
- Test Bluetooth loss and reconnection separately before relying on unattended operation.

## Verification Checklist

- [x] Bluetooth firmware compiled for the original ESP32.
- [x] CP2102 detected and Windows driver issue resolved.
- [x] Firmware uploaded and flash hash verified.
- [x] QSO One PTT worked in Windows 11 with `KEY_SPACE`.
- [x] The same spacebar-based firmware worked with QSO One on an iPhone.
- [ ] Verify automatic reconnection after ESP32 power cycle.
- [ ] Verify reconnection after Windows/iPhone restart.
- [ ] Verify pedal release is required before arming after reconnect.
- [ ] Verify loss of Bluetooth while keyed is handled safely by QSO One.
- [ ] Verify iPad compatibility and any needed app-specific settings.
- [ ] Verify background and screen-locked PTT behavior, if required.

## Reference Firmware

This is the complete Bluetooth sketch based on the working implementation, with the successful change to `KEY_SPACE` and updated diagnostic labels. The logic has been retained; the expanded labels and formatting below are documentation cleanups, not a separately hardware-tested release.

```cpp
/*
 * ESP32 Bluetooth Foot Switch PTT
 * Version: 1.0.0
 * Station: MYCALL  <-- Replace with your operator callsign
 *
 * Board: Original ESP32 / ESP32 Dev Module
 * Libraries: NimBLE-Arduino 2.5.2, HijelHID_BLEKeyboard 0.6.0
 *
 * Footswitch tip -> GPIO4
 * Footswitch sleeve -> GND
 * TRS ring -> not connected
 *
 * Bluetooth device: Foot Switch PTT
 * Pedal down -> SPACE down; pedal up -> SPACE up.
 */

#include <Arduino.h>
#include <HijelHID_BLEKeyboard.h>

// Configuration
constexpr uint8_t FOOT_PIN = 4;
constexpr uint8_t PTT_KEY = KEY_SPACE;
constexpr uint32_t DEBOUNCE_MS = 25;
constexpr bool SWITCH_ACTIVE_LOW = true;

HijelHID_BLEKeyboard keyboard("Foot Switch PTT", "MYCALL", 100);  // Replace MYCALL with your operator callsign

// State
bool stablePressed = false;
bool lastReading = false;
bool wasConnected = false;
bool pttActive = false;
bool armed = false;
uint32_t lastChangeMs = 0;

bool readPedal() {
    bool pressed = (digitalRead(FOOT_PIN) == LOW);
    return SWITCH_ACTIVE_LOW ? pressed : !pressed;
}

void setup() {
    Serial.begin(115200);
    pinMode(FOOT_PIN, INPUT_PULLUP);

    lastReading = readPedal();
    stablePressed = lastReading;
    lastChangeMs = millis();

    Serial.println();
    Serial.println("================================");
    Serial.println("ESP32 Bluetooth Foot Switch PTT");
    Serial.println("Version: 1.0.0");
    Serial.println("Station: MYCALL");
    Serial.println("================================");

    keyboard.begin();

    Serial.println("Bluetooth keyboard initialized.");
    Serial.println("Device name: Foot Switch PTT");
    Serial.println("Waiting for Windows or mobile connection...");
}

void loop() {
    bool reading = readPedal();
    bool connected = keyboard.isPaired();

    // Restart the debounce timer whenever the input changes.
    if (reading != lastReading) {
        lastReading = reading;
        lastChangeMs = millis();
    }

    bool settled = (millis() - lastChangeMs >= DEBOUNCE_MS);
    if (settled) {
        stablePressed = lastReading;
    }

    // Reset keyboard state at the start of an authenticated connection.
    if (connected && !wasConnected) {
        keyboard.releaseAll();
        pttActive = false;
        armed = false;
        Serial.println("Bluetooth connected.");
        Serial.println("Waiting for pedal release.");
    }

    if (!connected && wasConnected) {
        pttActive = false;
        armed = false;
        Serial.println("Bluetooth disconnected.");
        Serial.println("Waiting for reconnection...");
    }

    wasConnected = connected;

    if (!connected) {
        delay(5);
        return;
    }

    // Wait for a stable pedal release before allowing a new transmission.
    if (!armed) {
        if (settled && !stablePressed) {
            armed = true;
            Serial.println("Footswitch ready.");
        }
        delay(5);
        return;
    }

    // Send one key-down event and one key-up event per pedal operation.
    if (stablePressed && !pttActive) {
        keyboard.press(PTT_KEY);
        pttActive = true;
        Serial.println("PTT ON - SPACE DOWN");
    } else if (!stablePressed && pttActive) {
        keyboard.release(PTT_KEY);
        pttActive = false;
        Serial.println("PTT OFF - SPACE UP");
    }

    delay(5);
}
```

## Revision History

| Version / date | Changes |
| --- | --- |
| Earlier USB prototype | Targeted ESP32-S3 native USB HID; incompatible with the original ESP32 |
| v1.0.0 Bluetooth implementation | Replaced USB HID with BLE HID, retained GPIO4 input and debounce, added reconnection arming |
| December 22, 2026 | Replaced F13 with spacebar for QSO One; successful Windows and iPhone tests; documented CP2102 driver resolution |

## References

- [Arduino IDE downloads](https://www.arduino.cc/en/software)
- [Espressif — Install Arduino ESP32 board support](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html)
- [Espressif — Arduino USB API and supported targets](https://docs.espressif.com/projects/arduino-esp32/en/latest/libraries/usb.html)
- [Espressif — ESP32 serial boot mode](https://docs.espressif.com/projects/esptool/en/latest/esp32/advanced-topics/boot-mode-selection.html)
- [Espressif — esptool troubleshooting](https://docs.espressif.com/projects/esptool/en/latest/esp32/troubleshooting.html)
- [Silicon Labs — CP210x VCP drivers](https://www.silabs.com/software-and-tools/usb-to-uart-bridge-vcp-drivers?tab=downloads)
- [NimBLE-Arduino source and documentation](https://github.com/h2zero/NimBLE-Arduino)
- [NimBLE-Arduino library catalog](https://www.arduinolibraries.info/libraries/nim-ble-arduino)
- [HijelHID_BLEKeyboard source and API documentation](https://github.com/HijelHub/HijelHID_BLEKeyboard)
- [HijelHID_BLEKeyboard library catalog](https://www.arduinolibraries.info/libraries/hijel-hid_ble-keyboard)
- [ESP32-S3 PTT Foot Switch (baseline)](https://github.com/qetuo/ESP32-S3-Foot-Switch) — original USB HID implementation by qetuo
- [Microsoft — Pair a Bluetooth device in Windows](https://support.microsoft.com/en-us/windows/hardware/bluetooth/pair-a-bluetooth-device-in-windows)
- [Apple — Use a physical keyboard with iPhone](https://support.apple.com/en-gb/guide/iphone/ipha4375873f/ios)
- [QSO One official website](https://qso1.net/)

## Project Files

- [LICENSE](LICENSE) — MIT License
- [CHANGELOG.md](CHANGELOG.md) — Version history (Keep a Changelog format)
- [ATTRIBUTION.md](ATTRIBUTION.md) — Third-party baseline credit and license analysis

---

73 de **N8PWM**
