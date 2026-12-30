/*
  HTMTEQ209A.h - Arduino library for the Xiamen Hualian HTMTEQ209A floor projection display

  3 seven-segment digits + colon, I2C address 0x2D, 5 V.
  Wiring (connector P2): 1 -> 5V, 2 -> SDA, 3 -> SCL, 4 -> GND.
  SDA/SCL are pulled up to 5 V inside the module: use a level shifter with 3.3 V boards.

  The protocol is not in the manufacturer's specification; it was found by experiment.
*/
#ifndef HTMTEQ209A_LIBRARY_H
#define HTMTEQ209A_LIBRARY_H

#include <Arduino.h>
#include <Wire.h>

class HTMTEQ209A {
 public:
  /* Digit bits for show() */
  static const uint8_t SEG_A = 0x80;       // top
  static const uint8_t SEG_B = 0x40;       // top right
  static const uint8_t SEG_C = 0x20;       // bottom right
  static const uint8_t SEG_D = 0x10;       // bottom
  static const uint8_t SEG_E = 0x08;       // bottom left
  static const uint8_t SEG_F = 0x04;       // top left
  static const uint8_t SEG_G = 0x02;       // middle
  static const uint8_t SEG_COLON = 0x01;   // LEFT digit only: colon

  enum Loading {
    LOAD_DOT,                              // one segment runs around the outer frame
    LOAD_SNAKE,                            // same path, 3 segments long
    LOAD_FILL,                             // frame fills up, then empties
    LOAD_INVERTED                          // frame lit, one dark segment runs
  };

  explicit HTMTEQ209A(TwoWire &wire = Wire, uint8_t address = 0x2D);

  /* Starts Wire (50 kHz) and clears the display. True if the module answered. */
  bool begin();
  bool connected();

  /* All of these return true if the frame was sent and ACKed, false if there was no ACK or an
     argument was out of range. An ACK only shows that the module is on the bus; it does not
     prove that the image changed. */
  bool show(uint8_t left, uint8_t mid, uint8_t right);   // raw segment bits
  bool clear();
  bool text(const char *s);                // right-aligned, up to 3 characters: "E2", "1:05"
  bool number(int n);                      // -99..999
  bool time(unsigned long seconds);        // M:SS, capped at 9:59
  bool error(uint8_t no);                  // 0..99: "E2", "E12"
  bool leds(const char *names);            // LED names from the datasheet: "A1 B5 DP"

  /* Non-blocking: call it repeatedly from loop(). Sends on each new step and once a second. */
  bool loading(Loading style = LOAD_INVERTED, unsigned int stepMs = 100);

  static uint8_t charToSegments(char c);   // unknown character = 0 (blank)

 private:
  TwoWire      &_wire;
  uint8_t       _address;
  uint8_t       _last[3];                  // last image sent
  bool          _lastOk;
  unsigned long _lastMs;
};

#endif
