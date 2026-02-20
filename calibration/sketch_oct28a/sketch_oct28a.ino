/*
 * Calibration — Bluetooth / Serial Communication
 * ================================================
 * Board  : Arduino UNO (or ESP32)
 * Pin    : Digital 8 (LED output)
 * Input  : Serial character '1' (ASCII 49) → LED OFF
 *                            '2' (ASCII 50) → LED ON
 * Output : Received value echoed to Serial
 *
 * Use this sketch to verify the serial/Bluetooth link between the
 * microcontroller and a remote device (phone or PC) before integrating
 * wireless communication into the main controller.
 */

#define LED_PIN 8

int state = 0;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  if (Serial.available() > 0) {
    state = Serial.read();
    Serial.print("Received: ");
    Serial.println(state);
    if (state == 49) { digitalWrite(LED_PIN, LOW);  }  // '1' -> OFF
    if (state == 50) { digitalWrite(LED_PIN, HIGH); }  // '2' -> ON
  }
}
