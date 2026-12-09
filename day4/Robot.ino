// Robot.ino: the robot, on wheels.
//
// What it adds: the same commands as day 3's robot, so the same solver drives this one:
// wallAhead(), forward(), turnLeft(), turnRight(), squareX(), squareY(), facing() and
// atGoal().
//
// Why it is harder here: the screen robot was told where the walls were and moved exactly
// one square. This one has to measure. It has no way to count how far its wheels have
// rolled, so:
//
//   - A turn is "spin until the gyro says a quarter turn".
//   - Straight is "push both wheels, and push one a bit harder whenever the gyro says we
//     have swung off line".
//   - One square is "until the wall ahead is one square nearer", when there is a wall in
//     sight to measure against, and "for as long as a square usually takes" when not. It
//     learns how long that is from the squares it could measure.
//   - Whenever it finds a wall right in front of it, it creeps until the wall is exactly
//     as far away as it should be. That is the only thing that puts right the small
//     errors every move adds, so a solver that looks at walls often stays on track.
//   - Where it is in the maze is only what it has counted. Nothing tells it if it is wrong.
//
// Every number below is a guess that has only been tried on a simulated rover. Tune them
// on the real floor, in the order day 4's README gives.

// Turning.
const float TURN_POWER = 0.5;        // the hardest push while turning: 1 is flat out
const float TURN_CREEP = 0.3;        // the gentlest push that still turns the rover
const float TURN_GAIN = 0.02;        // push for each degree still to turn
const float TURN_CLOSE = 2;          // degrees: near enough to call the turn done
const int TURN_LIMIT_MS = 3000;      // give up on a turn after this long
const int TURN_TRIES = 4;            // how many goes it gets at stopping within TURN_CLOSE

// Driving straight.
const float DRIVE_POWER = 0.5;       // the push for driving forward
const float DRIVE_CREEP = 0.3;       // the gentlest push that still moves the rover
const float STEER = 0.03;            // extra push on one wheel for each degree off line
const int SQUARE_MS = 1000;          // a first guess at how long one square takes at DRIVE_POWER

// Measuring by the wall ahead.
const int GAP_MM = 90;               // what the sensor reads with the rover in the middle of a square, facing a wall
const int SLOW_MM = 80;              // start slowing this far short of where it should stop
const int NEAR_ENOUGH_MM = 10;       // how exactly it lines up on a wall right in front of it
const int LINE_UP_LIMIT_MS = 1000;   // give up lining up after this long
const int SETTLE_MS = 200;           // a pause after each move for the rover to stop rocking

int robotX, robotY;          // the square the rover believes it is on
int quarterTurns;            // quarter turns to the right since the start; left turns count down
int steps, bumps;            // forwards and turns so far, and forwards refused because of a wall
bool looked;                 // the wall ahead has been checked since the last move
bool wallSeen;               // and this is what the check found
int seenMm;                  // and the distance it read
float squareMs;              // how long a square takes, as learned so far

// How far one square forward is, across and down, for each way the rover can face.
const int ACROSS[] = {0, 1, 0, -1};
const int DOWN[] = {-1, 0, 1, 0};

// Call with the rover standing on the start square, facing north.
void placeRobotAtStart() {
  robotX = START_X;
  robotY = START_Y;
  quarterTurns = 0;
  steps = bumps = 0;
  looked = false;
  squareMs = SQUARE_MS;
  zeroHeading();
}

// ---- What a solver can ask ----

// Is there a wall on the far side of this square? Measured once, then remembered until
// the rover moves. A wall this close is also a chance to get back to the middle of the
// square, so it takes it.
bool wallAhead() {
  if (!looked) {
    seenMm = freshDistance();
    wallSeen = seenMm != NOTHING_IN_SIGHT && seenMm < GAP_MM + SQUARE_MM / 2;
    if (wallSeen) {
      lineUpOnWall();
    }
    looked = true;
  }
  return wallSeen;
}

bool atGoal() {
  return robotX == GOAL_X && robotY == GOAL_Y;
}

int squareX() {
  return robotX;
}

int squareY() {
  return robotY;
}

Side facing() {
  return (Side)(((quarterTurns % 4) + 4) % 4);
}

int stepsTaken() {
  return steps;
}

int bumpsTaken() {
  return bumps;
}

// ---- What a solver can do ----

// Drives one square forward. If there is a wall in the way it stays put, and counts a bump.
void forward() {
  steps++;
  if (wallAhead()) {
    bumps++;
    tone(SPEAKER_PIN, 150, 200);
    return;
  }

  // If there is a wall in sight farther on, it is some whole number of squares beyond
  // where the rover should stop. Work out what the sensor should read when it gets there.
  bool measuring = seenMm != NOTHING_IN_SIGHT;
  int stopAtMm = GAP_MM + max(0, (seenMm - GAP_MM - SQUARE_MM / 2) / SQUARE_MM) * SQUARE_MM;

  uint32_t began = millis(), gone = 0, cruisedMs = 0;
  int mm = seenMm, cruisedMm = 0;
  while (true) {
    stopIfAsked();
    updateHeading();
    mm = distanceAhead();
    gone = millis() - began;
    if (mm != NOTHING_IN_SIGHT && mm <= GAP_MM) {
      break;                                    // whatever the plan was, never into a wall
    }
    bool nearlyThere = measuring && mm != NOTHING_IN_SIGHT && mm - stopAtMm < SLOW_MM;

    // Believe the wall only while it comes closer at least a third as fast as the clock
    // says it should. A side wall caught by the edge of the sensor's view stays the same
    // distance off however far the rover drives; from then on, go by the clock.
    if (measuring && !nearlyThere && gone >= squareMs / 2) {
      float byTheClock = SQUARE_MM * gone / squareMs;
      if (mm == NOTHING_IN_SIGHT || seenMm - mm < byTheClock / 3) {
        measuring = false;
      }
    }
    if (measuring) {
      if ((mm != NOTHING_IN_SIGHT && mm <= stopAtMm) || gone >= squareMs * 3 / 2) {
        break;                                  // by the wall, or something is badly wrong
      }
      if (!nearlyThere && mm != NOTHING_IN_SIGHT) {
        cruisedMs = gone;                       // how long, and how far, at full push
        cruisedMm = seenMm - mm;
      }
    } else if (gone >= squareMs) {
      break;                                    // by the clock
    }
    driveStraight(nearlyThere ? DRIVE_CREEP : DRIVE_POWER);  // slow down to stop on the mark
    delay(5);
  }
  stopAndSettle();
  robotX += ACROSS[facing()];
  robotY += DOWN[facing()];

  // A wall in sight says how far the rover really went in the time. Move the guess for
  // "how long is a square" halfway to what that works out as, unless it works out as
  // something wildly different, which means the measurement was not of the wall ahead.
  if (cruisedMm > SQUARE_MM / 3) {
    float measuredMs = cruisedMs * (float)SQUARE_MM / cruisedMm;
    if (measuredMs > squareMs * 0.6f && measuredMs < squareMs * 1.4f) {
      squareMs += 0.5f * (measuredMs - squareMs);
    }
  }
}

void turnLeft() {
  turn(-1);
}

void turnRight() {
  turn(1);
}

// ---- How it is done ----

// Turns a quarter turn on the spot: quarters is 1 for right, -1 for left. It aims for a
// whole number of quarter turns from where the run started, not a quarter turn from
// wherever it is now, so a little error in one turn is put right by the next. A spinning
// rover does not stop dead, so once it has stopped it checks, and goes again if it missed.
void turn(int quarters) {
  steps++;
  quarterTurns += quarters;
  for (int attempt = 0; attempt < TURN_TRIES; attempt++) {
    spinToHeading();
    stopAndSettle();
    if (fabsf(quarterTurns * 90.0f - heading()) < TURN_CLOSE) {
      break;
    }
  }
}

// Spins until the heading is close to where it should be, slowing as it gets near.
void spinToHeading() {
  uint32_t began = millis();
  while (millis() - began < (uint32_t)TURN_LIMIT_MS) {
    stopIfAsked();
    updateHeading();
    float toGo = quarterTurns * 90.0f - heading();
    if (fabsf(toGo) < TURN_CLOSE) {
      return;
    }
    float power = constrain(fabsf(toGo) * TURN_GAIN, TURN_CREEP, TURN_POWER);
    if (toGo < 0) {
      power = -power;
    }
    drive(power, -power);  // left wheel forward and right wheel back turns it right
    delay(5);
  }
}

// Creeps forward or back until the wall right ahead is exactly as far off as it is from
// the middle of a square.
void lineUpOnWall() {
  uint32_t began = millis();
  bool moved = false;
  while (millis() - began < (uint32_t)LINE_UP_LIMIT_MS) {
    stopIfAsked();
    updateHeading();
    int mm = distanceAhead();
    if (mm == NOTHING_IN_SIGHT || abs(mm - GAP_MM) <= NEAR_ENOUGH_MM) {
      break;
    }
    driveStraight(mm > GAP_MM ? DRIVE_CREEP : -DRIVE_CREEP);
    moved = true;
    delay(5);
  }
  if (moved) {
    stopAndSettle();
  }
}

// Pushes both wheels, and one a little harder if the rover has swung off the line it
// should be on. Works backward too.
void driveStraight(float power) {
  float steer = STEER * (quarterTurns * 90.0f - heading());
  drive(power + steer, power - steer);
}

// Brakes, then waits for the rover to stop rocking, still adding up any turning.
void stopAndSettle() {
  stopWheels();
  uint32_t began = millis();
  while (millis() - began < (uint32_t)SETTLE_MS) {
    updateHeading();
    delay(5);
  }
  looked = false;
}
