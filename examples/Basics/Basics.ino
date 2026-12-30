/*
  Basics - shows what the HTMTEQ209A can display, one after another.
  Arduino Mega: P2 1 -> 5V, 2 -> SDA (20), 3 -> SCL (21), 4 -> GND
*/
#include <HTMTEQ209A.h>

HTMTEQ209A projector;

void setup() {
  Serial.begin(115200);
  Serial.println(projector.begin() ? F("Projector found") : F("Projector does not answer"));
}

void loop() {
  projector.number(123);        delay(1500);
  projector.number(-5);         delay(1500);
  projector.time(65);           delay(1500);   // 1:05
  projector.error(2);           delay(1500);   // E2
  projector.text("AC");         delay(1500);
  projector.leds("A1 D1 DP");   delay(1500);   // LEDs come in pairs: A1 lights with A2
  projector.clear();            delay(1000);
}
