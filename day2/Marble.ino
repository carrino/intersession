// Marble.ino: how the marble rolls, bounces and is drawn.
//
// What it adds: rollMarble() moves the marble one small step: the tilt speeds it up,
// friction slows it down, and any wall it has sunk into pushes it back out and bounces it.
// drawMarble() redraws the bit of the screen it is on. marbleIsOver() says what it is on.
//
// Why small steps: nothing here knows where the marble will be in a second. Each step only
// works out the next hundredth of a second from the last: speed changes a little, then
// position changes a little. Do that a hundred times a second and it looks like rolling.
// The orientation code in day 1 follows the board the same way.

const float MARBLE_RADIUS = 6;  // pixels
const float ROLL = 60;          // how hard tilt pushes: pixels/s^2 for each m/s^2 the chip reads
const float LEVEL_ENOUGH = 0.4; // m/s^2: tilt smaller than this is ignored, so the marble can sit still
const float FRICTION = 1.5;     // the share of its speed the marble loses each second
const float BOUNCE = 0.4;       // the share of its speed it keeps when it hits a wall
const float MAX_SPEED = 400;    // pixels a second: under one radius a step, so it cannot jump a wall
const int PATCH = 40;           // the square of screen redrawn around the marble, in pixels

float marbleX, marbleY;  // the middle of the marble, in screen pixels
float speedX, speedY;    // pixels a second, right and down
GFXcanvas16 patch(PATCH, PATCH);

// Puts the marble, standing still, in the middle of the square marked S.
void placeMarbleAtStart() {
  int x, y;
  findMark('S', x, y);
  eraseMarble();
  marbleX = middleX(x);
  marbleY = middleY(y);
  speedX = speedY = 0;
  drawMarble();
}

// Moves the marble on by one step of `seconds`, pushed by a tilt of (tiltX, tiltY) m/s^2
// toward the right and the bottom of the screen.
void rollMarble(float tiltX, float tiltY, float seconds) {
  if (fabsf(tiltX) > LEVEL_ENOUGH) {
    speedX += ROLL * tiltX * seconds;
  }
  if (fabsf(tiltY) > LEVEL_ENOUGH) {
    speedY += ROLL * tiltY * seconds;
  }
  speedX -= speedX * FRICTION * seconds;
  speedY -= speedY * FRICTION * seconds;
  float speed = sqrtf(speedX * speedX + speedY * speedY);
  if (speed > MAX_SPEED) {
    speedX *= MAX_SPEED / speed;
    speedY *= MAX_SPEED / speed;
  }
  marbleX += speedX * seconds;
  marbleY += speedY * seconds;

  for (int y = 0; y < mazeDown(); y++) {
    for (int x = 0; x < mazeAcross(); x++) {
      for (int side = NORTH; side <= WEST; side++) {
        if (wallOnSide(x, y, (Side)side)) {
          bounceOffSide(x, y, (Side)side);
        }
      }
    }
  }
}

// A wall is a line from one corner of a square to the next. Works out where the wall on
// that side of square (x, y) starts and ends on the screen, and bounces the marble off it.
void bounceOffSide(int x, int y, Side side) {
  float left = leftOf(x), top = topOf(y), right = left + squarePixels(), bottom = top + squarePixels();
  switch (side) {
    case NORTH: bounceOff(left, top, right, top); break;
    case EAST: bounceOff(right, top, right, bottom); break;
    case SOUTH: bounceOff(left, bottom, right, bottom); break;
    default: bounceOff(left, top, left, bottom); break;
  }
}

// If the marble overlaps the wall from (x1, y1) to (x2, y2), pushes it straight back out
// and turns round the part of its speed that was heading into the wall.
void bounceOff(float x1, float y1, float x2, float y2) {
  // The nearest point of the wall to the marble: how far along the wall, held to its ends.
  float alongX = x2 - x1, alongY = y2 - y1;
  float along = ((marbleX - x1) * alongX + (marbleY - y1) * alongY) / (alongX * alongX + alongY * alongY);
  along = constrain(along, 0.0f, 1.0f);
  float awayX = marbleX - (x1 + along * alongX), awayY = marbleY - (y1 + along * alongY);
  float gap = sqrtf(awayX * awayX + awayY * awayY);
  float touching = MARBLE_RADIUS + WALL / 2.0f;
  if (gap >= touching || gap == 0) {
    return;
  }
  awayX /= gap;  // now one pixel long, pointing from the wall to the marble
  awayY /= gap;
  marbleX += awayX * (touching - gap);
  marbleY += awayY * (touching - gap);
  float into = -(speedX * awayX + speedY * awayY);  // how fast it was heading into the wall
  if (into > 0) {
    speedX += (1 + BOUNCE) * into * awayX;
    speedY += (1 + BOUNCE) * into * awayY;
    if (into > 60) {
      tone(SPEAKER_PIN, 300 + into, 10);  // a tick, higher the harder the hit
    }
  }
}

// Whether the middle of the marble is over a square with that mark, close enough to its
// middle to count: a third of a square, the size holes and goals are drawn.
bool marbleIsOver(char mark) {
  int x = squareAtX(marbleX), y = squareAtY(marbleY);
  if (markAt(x, y) != mark) {
    return false;
  }
  float offX = marbleX - middleX(x), offY = marbleY - middleY(y);
  return sqrtf(offX * offX + offY * offY) < squarePixels() / 3.0f;
}

// Redraws a small square of the screen around the marble: the maze under it, then the
// marble on top, all in memory, sent to the screen in one go so nothing flickers. The
// marble moves so little in a step that the same square also covers where it just was.
void drawMarble() {
  startPatch();
  patch.fillCircle(marbleX - patchX(), marbleY - patchY(), MARBLE_RADIUS, ST77XX_CYAN);
  sendPatch();
}

// The same, without the marble: for when it is about to jump somewhere else.
void eraseMarble() {
  startPatch();
  sendPatch();
}

// Where the patch's top left corner sits on the screen: centered on the marble, but kept
// on the screen and off the line of text at the top.
int patchX() {
  return constrain((int)marbleX - PATCH / 2, 0, SCREEN - PATCH);
}

int patchY() {
  return constrain((int)marbleY - PATCH / 2, STATUS_HEIGHT, SCREEN - PATCH);
}

void startPatch() {
  patch.fillScreen(ST77XX_BLACK);
  drawMaze(patch, patchX(), patchY());
}

void sendPatch() {
  display.drawRGBBitmap(patchX(), patchY(), patch.getBuffer(), PATCH, PATCH);
}
