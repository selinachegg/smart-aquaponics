/*
 * Smart Aquaponics — Arduino UNO Implementation
 * ===============================================
 * Board   : Arduino UNO
 * Authors : CHEGGOUR Selina & CHEBAHI Manel
 * School  : INELEC — National Institute of Electronics and Electrical Engineering
 *           Boumerdes, Algeria
 * Date    : 2018–2019
 *
 * Description:
 *   First implementation of the Smart Aquaponics control system on an Arduino
 *   UNO. Reads temperature/humidity, ambient light, and water level every
 *   500 ms, then activates the heater, ventilation fan, grow light, and water
 *   pump accordingly.
 *   Note: the final production system runs on the ESP32 (see src/esp32/).
 *
 * Library required:
 *   - dht.h  (DHTlib by Rob Tillaart)
 */

#include <dht.h>

// ── Pin definitions ───────────────────────────────────────────────────────────
#define PIN_DHT          7    // DHT11 data pin
#define PIN_WATER_SENSOR A0   // Water level analog input
#define PIN_LIGHT_SENSOR A1   // LDR analog input
#define PIN_PUMP_IN1     5    // Water pump L293D pin 14
#define PIN_PUMP_IN2     6    // Water pump L293D pin 10
#define PIN_HEATER       4    // Heating element output
#define PIN_FAN          2    // Ventilation fan relay output
#define PIN_GROW_LIGHT   13   // Grow light relay output

// ── Control thresholds ────────────────────────────────────────────────────────
#define WATER_LOW      280    // ADC — pump activates below this (low water level)
#define LIGHT_DARK     60     // ADC — grow light activates below this (dark)
#define TEMP_HEAT_ON   29     // °C  — heater activates below this
#define TEMP_FAN_ON    32     // °C  — ventilation fan activates above this

// ── Globals ───────────────────────────────────────────────────────────────────
dht DHT;

// ─────────────────────────────────────────────────────────────────────────────
void setup() {
  pinMode(PIN_PUMP_IN1,   OUTPUT);
  pinMode(PIN_PUMP_IN2,   OUTPUT);
  pinMode(PIN_HEATER,     OUTPUT);
  pinMode(PIN_FAN,        OUTPUT);
  pinMode(PIN_GROW_LIGHT, OUTPUT);
  pinMode(PIN_WATER_SENSOR, INPUT);
}

// ─────────────────────────────────────────────────────────────────────────────
void loop() {

  // ── Water pump ───────────────────────────────────────────────────────────
  int waterLevel = analogRead(PIN_WATER_SENSOR);
  if (waterLevel < WATER_LOW) {
    digitalWrite(PIN_PUMP_IN1, HIGH);   // Low water — run pump
    digitalWrite(PIN_PUMP_IN2, LOW);
  } else {
    digitalWrite(PIN_PUMP_IN1, LOW);    // Water level OK — stop pump
    digitalWrite(PIN_PUMP_IN2, LOW);
  }

  // ── Temperature & humidity ───────────────────────────────────────────────
  DHT.read11(PIN_DHT);

  if (DHT.temperature < TEMP_HEAT_ON) {
    digitalWrite(PIN_HEATER, HIGH);
  } else {
    digitalWrite(PIN_HEATER, LOW);
  }

  if (DHT.temperature > TEMP_FAN_ON) {
    digitalWrite(PIN_FAN, HIGH);
  } else {
    digitalWrite(PIN_FAN, LOW);
  }

  // ── Lighting ─────────────────────────────────────────────────────────────
  int lightLevel = analogRead(PIN_LIGHT_SENSOR);
  if (lightLevel < LIGHT_DARK) {
    digitalWrite(PIN_GROW_LIGHT, HIGH);  // Dark — turn grow light ON
  } else {
    digitalWrite(PIN_GROW_LIGHT, LOW);   // Bright enough — turn grow light OFF
  }

  delay(500);
}
