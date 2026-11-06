/*
 * Calibration — LDR Light Sensor
 * ================================
 * Board  : Arduino UNO
 * Pin    : Analog A0
 * Output : Raw ADC reading (0–1023) printed to Serial every 50 ms
 *
 * Use this sketch to read ambient light levels and determine the threshold
 * for switching on the grow light in the main controller.
 * In the final system: grow light activates when reading < 60  (UNO)
 *                                                        or < 260 (ESP32).
 */

#define LDR_PIN A0

int ldrValue = 0;

void setup() {
  Serial.begin(9600);
}

void loop() {
  ldrValue = analogRead(LDR_PIN);
  Serial.println(ldrValue);
  delay(50);
}
