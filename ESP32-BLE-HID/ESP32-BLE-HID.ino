/*
 * ESP32 Bluetooth Foot Switch PTT
 * Version: 1.0.0
 * Callsign: MYCALL
 *
 * Board: ESP32 Dev Module
 * Hardware: Original Espressif ESP32
 *
 * Required libraries:
 *   NimBLE-Arduino 2.5.2
 *   HijelHID_BLEKeyboard 0.6.0
 *
 * Wiring:
 *   Footswitch Tip    -> GPIO4
 *   Footswitch Sleeve -> GND
 *   Footswitch Ring   -> Not connected
 *
 * Bluetooth device: Foot Switch PTT
 *
 * Operation:
 *   Pedal pressed  -> KEY_SPACE key-down
 *   Pedal held     -> KEY_SPACE remains pressed
 *   Pedal released -> KEY_SPACE key-up
 */

#include <Arduino.h>
#include <HijelHID_BLEKeyboard.h>

#define LED_PIN 2

// ==================== Configuration ====================

constexpr uint8_t FOOT_PIN = 4;
constexpr uint8_t PTT_KEY = KEY_SPACE;
constexpr uint32_t DEBOUNCE_MS = 25;
constexpr bool SWITCH_ACTIVE_LOW = true;

// ==================== Bluetooth Keyboard ====================

HijelHID_BLEKeyboard keyboard(
    "Foot Switch PTT",
    "MYCALL",
    100
);

// ==================== State Variables ====================

bool stablePressed = false;
bool lastReading = false;
bool wasConnected = false;
bool pttActive = false;
bool armed = false;

uint32_t lastChangeMs = 0;

// ==================== Read Footswitch ====================

bool readPedal() {
    bool pressed = (digitalRead(FOOT_PIN) == LOW);

    return SWITCH_ACTIVE_LOW ? pressed : !pressed;
}

// ==================== Setup ====================

void setup() {
    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, LOW);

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

    // Start Bluetooth HID keyboard.
    keyboard.begin();

    Serial.println("Bluetooth keyboard initialized.");
    Serial.println("Device name: Foot Switch PTT");
    Serial.println("Waiting for Windows connection...");
}

// ==================== Main Loop ====================

void loop() {
    bool reading = readPedal();
    bool connected = keyboard.isPaired();

    // Detect changes in the footswitch input.
    if (reading != lastReading) {
        lastReading = reading;
        lastChangeMs = millis();
    }

    // Debounce the footswitch.
    bool settled = (millis() - lastChangeMs >= DEBOUNCE_MS);

    if (settled) {
        stablePressed = lastReading;
    }

    // Detect a new Bluetooth connection.
    if (connected && !wasConnected) {
        keyboard.releaseAll();

        pttActive = false;
        armed = false;

        Serial.println("Bluetooth connected.");
        Serial.println("Waiting for pedal release.");
    }

    // Detect Bluetooth disconnection.
    if (!connected && wasConnected) {
        pttActive = false;
        armed = false;

        Serial.println("Bluetooth disconnected.");
        Serial.println("Waiting for reconnection...");
    }

    wasConnected = connected;

    // Do not send keyboard events while disconnected.
    if (!connected) {
        delay(5);
        return;
    }

    // Require the pedal to be released before enabling PTT.
    // Prevents accidental transmission during reconnection.
    if (!armed) {
        if (settled && !stablePressed) {
            armed = true;
            Serial.println("Footswitch ready.");
        }

        delay(5);
        return;
    }

    // Activate PTT.
    if (stablePressed && !pttActive) {
        keyboard.press(PTT_KEY);

        pttActive = true;

        digitalWrite(LED_PIN, HIGH);

        Serial.println("PTT ON - SPACE DOWN");
    }

    // Deactivate PTT.
    else if (!stablePressed && pttActive) {
        keyboard.release(PTT_KEY);

        pttActive = false;

        digitalWrite(LED_PIN, LOW);

        Serial.println("PTT OFF - SPACE UP");
    }

    delay(5);
}