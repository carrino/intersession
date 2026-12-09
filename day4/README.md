# Day 4: the rover

The robot from day 3, for real: a two-wheeled rover with the CLUE riding on it, a motor
board to drive its wheels and a distance sensor on its nose. It runs the same
`Solver.ino` as day 3. Copy yours over the one here.

**None of this has run on a real rover yet.** It compiles, and its driving has been tried
against a simulated rover, which is not the same thing. Expect to tune the numbers at the
top of `Robot.ino`.

It needs one library more than the other days: in **Tools > Manage Libraries**, install
`STM32duino VL53L4CX`.

## Building it

- The CLUE rides flat, **screen up**. The gyro only reads turning the right way up.
- The distance sensor goes on the nose, facing forward and level, lower than the top of
  the maze walls.
- A STEMMA QT cable from the CLUE to the distance sensor, and another from the sensor's
  second connector to the motor board.
- The left motor's two wires to the motor board's **M1** terminals, the right motor's to
  **M2**.
- The 4×AA battery holder to the motor board's power terminals, red to **+**. This powers
  the motors only. The CLUE runs from its own battery.

## Checking it

Prop the rover up so its wheels are off the table, and leave it still while it starts:
it is measuring its gyro.

- The screen says whether the motor board, the distance sensor and the gyro answered.
- Under that are the distance the sensor reads, in millimetres, and the heading in
  degrees. Move a hand in front of the sensor. Turn the rover to its right by hand: the
  heading should count up.
- **Button B** turns the left wheel forward for a second, then the right. If a wheel
  turns backward, or the wrong one turns first, the comment at the top of `Motors.ino`
  says which numbers to swap.

## Tuning it

In this order, each on the real floor with the batteries you will race on.

1. **The maze** at the top of `day4.ino`: the size of a square, and which squares are the
   start and the goal.
2. **`GAP_MM`** in `Robot.ino`. Stand the rover in the middle of a square, facing a wall.
   The distance on the screen is `GAP_MM`.
3. **Turning.** Put the rover in a square with walls on three sides and press A: the
   solver you are given drives at a wall and turns right, over and over. Raise
   `TURN_CREEP` until every turn finishes; lower `TURN_POWER` if it spins past and has to
   come back.
4. **Driving.** Raise `DRIVE_CREEP` until it never stalls short of a wall. Set
   `SQUARE_MS` to how long one square takes; it is only a first guess, and the rover
   corrects it as it goes.

## Running it

Stand the rover on the start square facing north, square to the walls: push its tail
against the wall behind it, then slide it to the middle. Press **A** and take your hand
away. Press **A** again at any time to stop it.

How well it stays in the middle of the squares depends on how often it faces a wall,
because a wall right in front of it is the only thing it can measure itself against. A
solver that looks around a lot drives more accurately than one that does not.

## The sketch's tabs

| Tab | What it is |
|---|---|
| `Solver` | The robot's brain: the same tab as day 3 |
| `Robot` | The day 3 commands, done with motors: forward, turn, is there a wall |
| `Motors` | Drives the two wheels through the motor board |
| `Distance` | Reads the distance sensor on the nose |
| `Heading` | Which way the rover is pointing, from the gyro |
