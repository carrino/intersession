# The week: one maze, three times

The plan for the week, for whoever is teaching it. Nobody latched onto a project of their
own, so everyone builds the same one, and it is the same idea three times over, each time
closer to the real world:

1. **A marble maze** on the CLUE's screen, rolled by tilting the board ([day 2](day2/README.md)).
2. **A robot in a maze** on the screen, steered by a solver each student writes
   ([day 3](day3/README.md)).
3. **A rover in a cardboard maze** on the floor, steered by the same solver
   ([day 4](day4/README.md)).

The schedule is short and the students lose time to campus tours, so they do not build
the platforms. Every stage is a finished sketch, and their work is the part that takes
thinking: the solver, and getting a real rover to do what the screen robot did. Stages 1
and 2 need nothing but a CLUE each, so there is a finished project whatever happens to
the hardware. The week ends with a race through a maze nobody has seen.

## Where it stands

| Stage | Sketch | State |
| --- | --- | --- |
| Marble maze | `day2` | Written. Compiles, and has been run off the board against a stand-in for the screen and the motion chip: every level can be finished, and ten minutes of random shaking per level never put the marble through a wall. **Not yet on a real board**, so how it feels, and which way is downhill, are untested. |
| Robot on the screen | `day3` | Written. Compiles, and has been run off the board with four solvers on all five mazes; the step counts are at the bottom of this page. **Not yet on a real board.** |
| Rover | `day4` | Written: the checks at power-on, and the same commands as day 3's robot done with motors, the distance sensor and the gyro. Compiles, and has been driven through mazes by a simulated rover (below). **Nothing in it has touched hardware**, and a simulation I wrote myself proves less than ten minutes with the real thing. |

## The order of things

In the order they have to happen, so that whatever time the tours leave, the cut comes
off the end. Four students, a CLUE each. On the rover they work in two pairs, with the
third rover as mine and as the spare.

| Block | Sketch | They do | Done when |
| --- | --- | --- | --- |
| 1. Get going | `day1` | Upload, name a board, see the sensors on the page, commit one change | Every laptop can upload, and everyone has pushed a commit |
| 2. The solver | `day3` | Write solvers, maze by maze: turn right at walls, a hand on the wall, then one that remembers | Everyone's robot gets through the island maze |
| 3. The rover | `day4` | In pairs: bench check a rover, tune it, put their solver on it | Each rover gets through a maze on the floor |
| 4. The race | `day3`, `day4` | A maze nobody has seen: on the screen, then on the floor | The demo |

The marble maze (`day2`) is not on that list. It is twenty minutes of play that shows
the motion sensor and the screen doing something, and it is there for the first day, for
whoever is waiting for a rover, or to take home.

Block 2 is the one not to cut: it is where the students write code of their own, and it
needs no hardware beyond the CLUE. If the time is very short, I build and tune the rovers
beforehand and block 3 becomes "put your solver on it".

The lectures in [`SLIDES.md`](SLIDES.md) fit round these: 1 (circuit basics) before
block 1, 3 (chips talking to chips) and the PWM part of 4 before block 3, since the motor
board is an I2C chip making PWM.

## Before class: check the one rover

One rover's worth of parts is here. Before ordering two more, find out whether the CLUE
can drive the motor board at all. That is the one thing I could not confirm from the
product pages.

1. Build the chassis. Wire it as in [day 4's README](day4/README.md): a STEMMA QT cable
   from the CLUE to the distance sensor, another on to the motor board, motors to M1 and
   M2, the 4×AA holder to the motor power terminals.
2. In the Arduino IDE install the `STM32duino VL53L4CX` library, then upload `day4`.
3. Read the screen:
   - **`Motors: found`** means the motor board's logic is powered through the STEMMA QT
     connector and answers at its usual address. Press B: the left wheel should turn,
     then the right. If the board is found but a wheel does not turn, check the AA batteries first;
     then it is my register code, which is the part of `Motors.ino` not taken from a
     library.
   - **`Motors: MISSING`** most likely means the connector does not power the board's
     logic. It is made to sit on a Raspberry Pi and take 3.3 V from the Pi's header. The
     fix is four wires into the socket on its underside instead: one of the STEMMA QT
     cables that end in header pins, with red (3.3 V) in pin 1, blue (SDA) in pin 3,
     yellow (SCL) in pin 5 and black (ground) in pin 6, numbered as on a Raspberry Pi.
     Looking at the socket from underneath mirrors the numbering, so count twice.
   - **`Distance: found`** and a number that follows your hand. Then point the sensor
     along the floor of an empty room from where it will sit on the rover: it should say
     a metre or more, or `nothing in sight`. If it reports the floor half a metre away,
     tilt it up a few degrees.
4. Measure the rover: its width, and the widest circle it sweeps when it spins on the
   spot. Those set the size of the maze squares.

Do not plug a NeoDriver in alongside the motor board: both answer at address 0x60.

Then tune it on a few squares of maze, in the order in [day 4's README](day4/README.md).
Tell me what the screen said, what you measured and what did not behave, and I will fix
the code to match the real rover.

## What to order

For three rovers, once the bench check passes.

| Part | Have | Need | Order |
| --- | --- | --- | --- |
| [Rover chassis kit](https://www.adafruit.com/product/2939) | 1 | 3 | 2 |
| [Motor bonnet](https://www.adafruit.com/product/4280) | 1 | 3 | 2 |
| [4×AA holder](https://www.adafruit.com/product/830) | 1 | 3 | 2 |
| [VL53L4CX distance sensor](https://www.adafruit.com/product/5425) | 2 | 3 | 1, or 2 for a spare |
| AA batteries | | 12 | 16 or more: motors eat them |
| Foam board, 20 × 30 in | | 5 sheets | 6 |
| Painter's tape, hot glue | | | a roll, a few sticks |

Already covered by what arrived: a battery for each CLUE (four LiPo cells, five 3×AAA
holders) and the STEMMA QT cables, two per rover. The 50 mm cables may be too short to
reach from the CLUE to a sensor on the rover's nose; the 200 mm ones from Digi-Key are the
ones to use.

If the bench check says the motor board needs header wiring, the four cables with header
pins from Digi-Key cover three rovers.

## The maze on the floor

Suggestions, to try with three or four panels before cutting the lot.

- **Squares of about 30 cm.** Adafruit gives the chassis as about 16 by 10 cm. It has to
  spin on the spot inside a square without touching a wall, so the square is the widest
  circle it sweeps plus a few centimetres each side. Measure before cutting.
- **Walls of white foam board, 12 cm tall.** White is what the distance sensor sees best,
  and the wall has to be taller than the sensor sits. One 20 × 30 inch sheet cuts into
  eight panels of 30 × 12 cm.
- **Four squares by four** is 1.2 m across and is plenty: sixteen panels round the
  outside and about a dozen inside. Five sheets, six with spares.
- **Standing them up.** Mark the grid on the floor in painter's tape, which also shows the
  students where the squares are. Panels that meet at a corner hold each other up with a
  strip of tape down the joint. A panel on its own needs a foot: a short offcut
  hot-glued across each end, taped to the floor.
- **Keep it loose.** The point of the race is a maze nobody has seen, so the inside walls
  should lift out and go back somewhere else in a minute.

## How the rover does what the screen robot does

The same `Solver.ino` runs on both.

| Command | On the screen | On the rover |
| --- | --- | --- |
| `wallAhead()` | Looks it up in the maze | The distance sensor reads less than most of a square. If so, the rover also creeps until the wall is exactly as far off as it is from the middle of a square |
| `forward()` | Slides one square | Drives straight, holding its heading with the gyro, until the wall ahead is one square nearer. With no wall in sight it drives for as long as a square has been taking |
| `turnLeft()`, `turnRight()` | Turns the arrow | Spins on the spot until the gyro has counted to the next quarter turn, checks once it has stopped, and goes again if it missed |
| `squareX()`, `squareY()`, `facing()` | Known | Counted from the moves it has made, from the start square it is told |
| `atGoal()` | Standing on the green square | Standing on the square it was told is the goal |

What makes it hard, and is the real lesson of the week:

- **No wheel sensors.** Distance is time at a speed, and the speed sags with the
  batteries. The rover learns how long a square takes from the squares where it had a
  wall to measure against.
- **Small errors add up.** Every move is a little off. A wall right ahead is the only
  thing the rover can measure itself against, so it lines up on every one it looks at. A
  solver that looks around a lot drives more accurately than one that does not.
- **The sensor sees a cone, not a line.** In a corridor the edge of the cone catches the
  side walls and reports them as a wall ahead. The code narrows the sensor's view and
  only trusts a wall that comes closer as the rover drives.
- **The compass is no use.** The motors have magnets. Heading is the gyro alone, and
  nothing corrects it: a rover put down crooked stays crooked, and the gyro drifts
  slowly over a long run.

### What the simulation showed

The driving code was run against a simulated rover: wheels with lag, a dead band and a
mismatch, a gyro with an offset and noise, and a distance sensor that reports the nearest
wall inside a cone. It is my own model, so it shows whether the logic holds together,
not whether the numbers suit the real rover.

- **Four-by-four mazes, like the one planned for the floor:** six mazes and three
  solvers under five conditions, 90 runs: as designed; one wheel 12% weak; batteries 25%
  down; batteries 20% up; and put down 25 mm off and 4 degrees crooked. Every run reached
  the goal, never more than 3.5 cm from the middle of a square at the end of a move, and
  with the rover's middle never closer than 11 cm to a wall.
- **If narrowing the sensor's view does not work** and it sees its full 18 degree cone,
  13 of 18 runs reached the goal. The rest mistook a side wall for the wall ahead and
  drove too far. That is the first thing to check on the real sensor: stood in the middle
  of a long corridor it should read the far wall, not a number that stays put as the
  rover is slid forward.
- **Bigger mazes, up to eight by seven:** all fine as designed, with a weak wheel and
  with fresh batteries. With the batteries down, a crooked start or the full cone, the
  rover lost count of its square in the two biggest. Corridors longer than about four
  squares are past what the sensor can see, so the rover drives them by the clock.
- The first version, which drove by the clock and never lined up on walls, got lost
  within a few squares under every condition but the ideal one. That is the difference
  between a robot on a screen and one on a floor, and worth showing the class.

## If the rover does not work out

The week still ends with something: the race is run on the screen, with a maze I
draw that morning, and one rover, mine, as the demo of where it was going.

## The solvers, for the teacher

Spoilers. The students get the first one and write the rest.

Steps each solver takes on the five mazes in `day3/Levels.ino`. A dash means it never
gets there.

| Maze | Shortest way, in squares | Turn right at walls | Right hand on the wall | Left hand on the wall | Go where you have been least |
| --- | --- | --- | --- | --- | --- |
| 1 Spiral | 24 | 32 | 64 | 80 | 128 |
| 2 First maze | 9 | – | 27 | 75 | 57 |
| 3 Which hand | 17 | – | 135 | 57 | 341 |
| 4 Island | 22 | – | – | – | 381 |
| 5 Race | 11 | – | – | – | 60 |

Things worth drawing out of that table: on the spiral the simplest solver wins, because
it never looks sideways and looking costs steps. On the island, a hand on the wall goes
round for ever because the walls round the goal touch no wall the hand ever started on.
And the last solver always gets there but is wasteful: it turns a full circle on every
square, looking again at walls it has already seen. That waste is what the race is about.

**A hand on the wall.** Turn toward the hand, then turn back until the way is clear.

```cpp
void solverStep() {
  turnRight();
  while (wallAhead()) {
    turnLeft();
  }
  forward();
}
```

**Go where you have been least.** Count visits to each square, look all the way round,
and take the open way that leads to the square visited least.

```cpp
int beenThere[MAX_DOWN][MAX_ACROSS];  // how many times the robot has stood on each square

void solverStart() {
  memset(beenThere, 0, sizeof(beenThere));
}

void solverStep() {
  const int ACROSS_BY_FACING[] = {0, 1, 0, -1}, DOWN_BY_FACING[] = {-1, 0, 1, 0};
  beenThere[squareY()][squareX()]++;

  // Look all the way round. Remember which open way leads to the least visited square.
  int bestTurns = 0, fewest = 30000;
  for (int turns = 0; turns < 4; turns++) {
    if (!wallAhead()) {
      int been = beenThere[squareY() + DOWN_BY_FACING[facing()]][squareX() + ACROSS_BY_FACING[facing()]];
      if (been < fewest) {
        fewest = been;
        bestTurns = turns;
      }
    }
    turnRight();
  }
  // Four right turns later the robot faces the way it began. Turn to the best way and go.
  for (int turns = 0; turns < bestTurns; turns++) {
    turnRight();
  }
  forward();
}
```

Where a quick student goes next: keep a table of the walls seen so far and stop looking
at ones already known; turn left instead of right three times; and once the goal has been
found, work out the shortest way back through the squares already mapped and drive it on
a second run.
