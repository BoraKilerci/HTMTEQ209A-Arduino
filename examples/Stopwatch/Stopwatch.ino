/*
  Stopwatch - counts from 0:00 to 9:59.
*/
#include <HTMTEQ209A.h>

HTMTEQ209A projector;
unsigned long startMs;
unsigned long shown = 9999;

void setup() {
  projector.begin();
  startMs = millis();
}

void loop() {
  unsigned long s = (millis() - startMs) / 1000;
  if (s != shown) {
    shown = s;
    projector.time(s);
  }
}
