/*
  Loading - plays the four loading animations, 3 seconds each.
  loading() does not block, so your own code can keep running in loop().
*/
#include <HTMTEQ209A.h>

HTMTEQ209A projector;

void setup() {
  projector.begin();
}

void loop() {
  uint8_t style = (millis() / 3000) % 4;
  projector.loading((HTMTEQ209A::Loading)style, 100);
}
