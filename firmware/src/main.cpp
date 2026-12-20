#include <Arduino.h>

// Bring-up only: open the USB serial port and print one startup line.
// No sensors, clock, display, or lighting control yet.
// GPIO4 is a temporary toggle test, not a final pin assignment.

const int kBringUpPin = 4;

void setup() {
  Serial.begin(115200);
  // The ESP32 often resets when the serial monitor opens.
  // A short wait lets that reset finish before the first print.
  delay(200);
  Serial.println("Eden Edge Hub: serial ready");

  pinMode(kBringUpPin, OUTPUT);
  digitalWrite(kBringUpPin, LOW);
}

void loop() {
  digitalWrite(kBringUpPin, HIGH);
  Serial.println("GPIO4 HIGH");
  delay(1000);

  digitalWrite(kBringUpPin, LOW);
  Serial.println("GPIO4 LOW");
  delay(1000);
}
