/*
 * ESP32 Native BLE GATT Foot Switch PTT
 * Version: 1.0.0
 * Callsign: MYCALL
 *
 * Board: ESP32 Dev Module
 * Hardware: Original Espressif ESP32
 *
 * Required library:
 *   NimBLE-Arduino 2.5.2
 *
 * Wiring:
 *   Footswitch Tip    -> GPIO4
 *   Footswitch Sleeve -> GND
 *   Footswitch Ring   -> Not connected
 *   Onboard Blue LED  -> GPIO2
 *
 * Bluetooth device: PTT-FootSwitch
 *
 * BLE Service:        FFE0
 * BLE Characteristic: FFE1
 *
 * Operation:
 *   Pedal pressed  -> 0x01 notification
 *   Pedal held     -> PTT remains active
 *   Pedal released -> 0x00 notification
 *
 * No HID keyboard or OS-level pairing required
 */

#include <Arduino.h>
#include <NimBLEDevice.h>
#include <atomic>

// ==================== Configuration ====================

constexpr uint8_t FOOT_PIN = 4;
constexpr uint8_t LED_PIN = 2;

constexpr uint32_t DEBOUNCE_MS = 25;
constexpr bool SWITCH_ACTIVE_LOW = true;

constexpr uint8_t PTT_ON = 0x01;
constexpr uint8_t PTT_OFF = 0x00;

#define DEVICE_NAME "PTT-FootSwitch"
#define SERVICE_UUID "FFE0"
#define CHARACTERISTIC_UUID "FFE1"

// ==================== Bluetooth State ====================

NimBLECharacteristic* pttCharacteristic = nullptr;

// Bit 0 indicates notification subscription.
// Remaining bits track changes to the BLE session.
std::atomic<uint32_t> bleState{0};

uint32_t lastBleState = 0;

// ==================== Footswitch State ====================

bool stablePressed = false;
bool lastReading = false;
bool pttActive = false;
bool armed = false;

uint32_t lastChangeMs = 0;

// ==================== Subscription State ====================

void updateSubscription(bool enabled) {
    uint32_t state = bleState.load();

    state = ((state + 2u) & ~1u);

    if (enabled) {
        state |= 1u;
    }

    bleState.store(state);
}

// ==================== Server Callbacks ====================

class ServerCallbacks : public NimBLEServerCallbacks {

    void onConnect(
        NimBLEServer* server,
        NimBLEConnInfo& connInfo
    ) override {

        updateSubscription(false);

        Serial.println("BLE client connected.");
        Serial.println("Waiting for notification subscription.");
    }

    void onDisconnect(
        NimBLEServer* server,
        NimBLEConnInfo& connInfo,
        int reason
    ) override {

        updateSubscription(false);

        Serial.println("BLE client disconnected.");
        Serial.println("Advertising restarted.");
    }
};

// ==================== Characteristic Callbacks ====================

class PTTCallbacks : public NimBLECharacteristicCallbacks {

    void onSubscribe(
        NimBLECharacteristic* characteristic,
        NimBLEConnInfo& connInfo,
        uint16_t subValue
    ) override {

        bool enabled = (subValue & 0x01) != 0;

        updateSubscription(enabled);

        if (enabled) {
            Serial.println("PTT notifications enabled.");
        } else {
            Serial.println("PTT notifications disabled.");
        }
    }
};

ServerCallbacks serverCallbacks;
PTTCallbacks pttCallbacks;

// ==================== Read Footswitch ====================

bool readPedal() {

    bool pressed = (digitalRead(FOOT_PIN) == LOW);

    return SWITCH_ACTIVE_LOW ? pressed : !pressed;
}

// ==================== Send PTT Notification ====================

bool sendPTT(bool pressed) {

    const uint8_t value = pressed ? PTT_ON : PTT_OFF;

    return pttCharacteristic->notify(value);
}

// ==================== Setup ====================

void setup() {

    Serial.begin(115200);

    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, LOW);

    pinMode(FOOT_PIN, INPUT_PULLUP);

    lastReading = readPedal();
    stablePressed = lastReading;
    lastChangeMs = millis();

    Serial.println();
    Serial.println("================================");
    Serial.println("ESP32 Native BLE GATT Foot Switch");
    Serial.println("Version: 1.0.0");
    Serial.println("Station: MYCALL");
    Serial.println("================================");

    // Initialize Bluetooth Low Energy.
    NimBLEDevice::init(DEVICE_NAME);

    // Do not require bonding or authentication.
    NimBLEDevice::setSecurityAuth(false, false, false);

    // Create the BLE server.
    NimBLEServer* server = NimBLEDevice::createServer();

    server->setCallbacks(&serverCallbacks, false);
    server->advertiseOnDisconnect(true);

    // Create the PTT service.
    NimBLEService* service =
        server->createService(SERVICE_UUID);

    // Create the notification characteristic.
    pttCharacteristic = service->createCharacteristic(
        CHARACTERISTIC_UUID,
        NIMBLE_PROPERTY::NOTIFY |
        NIMBLE_PROPERTY::WRITE
    );

    pttCharacteristic->setCallbacks(&pttCallbacks);

    service->start();

    // Begin BLE advertising.
    NimBLEAdvertising* advertising =
        NimBLEDevice::getAdvertising();

    advertising->setName(DEVICE_NAME);
    advertising->addServiceUUID(SERVICE_UUID);
    advertising->start();

    Serial.println("BLE GATT server initialized.");
    Serial.println("Device: " DEVICE_NAME);
    Serial.println("Service UUID: " SERVICE_UUID);
    Serial.println("Characteristic UUID: " CHARACTERISTIC_UUID);
    Serial.println("Waiting for BLE client...");
}

// ==================== Main Loop ====================

void loop() {

    bool reading = readPedal();

    // Detect switch changes.
    if (reading != lastReading) {
        lastReading = reading;
        lastChangeMs = millis();
    }

    // Debounce the footswitch.
    bool settled =
        (millis() - lastChangeMs >= DEBOUNCE_MS);

    if (settled) {
        stablePressed = lastReading;
    }

    // Read the current BLE session state.
    uint32_t currentBleState = bleState.load();

    // Reset PTT whenever the BLE session changes.
    if (currentBleState != lastBleState) {

        pttActive = false;
        armed = false;

        digitalWrite(LED_PIN, LOW);

        lastBleState = currentBleState;
    }

    bool subscribed = (currentBleState & 1u) != 0;

    // Do not send PTT unless the application has subscribed.
    if (!subscribed) {
        delay(5);
        return;
    }

    // Require pedal release before arming PTT.
    if (!armed) {

        if (settled && !stablePressed) {
            armed = true;
            Serial.println("Footswitch ready.");
        }

        delay(5);
        return;
    }

    // Send a notification when the pedal changes state.
    if (stablePressed != pttActive) {

        if (sendPTT(stablePressed)) {

            pttActive = stablePressed;

            digitalWrite(
                LED_PIN,
                pttActive ? HIGH : LOW
            );

            if (pttActive) {
                Serial.println("PTT ON - 0x01");
            } else {
                Serial.println("PTT OFF - 0x00");
            }
        }
    }

    delay(5);
}
