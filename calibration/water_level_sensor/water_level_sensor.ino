/*
 * Calibration — Grove Water Level Sensor
 * ========================================
 * Board  : Arduino UNO
 * Pin    : Analog A0
 * Output : Raw ADC reading (0–1023) printed to Serial every 1 s
 *
 * Use this sketch to read baseline ADC values and determine the threshold
 * for triggering the water pump in the main controller.
 * In the final system: pump activates when reading < 280 (UNO)
 *                                                  or > 550 (ESP32).
 */

#define WATER_SENSOR_PIN A0

int value;

void setup() {
  pinMode(WATER_SENSOR_PIN, INPUT);
  Serial.begin(9600);
}

void loop() {
  value = analogRead(WATER_SENSOR_PIN);
  Serial.println(value);
  delay(1000);
}
