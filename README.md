# HTMTEQ209A Arduino library

Arduino library for the Xiamen Hualian **HTMTEQ209A**, a 5 V I²C floor projection module that shows three 7-segment digits and a colon.

For plain C, see [HTMTEQ209A-C](https://github.com/BoraKilerci/HTMTEQ209A-C).

## Installation

Download this repository as a ZIP file (**Code > Download ZIP**), then choose **Sketch > Include Library > Add .ZIP Library** in the Arduino IDE.

## Wiring

| Connector P2 | Signal | Arduino Mega 2560 |
| --- | --- | --- |
| 1 | 5 V (100 mA max) | 5V |
| 2 | SDA | 20 (SDA) |
| 3 | SCL | 21 (SCL) |
| 4 | GND | GND |

SDA and SCL are pulled up to 5 V inside the module (10 kΩ), so no extra resistors are needed. Use a level shifter with 3.3 V boards. The module's ESD rating is only 200 V (HBM): wear a grounded wrist strap.

## Usage

```cpp
#include <HTMTEQ209A.h>

HTMTEQ209A projector;

void setup() {
  projector.begin();     // starts Wire; false if the module does not answer
  projector.time(65);    // 1:05
}

void loop() {}
```

| Function | Shows |
| --- | --- |
| `number(n)` | -99 … 999, right-aligned |
| `time(seconds)` | M:SS, capped at 9:59 |
| `error(no)` | `E2`, `E12` |
| `text("AC")` | Up to 3 characters, right-aligned; `"1:05"` works too |
| `leds("A1 B5 DP")` | Single LEDs, by their names in the datasheet |
| `loading(style, stepMs)` | Animation around the outer frame: `LOAD_DOT`, `LOAD_SNAKE`, `LOAD_FILL`, `LOAD_INVERTED` |
| `show(left, mid, right)` | Raw segment bits |
| `clear()` | Nothing |

`loading()` does not block: call it repeatedly from `loop()`. All of these return `true` if the module ACKed the frame.

Examples: `Basics`, `Stopwatch`, `Loading`.

## Protocol

The manufacturer's specification does not describe the protocol. This was found by experiment on a module, so other firmware versions may behave differently.

- 7-bit I²C address `0x2D`. One write of 4 bytes: left digit, middle digit, right digit, checksum.
- Digit bits: segments a b c d e f g = bit 7 … bit 1. Bit 0 of the left digit is the colon.
- Checksum: two's complement of the sum of the first 3 bytes, so all 4 bytes add up to 0. Example: "123" = `60 DA F2 D4`.
- Send the 4 bytes without pauses. A frame sent with 5 ms gaps between bytes was not displayed.
- The module ACKs frames with a wrong checksum too, but ignores them. An ACK does not prove that the image changed.
- The LEDs are wired in pairs (A1 + A2, B1 + B2, …), so one segment is the smallest unit you can light.

Not known yet: brightness control, the meaning of the bytes the module returns on a read (`01 11 00 00`), and which bit controls blinking. The frame `02 FF FF 00` blinks, so keep bit 0 of the middle and right digits at 0.

## Status

The protocol was verified on a real module with an Arduino Mega 2560. The library and its examples compile without warnings for the Mega 2560; the library itself has not been run on the module yet.

## License

MIT. This project is not affiliated with Xiamen Hualian Electronics.
