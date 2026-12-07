// Day 2: a marble maze. Tilt the board and a marble rolls through a maze on its screen.
//
// Needs the Adafruit nRF52 board package and the libraries listed in README.md.
//
// This file is the game: setup(), loop(), and what happens when the marble falls in a
// hole or reaches the goal. The rest is in three tabs:
//
//   Levels.ino  the mazes, drawn in text. Add your own here.
//   Maze.ino    reads a maze from its text and draws it
//   Marble.ino  how the marble rolls and bounces off the walls
//
// Button A starts the level again. Button B goes to the next level.

#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <Adafruit_LSM6DS33.h>
#include <Adafruit_LSM6DS3TRC.h>
#include <Wire.h>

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

// The marble moves in steps this many milliseconds long: 100 steps a second. Short steps
// are what make it look smooth, and keep it from jumping through a wall in one step.
const int STEP_MS = 10;

Adafruit_ST7789 display(&SPI1, TFT_CS_PIN, TFT_DC_PIN, TFT_RESET_PIN);
GFXcanvas16 statusLine(SCREEN, 16);  // the line of text at the top, drawn in memory then sent in one go

// CLUE boards ship with one of two nearly identical motion chips.
Adafruit_LSM6DS33 lsm6ds33;
Adafruit_LSM6DS3TRC lsm6ds3trc;
Adafruit_LSM6DS *imu = NULL;

int level = 0;             // which maze is being played, counting from 0
uint32_t levelStartMs = 0;
bool won = false;          // the marble is on the goal; waiting for a button

void setup() {
  pinMode(BUTTON_A_PIN, INPUT_PULLUP);
  pinMode(BUTTON_B_PIN, INPUT_PULLUP);
  display.init(SCREEN, SCREEN);
  display.setRotation(1);
  pinMode(TFT_BACKLIGHT_PIN, OUTPUT);
  digitalWrite(TFT_BACKLIGHT_PIN, HIGH);

  unstickI2cBus();
  if (lsm6ds33.begin_I2C()) {
    imu = &lsm6ds33;
  } else if (lsm6ds3trc.begin_I2C()) {
    imu = &lsm6ds3trc;
  }
  startLevel();
}

void loop() {
  static uint32_t lastStepMs = 0, lastStatusMs = 0;
  if (!every(STEP_MS, lastStepMs)) {
    return;
  }
  if (pressed(BUTTON_A_PIN)) {
    startLevel();
  }
  if (pressed(BUTTON_B_PIN)) {
    level = (level + 1) % levelCount();
    startLevel();
  }
  if (won || imu == NULL) {
    return;
  }

  sensors_event_t accel, gyro, temperature;
  imu->getEvent(&accel, &gyro, &temperature);
  // The chip's x points toward button A and its y toward the USB plug. On the screen,
  // right is toward button B and down is away from the plug, so both are turned round;
  // and the chip reports the push holding it up, which is opposite to the way a marble
  // would roll. The two flips cancel. If your marble rolls uphill, change these signs.
  rollMarble(accel.acceleration.x, accel.acceleration.y, STEP_MS / 1000.0);
  drawMarble();

  if (marbleIsOver('O')) {
    tone(SPEAKER_PIN, 150, 300);  // a low thud, and back to the start
    placeMarbleAtStart();
  } else if (marbleIsOver('G')) {
    won = true;
    tone(SPEAKER_PIN, 1760, 400);
    showStatus("Done in", (millis() - levelStartMs) / 1000.0);
  } else if (every(100, lastStatusMs)) {
    showStatus("Level", level + 1, (millis() - levelStartMs) / 1000.0);
  }
}

// Loads the current level, draws it, and puts the marble on its start square.
void startLevel() {
  loadMaze(levelLines(level));
  display.fillScreen(ST77XX_BLACK);
  drawMaze(display, 0, 0);
  placeMarbleAtStart();
  levelStartMs = millis();
  won = false;
}

// The line at the top: some words and a time in seconds, or a level number and a time.
void showStatus(const char *words, float seconds) {
  statusLine.fillScreen(ST77XX_BLACK);
  statusLine.setTextSize(2);
  statusLine.setCursor(4, 0);
  statusLine.print(words);
  statusLine.print(" ");
  statusLine.print(seconds, 1);
  statusLine.print(" s");
  display.drawRGBBitmap(0, 4, statusLine.getBuffer(), SCREEN, 16);
}

void showStatus(const char *words, int number, float seconds) {
  char text[24];
  snprintf(text, sizeof(text), "%s %d  ", words, number);
  showStatus(text, seconds);
}

// ---- Small helpers ----

// True once every periodMs milliseconds. lastMs remembers when it was last true.
bool every(uint32_t periodMs, uint32_t &lastMs) {
  uint32_t now = millis();
  if (now - lastMs < periodMs) {
    return false;
  }
  lastMs = now;
  return true;
}

// True once each time a button goes down, however long it is held.
bool pressed(int pin) {
  static bool wasDown[2];
  bool &was = wasDown[pin == BUTTON_A_PIN ? 0 : 1];
  bool down = digitalRead(pin) == LOW;
  bool justPressed = down && !was;
  was = down;
  return justPressed;
}

// An upload can reset the chip in the middle of reading the motion sensor, which leaves
// the sensor holding the data line low, and every later read would wait forever. Pulse the
// clock by hand until the sensor lets go, then send a stop. Wire takes the pins over after.
void unstickI2cBus() {
  pinMode(PIN_WIRE_SDA, INPUT_PULLUP);
  pinMode(PIN_WIRE_SCL, OUTPUT_S0D1);  // open drain, like an I2C master
  digitalWrite(PIN_WIRE_SCL, HIGH);
  for (int i = 0; i < 9 && digitalRead(PIN_WIRE_SDA) == LOW; i++) {
    digitalWrite(PIN_WIRE_SCL, LOW);
    delayMicroseconds(5);
    digitalWrite(PIN_WIRE_SCL, HIGH);
    delayMicroseconds(5);
  }
  pinMode(PIN_WIRE_SDA, OUTPUT_S0D1);
  digitalWrite(PIN_WIRE_SDA, LOW);  // stop condition: data rises while the clock is high
  delayMicroseconds(5);
  digitalWrite(PIN_WIRE_SDA, HIGH);
}
