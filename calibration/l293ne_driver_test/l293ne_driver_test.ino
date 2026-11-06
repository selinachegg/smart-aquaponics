/*
 * Calibration — H-Bridge L293D Motor Driver
 * ===========================================
 * Board  : Arduino UNO
 * Pins   : Digital 4 (IN1) & Digital 3 (IN2)
 * Output : Motor spins forward continuously
 *
 * Use this sketch to verify the L293D wiring and motor direction
 * before integrating the water pump into the main controller.
 */

#define MOTOR_PIN1 4
#define MOTOR_PIN2 3

void setup() {
  pinMode(MOTOR_PIN1, OUTPUT);
  pinMode(MOTOR_PIN2, OUTPUT);
}

void loop() {
  digitalWrite(MOTOR_PIN1, LOW);
  digitalWrite(MOTOR_PIN2, HIGH);
}
