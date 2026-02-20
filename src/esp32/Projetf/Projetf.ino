/*
 * Smart Aquaponics — Main Controller (ESP32)
 * ============================================
 * Board   : NodeMCU-32S (ESP32 / ESP-WROOM-32)
 * Authors : CHEGGOUR Selina & CHEBAHI Manel
 * School  : INELEC — National Institute of Electronics and Electrical Engineering
 *           Boumerdes, Algeria
 * Date    : 2018–2019
 *
 * Description:
 *   Automated control loop for an aquaponic farm. Continuously reads
 *   temperature/humidity, ambient light, and water level, then activates
 *   the heater, ventilation fan, grow light, and water pump accordingly.
 *
 * Libraries required:
 *   - Adafruit_Sensor  (Adafruit Unified Sensor)
 *   - DHT              (Adafruit DHT Sensor Library)
 *   - DHT_U            (Adafruit DHT Unified)
 */

#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <DHT_U.h>

// ── Pin definitions ──────────────────────────────────────────────────────────
#define PIN_DHT          32   // DHT11 data pin
#define PIN_LIGHT_SENSOR 33   // LDR analog input
#define PIN_WATER_SENSOR 34   // Water level analog input
#define PIN_HEATER       18   // Heating element output
#define PIN_FAN          19   // Ventilation fan output
#define PIN_GROW_LIGHT   21   // Grow light relay output
#define PIN_PUMP_IN1     16   // Water pump H-Bridge IN1
#define PIN_PUMP_IN2     17   // Water pump H-Bridge IN2

// ── Sensor type ───────────────────────────────────────────────────────────────
#define DHTTYPE  DHT11

// ── Control thresholds ────────────────────────────────────────────────────────
#define TEMP_HEAT_ON   29.0f  // °C — heater activates below this
#define TEMP_FAN_ON    32.0f  // °C — ventilation fan activates above this
#define LIGHT_DARK     260    // ADC — grow light activates below this (dark)
#define WATER_LOW      550    // ADC — pump activates above this (low water level)

// ── Globals ───────────────────────────────────────────────────────────────────
DHT_Unified dht(PIN_DHT, DHTTYPE);
uint32_t delayMS;

// ─────────────────────────────────────────────────────────────────────────────
void setup() {
  pinMode(PIN_HEATER,     OUTPUT);
  pinMode(PIN_FAN,        OUTPUT);
  pinMode(PIN_GROW_LIGHT, OUTPUT);
  pinMode(PIN_PUMP_IN1,   OUTPUT);
  pinMode(PIN_PUMP_IN2,   OUTPUT);

  dht.begin();

  // Use the sensor's recommended minimum delay between readings
  sensor_t sensor;
  dht.temperature().getSensor(&sensor);
  delayMS = sensor.min_delay / 1000;
}

// ─────────────────────────────────────────────────────────────────────────────
void loop() {
  delay(delayMS);

  sensors_event_t event;

  // ── Temperature & humidity ───────────────────────────────────────────────
  dht.temperature().getEvent(&event);
  if (!isnan(event.temperature)) {

    // Heater: ON when temperature drops below threshold
    if (event.temperature < TEMP_HEAT_ON) {
      digitalWrite(PIN_HEATER, HIGH);
    } else {
      digitalWrite(PIN_HEATER, LOW);
    }

    // Fan: ON when temperature rises above threshold
    if (event.temperature > TEMP_FAN_ON) {
      digitalWrite(PIN_FAN, HIGH);
    } else {
      digitalWrite(PIN_FAN, LOW);
    }
  }

  // ── Lighting ─────────────────────────────────────────────────────────────
  int lightLevel = analogRead(PIN_LIGHT_SENSOR);
  if (lightLevel < LIGHT_DARK) {
    digitalWrite(PIN_GROW_LIGHT, HIGH);  // Dark — turn grow light ON
  } else {
    digitalWrite(PIN_GROW_LIGHT, LOW);   // Bright enough — turn grow light OFF
  }
  delay(1000);

  // ── Water pump ───────────────────────────────────────────────────────────
  int waterLevel = analogRead(PIN_WATER_SENSOR);
  if (waterLevel > WATER_LOW) {
    digitalWrite(PIN_PUMP_IN1, HIGH);    // Low water — run pump
    digitalWrite(PIN_PUMP_IN2, LOW);
  } else {
    digitalWrite(PIN_PUMP_IN1, LOW);     // Water level OK — stop pump
    digitalWrite(PIN_PUMP_IN2, LOW);
  }
  delay(1000);
}
