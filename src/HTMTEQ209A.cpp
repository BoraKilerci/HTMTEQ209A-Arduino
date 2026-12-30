/*
  HTMTEQ209A.cpp - see HTMTEQ209A.h
*/
#include "HTMTEQ209A.h"
#include <string.h>

static const uint8_t DIGITS[10] = {0xFC, 0x60, 0xDA, 0xF2, 0x66, 0xB6, 0xBE, 0xE0, 0xFE, 0xF6};

/* Outer frame path: A1-2, A3-4, A5-6, B5-6, C5-6, D5-6, D3-4, D1-2, E1-2, F1-2 */
static const uint8_t PATH_LEN = 10;
static const uint8_t PATH_POS[PATH_LEN] = {0, 1, 2, 2, 2, 2, 1, 0, 0, 0};
static const uint8_t PATH_SEG[PATH_LEN] = {0x80, 0x80, 0x80, 0x40, 0x20, 0x10, 0x10, 0x10, 0x08, 0x04};

HTMTEQ209A::HTMTEQ209A(TwoWire &wire, uint8_t address)
    : _wire(wire), _address(address), _lastOk(false), _lastMs(0) {
  _last[0] = _last[1] = _last[2] = 0;
}

bool HTMTEQ209A::begin() {
  _wire.begin();
  _wire.setClock(50000);                   // speed used in the tests on the module
#if defined(WIRE_HAS_TIMEOUT)
  _wire.setWireTimeout(25000, true);       // do not hang if the bus locks up
#endif
  return clear();
}

bool HTMTEQ209A::connected() {
  _wire.beginTransmission(_address);
  return _wire.endTransmission() == 0;
}

bool HTMTEQ209A::show(uint8_t left, uint8_t mid, uint8_t right) {
  _wire.beginTransmission(_address);
  _wire.write(left);
  _wire.write(mid);
  _wire.write(right);
  _wire.write((uint8_t)(0 - (uint8_t)(left + mid + right)));   // all 4 bytes add up to 0
  _lastOk = _wire.endTransmission() == 0;
  _last[0] = left;
  _last[1] = mid;
  _last[2] = right;
  _lastMs = millis();
  return _lastOk;
}

bool HTMTEQ209A::clear() { return show(0, 0, 0); }

uint8_t HTMTEQ209A::charToSegments(char c) {
  if (c >= '0' && c <= '9') return DIGITS[c - '0'];
  switch (c) {
    case 'A': case 'a': return 0xEE;
    case 'B': case 'b': return 0x3E;
    case 'C':           return 0x9C;
    case 'c':           return 0x1A;
    case 'D': case 'd': return 0x7A;
    case 'E': case 'e': return 0x9E;
    case 'F': case 'f': return 0x8E;
    case 'H':           return 0x6E;
    case 'h':           return 0x2E;
    case 'I': case 'i': return 0x60;
    case 'J': case 'j': return 0x70;
    case 'L': case 'l': return 0x1C;
    case 'N': case 'n': return 0x2A;
    case 'O':           return 0xFC;
    case 'o':           return 0x3A;
    case 'P': case 'p': return 0xCE;
    case 'R': case 'r': return 0x0A;
    case 'S': case 's': return 0xB6;
    case 'T': case 't': return 0x1E;
    case 'U':           return 0x7C;
    case 'u':           return 0x38;
    case 'Y': case 'y': return 0x76;
    case '-':           return 0x02;
    case '_':           return 0x10;
    case '=':           return 0x12;
    default:            return 0x00;
  }
}

bool HTMTEQ209A::text(const char *s) {
  uint8_t h[3] = {0, 0, 0};
  uint8_t len = 0, after = 0;              // after: characters after the colon
  bool    colon = false;

  for (; *s; s++) {
    if (*s == ':') {
      if (colon) return false;
      colon = true;
      continue;
    }
    if (len++ >= 3) return false;
    h[0] = h[1];                           // shift left: right-aligned
    h[1] = h[2];
    h[2] = charToSegments(*s);
    if (colon) after++;
  }
  if (colon) {
    if (after != 2) return false;          // the colon can only follow the left digit
    h[0] |= SEG_COLON;
  }
  return show(h[0], h[1], h[2]);
}

bool HTMTEQ209A::number(int n) {
  uint8_t  h[3] = {0, 0, 0};
  int8_t   pos = 2;
  unsigned v;

  if (n < -99 || n > 999) return false;
  v = n < 0 ? -n : n;
  do {
    h[pos--] = DIGITS[v % 10];
    v /= 10;
  } while (v);
  if (n < 0) h[pos] = SEG_G;
  return show(h[0], h[1], h[2]);
}

bool HTMTEQ209A::time(unsigned long seconds) {
  if (seconds > 599) seconds = 599;
  uint8_t ss = seconds % 60;
  return show(DIGITS[seconds / 60] | SEG_COLON, DIGITS[ss / 10], DIGITS[ss % 10]);
}

bool HTMTEQ209A::error(uint8_t no) {
  const uint8_t e = 0x9E;
  if (no > 99) return false;
  if (no < 10) return show(0, e, DIGITS[no]);
  return show(e, DIGITS[no / 10], DIGITS[no % 10]);
}

/* The LEDs are wired in pairs inside the module: A1 also lights A2. */
bool HTMTEQ209A::leds(const char *p) {
  uint8_t h[3] = {0, 0, 0};
  while (*p) {
    if (*p == ' ') { p++; continue; }
    if (p[0] == 'D' && p[1] == 'P') {
      h[0] |= SEG_COLON;
      p += 2;
      if (*p == '1' || *p == '2') p++;
    } else if (p[0] >= 'A' && p[0] <= 'G' && p[1] >= '1' && p[1] <= '6') {
      h[(p[1] - '1') / 2] |= SEG_A >> (p[0] - 'A');
      p += 2;
    } else {
      return false;
    }
    if (*p && *p != ' ') return false;
  }
  return show(h[0], h[1], h[2]);
}

bool HTMTEQ209A::loading(Loading style, unsigned int stepMs) {
  uint8_t h[3] = {0, 0, 0};
  uint8_t s;

  if (style > LOAD_INVERTED || stepMs == 0) return false;
  s = (millis() / stepMs) % (style == LOAD_FILL ? 2 * PATH_LEN : PATH_LEN);

  for (uint8_t n = 0; n < PATH_LEN; n++) {
    uint8_t behind = (s + 2 * PATH_LEN - n) % PATH_LEN;   // steps behind the head
    bool on;
    switch (style) {
      case LOAD_DOT:   on = behind == 0; break;
      case LOAD_SNAKE: on = behind < 3;  break;
      case LOAD_FILL:  on = s < PATH_LEN ? n <= s : n > s - PATH_LEN; break;
      default:         on = behind != 0; break;
    }
    if (on) h[PATH_POS[n]] |= PATH_SEG[n];
  }
  if (memcmp(h, _last, 3) == 0 && millis() - _lastMs < 1000) return _lastOk;
  return show(h[0], h[1], h[2]);
}
