/*
 * Calibration — DHT11 Temperature & Humidity Sensor
 * ===================================================
 * Board  : Arduino UNO
 * Pin    : Digital 7
 * Output : Temperature (°C) and relative humidity (%) every 2 s on Serial
 *
 * Use this sketch to verify the DHT11 is wired correctly and returning
 * valid readings before integrating it into the main controller.
 *
 * Library required: dht.h (DHTlib by Rob Tillaart)
 */

#include <dht.h>

dht DHT;

#define DHT11_PIN 7

void setup() {
  Serial.begin(9600);
}

void loop() {
  int chk = DHT.read11(DHT11_PIN);
  Serial.print("Temperature = ");
  Serial.println(DHT.temperature);
  Serial.print("Humidity    = ");
  Serial.println(DHT.humidity);
  delay(2000);
}
