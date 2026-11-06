/*
 * Calibration — Relay Module
 * ===========================
 * Board  : Arduino UNO
 * Pin    : Digital 7
 * Output : Relay toggles LOW / HIGH every 10 s
 *
 * Use this sketch to verify the relay switches correctly before connecting
 * it to the heater or grow light in the main controller.
 */

#define RELAY_PIN 7

void setup() {
  pinMode(RELAY_PIN, OUTPUT);
}

void loop() {
  digitalWrite(RELAY_PIN, LOW);
  delay(10000);
  digitalWrite(RELAY_PIN, HIGH);
  delay(10000);
}
