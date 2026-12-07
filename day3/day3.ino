// Day 3: a robot that finds its way through a maze, on the screen.
//
// Needs the Adafruit nRF52 board package and the libraries listed in README.md.
//
// This file runs the show: it puts the robot at the start, asks the solver for one move
// after another until the robot is on the goal, and keeps score. The rest is in four tabs:
//
//   Solver.ino  the robot's brain: the tab you change
//   Levels.ino  the mazes, drawn in text. Add your own here.
//   Maze.ino    reads a maze from its text and draws it (the same tab as day 2)
//   Robot.ino   the robot: what it can sense and do, and how it is drawn
//
// Button A starts the maze again. Button B goes to the next maze.

#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>

// CLUE pin numbers.
const int TFT_CS_PIN = 31, TFT_DC_PIN = 32, TFT_RESET_PIN = 33, TFT_BACKLIGHT_PIN = 34;
const int BUTTON_A_PIN = 5, BUTTON_B_PIN = 11;  // pressed = LOW
const int SPEAKER_PIN = 46;

// The screen, and the maze drawn on it. Every tab draws with these.
const int SCREEN = 240;         // the screen is 240 by 240 pixels
const int STATUS_HEIGHT = 30;   // pixels kept clear at the top for a line of text
const int WALL = 3;             // how thick a wall is, in pixels
const int MAX_ACROSS = 8, MAX_DOWN = 7;  // the most squares of maze that fit on it
enum Side { NORTH, EAST, SOUTH, WEST };  // the four sides of a square, clockwise from the top

// A solver that has not found the goal after this many steps is going round in circles.
const int MAX_STEPS = 999;

Adafruit_ST7789 display(&SPI1, TFT_CS_PIN, TFT_DC_PIN, TFT_RESET_PIN);
GFXcanvas16 statusLine(SCREEN, 16);  // the line of text at the top, drawn in memory then sent in one go

int level = 0;          // which maze is being solved, counting from 0
bool finished = false;  // the robot reached the goal or gave up; waiting for a button
bool askedA = false, askedB = false;  // a button has been pressed since we last looked

void setup() {
  pinMode(BUTTON_A_PIN, INPUT_PULLUP);
  pinMode(BUTTON_B_PIN, INPUT_PULLUP);
  display.init(SCREEN, SCREEN);
  display.setRotation(1);
  pinMode(TFT_BACKLIGHT_PIN, OUTPUT);
  digitalWrite(TFT_BACKLIGHT_PIN, HIGH);
  startLevel();
}

void loop() {
  if (!finished) {
    solverStep();
    if (atGoal()) {
      finished = true;
      tone(SPEAKER_PIN, 1760, 400);
      showScore(ST77XX_GREEN);
    } else if (stepsTaken() >= MAX_STEPS) {
      finished = true;
      tone(SPEAKER_PIN, 150, 400);
      showScore(ST77XX_RED);
    } else {
      showScore(ST77XX_WHITE);
    }
  }
  waitAndWatch(1);
  if (askedB) {
    level = (level + 1) % levelCount();
  }
  if (askedA || askedB) {
    startLevel();
  }
}

// Loads the current maze, draws it, puts the robot on its start square, and tells the
// solver to start afresh.
void startLevel() {
  loadMaze(levelLines(level));
  display.fillScreen(ST77XX_BLACK);
  drawMaze(display, 0, 0);
  placeRobotAtStart();
  solverStart();
  showScore(ST77XX_WHITE);
  finished = false;
  askedA = askedB = false;
}

// The line at the top: how many steps so far, and how many bumps into walls.
// White while the robot is looking, green once it is on the goal, red if it gave up.
void showScore(uint16_t color) {
  statusLine.fillScreen(ST77XX_BLACK);
  statusLine.setTextSize(2);
  statusLine.setTextColor(color);
  statusLine.setCursor(4, 0);
  statusLine.print(stepsTaken());
  statusLine.print(" steps  ");
  statusLine.print(bumpsTaken());
  statusLine.print(" bumps");
  display.drawRGBBitmap(0, 4, statusLine.getBuffer(), SCREEN, 16);
}

// Waits that many milliseconds, noticing any button that goes down on the way. The robot
// waits with this while it moves, so a quick press in the middle of a move is not missed.
void waitAndWatch(int ms) {
  static bool wasDownA = false, wasDownB = false;
  for (int i = 0; i < ms; i++) {
    bool downA = digitalRead(BUTTON_A_PIN) == LOW, downB = digitalRead(BUTTON_B_PIN) == LOW;
    askedA = askedA || (downA && !wasDownA);
    askedB = askedB || (downB && !wasDownB);
    wasDownA = downA;
    wasDownB = downB;
    delay(1);
  }
}
