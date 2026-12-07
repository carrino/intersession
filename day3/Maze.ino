// Maze.ino: a maze you can type.
//
// What it adds: loadMaze() reads a maze drawn in text, like the ones in Levels.ino, into
// tables of where the walls are. wallOnSide() answers "is there a wall on this side of
// this square?", markAt() says what is in a square, and drawMaze() draws the lot.
//
// Why text: a maze drawn with + - and | can be read and changed by anyone, without a tool.
// Every square is three characters wide and two lines tall:
//
//     +--+--+      a line of corners (+) and the walls between them (--, or two spaces)
//     |S    |      a line of walls (|, or a space) and what is in each square
//     +--+--+
//
// In a square, S is where to start, G is the goal, and O is a hole.
//
// Squares are numbered from the top left: x counts across from 0, y counts down from 0.

int squaresAcross, squaresDown;  // the size of the maze that is loaded
int squareSize;                  // pixels along one side of a square
int mazeLeft, mazeTop;           // where the maze's top left corner is on the screen
bool wallAbove[MAX_DOWN + 1][MAX_ACROSS];   // a wall along the top of square (x, y); the last row is the bottom edge
bool wallBefore[MAX_DOWN][MAX_ACROSS + 1];  // a wall along the left of square (x, y); the last column is the right edge
char marks[MAX_DOWN][MAX_ACROSS];           // what is in each square: 'S', 'G', 'O' or a space

// Reads a maze from its lines of text. The list of lines ends with NULL.
void loadMaze(const char **lines) {
  int lineCount = 0;
  while (lines[lineCount] != NULL) {
    lineCount++;
  }
  squaresDown = min((lineCount - 1) / 2, MAX_DOWN);
  squaresAcross = min(((int)strlen(lines[0]) - 1) / 3, MAX_ACROSS);
  squareSize = min((SCREEN - WALL) / squaresAcross, (SCREEN - STATUS_HEIGHT - WALL) / squaresDown);
  mazeLeft = (SCREEN - squaresAcross * squareSize) / 2;
  mazeTop = STATUS_HEIGHT + (SCREEN - STATUS_HEIGHT - squaresDown * squareSize) / 2;

  for (int y = 0; y <= squaresDown; y++) {
    for (int x = 0; x <= squaresAcross; x++) {
      const char *cornerLine = lines[2 * y];
      const char *squareLine = y < squaresDown ? lines[2 * y + 1] : "";
      if (x < squaresAcross) {
        wallAbove[y][x] = cornerLine[3 * x + 1] == '-';
      }
      if (y < squaresDown) {
        wallBefore[y][x] = squareLine[3 * x] == '|';
      }
      if (x < squaresAcross && y < squaresDown) {
        marks[y][x] = squareLine[3 * x + 1];
      }
    }
  }
}

// How many squares the loaded maze has across and down, and how many pixels wide one is.
int mazeAcross() {
  return squaresAcross;
}

int mazeDown() {
  return squaresDown;
}

int squarePixels() {
  return squareSize;
}

// Whether square (x, y) has a wall on that side.
bool wallOnSide(int x, int y, Side side) {
  switch (side) {
    case NORTH: return wallAbove[y][x];
    case EAST: return wallBefore[y][x + 1];
    case SOUTH: return wallAbove[y + 1][x];
    default: return wallBefore[y][x];
  }
}

// What is in square (x, y): 'S', 'G', 'O' or a space. Off the maze counts as a space.
char markAt(int x, int y) {
  if (x < 0 || x >= squaresAcross || y < 0 || y >= squaresDown) {
    return ' ';
  }
  return marks[y][x];
}

// Finds the first square with that mark and puts where it is in x and y.
bool findMark(char mark, int &x, int &y) {
  for (y = 0; y < squaresDown; y++) {
    for (x = 0; x < squaresAcross; x++) {
      if (marks[y][x] == mark) {
        return true;
      }
    }
  }
  x = y = 0;
  return false;
}

// Where on the screen a square's left and top edges and its middle are, in pixels.
int leftOf(int x) {
  return mazeLeft + x * squareSize;
}

int topOf(int y) {
  return mazeTop + y * squareSize;
}

int middleX(int x) {
  return leftOf(x) + squareSize / 2;
}

int middleY(int y) {
  return topOf(y) + squareSize / 2;
}

// Which square a point on the screen is in. Off the maze gives a square that is not there.
int squareAtX(float pixelX) {
  return floorf((pixelX - mazeLeft) / squareSize);
}

int squareAtY(float pixelY) {
  return floorf((pixelY - mazeTop) / squareSize);
}

// Draws the whole maze: what is in the squares, then the walls over the top. It can draw
// on the screen or on a small canvas in memory, which is anything that is an Adafruit_GFX.
// (shiftX, shiftY) is where that canvas's top left corner sits on the screen; for the
// screen itself it is (0, 0).
void drawMaze(Adafruit_GFX &on, int shiftX, int shiftY) {
  for (int y = 0; y < squaresDown; y++) {
    for (int x = 0; x < squaresAcross; x++) {
      drawMark(on, x, y, shiftX, shiftY);
    }
  }
  for (int y = 0; y <= squaresDown; y++) {
    for (int x = 0; x <= squaresAcross; x++) {
      if (x < squaresAcross && wallAbove[y][x]) {
        on.fillRect(leftOf(x) - WALL / 2 - shiftX, topOf(y) - WALL / 2 - shiftY, squareSize + WALL, WALL, ST77XX_WHITE);
      }
      if (y < squaresDown && wallBefore[y][x]) {
        on.fillRect(leftOf(x) - WALL / 2 - shiftX, topOf(y) - WALL / 2 - shiftY, WALL, squareSize + WALL, ST77XX_WHITE);
      }
    }
  }
}

// Draws what is in a square: the goal as a green square, a hole as a dark pit.
void drawMark(Adafruit_GFX &on, int x, int y, int shiftX, int shiftY) {
  int centerX = middleX(x) - shiftX, centerY = middleY(y) - shiftY;
  if (marks[y][x] == 'G') {
    on.fillRect(centerX - squareSize / 4, centerY - squareSize / 4, squareSize / 2, squareSize / 2, ST77XX_GREEN);
  }
  if (marks[y][x] == 'O') {
    on.fillCircle(centerX, centerY, squareSize / 3, 0x4208);  // a dark grey rim
    on.fillCircle(centerX, centerY, squareSize / 3 - 2, ST77XX_BLACK);
  }
}
