# I2C demo: one I2C message per button press

A sketch for looking at I2C on a scope. The day 1 sketch sends hundreds of messages a
second, so a scope shows a blur of them. This one keeps the bus silent until a button is
pressed, and each press sends one message. Nothing has to be plugged in: it talks to the
chips on the CLUE itself.

- **Button A** asks "is anyone at address 0x29?", which is the 8 by 8 distance sensor's
  address. The message is the address and nothing else, and with no sensor plugged in
  nobody answers.
- **Button B** asks the CLUE's pressure sensor, at address 0x77, for its part number, and
  the sensor answers with one byte.

The screen says what was sent and what came back. The CLUE's other sensors share the same
two wires, but a chip only speaks when its address is called, and this sketch calls no
others.

The small red LED on the back, right of the USB socket, is lit at half brightness the whole
time: the sketch switches it on and off about 63,000 times a second, on for half of each.
Change `RED_LED_LEVEL`, from 0 to 255, for other brightnesses.

Upload it the same way as day 1: the steps are in the [main README](../README.md). The
sketch is one file, `i2cDemo.ino`, with no tabs.

## What each message looks like

The bus runs at 100,000 bits a second here, so each bit is 10 microseconds wide. Both
wires rest high. A message starts when the data line falls while the clock is still high,
and each byte is eight bits followed by a ninth in which whoever is listening pulls the
data line low to say it heard.

| Button | Bytes on the wire | What they mean |
|---|---|---|
| A | `52` | The address 0x29 as seven bits, `0101001`, then a `0` for "I want to write". The ninth bit is the answer: high, because nobody is there. About 130 microseconds from start to stop. |
| B | `EE D0`, a second start, `EF 58` | `EE` is the address 0x77, `1110111`, and a `0` for "I want to write". `D0` is the register the CLUE wants. Then the CLUE starts again without letting go of the bus and sends `EF`: the same address with a `1` for "I want to read". The sensor answers `58`, its part number. Its ninth bit is left high by the CLUE this time, which tells the sensor that one byte was enough. About 440 microseconds from start to stop. |

A decoder may show an address byte as `52` or as `29`: the same seven address bits, with
or without the read-or-write bit after them.

The pressure sensor is a BMP280. Register 0xD0 and the 0x58 it holds are on page 24 of
[its datasheet](../datasheets/BMP280.pdf).

To catch a message, set the scope to trigger once on the data line falling, then press the
button. About 20 microseconds a division fits A's message, and 100 fits B's.

## Where to clip on

Clock (SCL), data (SDA) and ground are needed. Plug a STEMMA QT to header cable into the
CLUE's STEMMA QT port: blue is SDA, yellow is SCL, black is ground. Leave the red wire
unconnected: it is the CLUE's 3 V supply.

## On a Moku:Go

The Moku:Go's digital cable has black leads for ground, white and grey leads for its pins 1
to 16, a red lead that is a 5 V supply and an orange one that is 3.3 V. Connect black to
black, yellow (SCL) to pin 1 and blue (SDA) to pin 2. Leave the red and orange leads
touching nothing.

In the Moku app, open the Logic Analyzer:

1. Click the plus sign at the top left, then "Add protocol decoder", then I2C. Its menus
   start with SCL on Pin 1 and SDA on Pin 2, which is the wiring above.
2. On the right, set the time span to about 400 microseconds for button A, or 800 for
   button B.
3. On the trigger tab, choose Pin 2, the data line, and a falling edge.
4. Press a button on the CLUE.

The decoder draws a box over each byte. Button A's message is one box, `NACK: 0x29-W`: a
write to address 0x29 that nobody acknowledged. Button B's is `ADDR: 0x77-W`, `0xD0`,
a small box for the second start, `ADDR: 0x77-R` and `NACK: 0x58`. That last NACK is not a
fault: it is the CLUE leaving the ninth bit high to say one byte was enough.

The clock is the trace with evenly spaced pulses, nine to a byte. If it is on Pin 2, the
two wires are the other way round: swap the decoder's SCL and SDA menus.

## Things to try

- Plug the 8 by 8 distance sensor into the CLUE, with the scope's cable in the sensor's
  second port, and press A again: the ninth bit goes low.
- Change `DISTANCE_ADDRESS` to 0x77, an address that is always there, and find the change
  in button A's bits.
- Pick another chip on the CLUE from the [datasheets](../datasheets/README.md) page, find
  its address and its part number register in its datasheet, and change the two
  `PRESSURE_` numbers to read it. Not every chip has such a register.
