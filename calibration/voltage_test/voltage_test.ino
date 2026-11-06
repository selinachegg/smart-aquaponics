/*
 * Calibration — Voltage Measurement (Solar Panel & Battery)
 * ===========================================================
 * Board  : Arduino UNO
 * Pin    : Analog A0
 * Output : Voltage mapped to 0–5 V printed to Serial continuously
 *
 * Use this sketch to measure and verify the output voltage of the solar
 * panels and the rechargeable battery pack before connecting them to the
 * system power regulators.
 */

#define VOLTAGE_PIN A0

int val = 0;

void setup() {
  Serial.begin(9600);
}

void loop() {
  val = analogRead(VOLTAGE_PIN);
  val = map(val, 0, 1023, 0, 5);
  Serial.println(val);
}
