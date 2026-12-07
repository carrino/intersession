// Robot.ino: the robot, on the screen.
//
// What it adds: a robot that sits on one square of the maze facing one of four ways. It
// can tell whether a wall is right in front of it, drive forward one square, and turn a
// quarter turn left or right. It counts its steps and its bumps, and leaves a dot on
// every square it visits: the more visits, the bigger the dot.
//
// Why so little: this is all a small real robot can do with one distance sensor pointing
// forward. It has no map and cannot see over the walls. A solver written against these
// few commands will drive a real robot through a real maze without being changed.

const int MOVE_MS = 240;     // how long one step takes. Smaller is a faster robot.
const int FRAMES = 8;        // pictures drawn during a step, to make it look like moving
const int ROBOT_PATCH = 64;  // the square of screen redrawn around the robot, in pixels

int robotX, robotY;          // the square the robot is on
Side robotFacing;            // the way it is pointing
int steps, bumps;            // forwards and turns so far, and drives into a wall
uint8_t visits[MAX_DOWN][MAX_ACROSS];  // how many times it has been on each square
GFXcanvas16 robotPatch(ROBOT_PATCH, ROBOT_PATCH);

// How far one square forward is, across and down, for each way the robot can face.
const int ACROSS[] = {0, 1, 0, -1};
const int DOWN[] = {-1, 0, 1, 0};

// Puts the robot on the square marked S, facing north, with its counts back at zero.
void placeRobotAtStart() {
  findMark('S', robotX, robotY);
  robotFacing = NORTH;
  steps = bumps = 0;
  memset(visits, 0, sizeof(visits));
  visits[robotY][robotX] = 1;
  drawRobot(middleX(robotX), middleY(robotY), robotFacing * 90, ST77XX_YELLOW);
}

// ---- What a solver can ask ----

bool wallAhead() {
  return wallOnSide(robotX, robotY, robotFacing);
}

bool atGoal() {
  return markAt(robotX, robotY) == 'G';
}

int squareX() {
  return robotX;
}

int squareY() {
  return robotY;
}

Side facing() {
  return robotFacing;
}

int stepsTaken() {
  return steps;
}

int bumpsTaken() {
  return bumps;
}

// ---- What a solver can do ----

// Drives one square forward. If there is a wall in the way it bumps into it instead, and
// stays where it was.
void forward() {
  steps++;
  if (wallAhead()) {
    bump();
    return;
  }
  int fromX = middleX(robotX), fromY = middleY(robotY);
  robotX += ACROSS[robotFacing];
  robotY += DOWN[robotFacing];
  for (int frame = 1; frame <= FRAMES; frame++) {
    float done = (float)frame / FRAMES;
    drawRobot(fromX + (middleX(robotX) - fromX) * done, fromY + (middleY(robotY) - fromY) * done, robotFacing * 90, ST77XX_YELLOW);
    waitAndWatch(MOVE_MS / FRAMES);
  }
  if (visits[robotY][robotX] < 255) {
    visits[robotY][robotX]++;
  }
}

void turnLeft() {
  turn(-1);
}

void turnRight() {
  turn(1);
}

// ---- How it is done ----

// Turns a quarter turn: quarters is 1 for right, -1 for left.
void turn(int quarters) {
  steps++;
  float fromDegrees = robotFacing * 90;
  robotFacing = (Side)((robotFacing + quarters + 4) % 4);
  for (int frame = 1; frame <= FRAMES; frame++) {
    drawRobot(middleX(robotX), middleY(robotY), fromDegrees + 90.0f * quarters * frame / FRAMES, ST77XX_YELLOW);
    waitAndWatch(MOVE_MS / FRAMES);
  }
}

// Lurches a little way toward the wall and back, in red, with a thud.
void bump() {
  bumps++;
  tone(SPEAKER_PIN, 150, MOVE_MS / 2);
  float lurch = squarePixels() / 6.0f;
  drawRobot(middleX(robotX) + ACROSS[robotFacing] * lurch, middleY(robotY) + DOWN[robotFacing] * lurch, robotFacing * 90, ST77XX_RED);
  waitAndWatch(MOVE_MS / 2);
  drawRobot(middleX(robotX), middleY(robotY), robotFacing * 90, ST77XX_YELLOW);
  waitAndWatch(MOVE_MS / 2);
}

// Draws the robot as an arrowhead with its middle at (x, y) on the screen, pointing
// `degrees` clockwise from north. It redraws a small square of screen around the robot in
// memory, with the maze and the dots under it, and sends that in one go so nothing
// flickers. The robot moves so little between pictures that the same square also wipes
// out where it was.
void drawRobot(float x, float y, float degrees, uint16_t color) {
  int left = constrain((int)x - ROBOT_PATCH / 2, 0, SCREEN - ROBOT_PATCH);
  int top = constrain((int)y - ROBOT_PATCH / 2, STATUS_HEIGHT, SCREEN - ROBOT_PATCH);
  robotPatch.fillScreen(ST77XX_BLACK);
  drawDots(robotPatch, left, top);
  drawMaze(robotPatch, left, top);

  // One step forward and one step to the robot's right, as distances on the screen.
  float size = squarePixels() * 0.3f;
  float aheadX = sinf(radians(degrees)) * size, aheadY = -cosf(radians(degrees)) * size;
  float rightX = -aheadY * 0.7f, rightY = aheadX * 0.7f;
  x -= left;
  y -= top;
  robotPatch.fillTriangle(x + aheadX, y + aheadY,                    // the nose
                          x - aheadX + rightX, y - aheadY + rightY,  // the two back corners
                          x - aheadX - rightX, y - aheadY - rightY, color);
  display.drawRGBBitmap(left, top, robotPatch.getBuffer(), ROBOT_PATCH, ROBOT_PATCH);
}

// Draws a dot on every square the robot has visited: bigger for more visits.
void drawDots(Adafruit_GFX &on, int shiftX, int shiftY) {
  for (int y = 0; y < mazeDown(); y++) {
    for (int x = 0; x < mazeAcross(); x++) {
      if (visits[y][x] > 0) {
        on.fillCircle(middleX(x) - shiftX, middleY(y) - shiftY, min((int)visits[y][x], 4) + 1, ST77XX_BLUE);
      }
    }
  }
}
