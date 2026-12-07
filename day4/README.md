# Day 4: the rover

The robot from day 3, for real: a two-wheeled rover with the CLUE riding on it, a motor
board to drive its wheels and a distance sensor on the front for eyes.

**So far this is only a bench check.** It finds out whether the CLUE can reach the motor
board and the distance sensor, and whether each wheel turns. Driving a square at a time,
and the day 3 solver steering it, come next.

It needs one library more than the other days: in **Tools > Manage Libraries**, install
`STM32duino VL53L4CX`.

## Wiring

- A STEMMA QT cable from the CLUE to the distance sensor, and another from the sensor's
  second connector to the motor board.
- The left motor's two wires to the motor board's **M1** terminals, the right motor's to
  **M2**.
- The 4×AA battery holder to the motor board's power terminals, red to **+**. This powers
  the motors only. The CLUE runs from USB or its own battery.

## Running it

Prop the rover up so its wheels are off the table, then upload.

- The screen says whether the motor board and the distance sensor answered.
- Under that is the distance the sensor reads, in millimetres. Move a hand in front of it.
- Button A turns the left wheel forward for a second. Button B does the right wheel. If a
  wheel turns backward, or the wrong wheel turns, the comment at the top of `Motors.ino`
  says which numbers to swap.

## The sketch's tabs

| Tab | What it is |
|---|---|
| `Motors` | Drives the two wheels through the motor board |
| `Distance` | Reads the distance sensor on the front |
