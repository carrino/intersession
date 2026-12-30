# I2C demo: one I2C message per button press

A sketch for looking at I2C on a scope. The day 1 sketch sends hundreds of messages a
second, so a scope shows a blur of them. This one keeps the bus silent until a button is
pressed, and each press sends one message:

- **Button A** asks "is anyone at address 0x29?", which is the 8 by 8 distance sensor's
  address. The message is the address and nothing else.
- **Button B** runs motor M1 for as long as it is held: one message to the motor bonnet
  when it is pressed and one when it is let go.

The screen says what was sent and whether anyone answered. The CLUE's own sensors share
the same two wires, but a chip only speaks when its address is called, and this sketch
calls none of theirs.

Upload it the same way as day 1: the steps are in the [main README](../README.md).

## The sketch's tabs

`i2cDemo.ino` has the pins, `setup()`, `loop()` and button A's message.

| Tab | What it is |
|---|---|
| `Motors` | The motor bonnet: waking it up, and the one message that runs M1 or stops it |

## What each message looks like

The bus runs at 100,000 bits a second here, so each bit is 10 microseconds wide. Both
wires rest high. A message starts when the data line falls while the clock is still high,
and each byte is eight bits followed by a ninth in which the chip being spoken to pulls
the data line low to say it heard.

| Button | Bytes on the wire | What they mean |
|---|---|---|
| A | `52` | The address 0x29 as seven bits, `0101001`, then a `0` for "I want to write". The ninth bit is the answer: low if a chip is there, high if nobody is. About 90 microseconds long. |
| B pressed | `C0 26 00 00 00 08` | The bonnet's address 0x60 and the write bit. Then 0x26, the first register of the signal that sets M1's power. Then the count that signal goes on at, 0, and the count it goes off at, 0x0800, low byte first. That is 2048 of 4096: half power. About half a millisecond long. |
| B let go | `C0 26 00 00 00 00` | The same, going off at count 0: stopped. |

A decoder may show the first byte as `52` or as `29`: the same seven address bits, with or
without the write bit after them.

To catch one, set the scope to trigger once on the data line falling, then press the
button. About 20 microseconds a division fits A's message, and 100 fits B's.

## Where to clip on

Clock (SCL), data (SDA) and ground are needed. The bus is the same wires on every board in
the chain, so any of these will do:

- **A STEMMA QT to header cable** in a spare STEMMA QT port: blue is SDA, yellow is SCL,
  black is ground.
- **The motor bonnet's 2×20 socket,** when every port is taken, as on the car where the
  CLUE goes to the 8 by 8 and the 8 by 8 to the bonnet. Push three jumper wires into pin 3
  (SDA), pin 5 (SCL) and pin 6 (ground). The numbering is the Raspberry Pi's, and it is
  easy to count from the wrong end of a loose board: pin 1 is 3.3 V, so check with a meter
  that pin 1 reads 3.3 V against pin 6 first.

The wires are only live while the board they are on is cabled to the CLUE.

## Things to know

- **Plug the bonnet in before the CLUE starts,** or press the CLUE's reset button after.
  The bonnet's chip forgets its settings whenever its power blinks, and this sketch sets it
  up once, at the start, to keep the bus quiet afterwards. A bonnet that was plugged in
  late answers button B's message and does nothing.
- **The start sends seven messages to the bonnet** that no button asked for. After that
  the bus is silent.
- **To see "nobody there" on the car,** take the 8 by 8 out of the chain and cable the CLUE
  straight to the bonnet, with the scope on the bonnet. Unplugging the cable at the CLUE
  takes the scope's wires off the bus as well.

## Things to try

- Change `DISTANCE_ADDRESS` to 0x6A, the motion chip on the CLUE itself, and find the
  change in button A's bits.
- Change `MOTOR_POWER` in the `Motors` tab and find it in button B's last two bytes.
