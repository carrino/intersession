// Day 4: the rover. The robot from day 3, for real.
//
// Needs the Adafruit nRF52 board package and the libraries listed in README.md, plus
// "STM32duino VL53L4CX" for the distance sensor.
//
// The CLUE rides on a two-wheeled rover, screen up. A motor board drives the wheels, a
// distance sensor on the nose looks for walls, and the CLUE's own gyro says how far the
// rover has turned. The solver is the same Solver.ino as day 3: it asks the same
// questions and gives the same commands, and this sketch makes them happen on the floor.
//
// This file is the start and stop of it: the checks at power-on, the two buttons, and the
// run. The rest is in five tabs:
//
//   Solver.ino    the robot's brain: bring yours over from day 3
//   Robot.ino     the day 3 commands, done with motors: forward, turn, is there a wall
//   Motors.ino    drives the two wheels through the motor board
//   Distance.ino  reads the distance sensor on the nose
//   Heading.ino   which way the rover is pointing, from the gyro
//
// At power-on leave the rover still while it measures its gyro. Then:
//   Button A  solve the maze. Press A again at any time to stop: it restarts the board.
//   Button B  turn the left wheel, then the right, to check the wiring.

#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <Adafruit_LSM6DS33.h>
#include <Adafruit_LSM6DS3TRC.h>
#include <Wire.h>
#include <vl53l4cx_class.h>

// CLUE pin numbers.
const int TFT_CS_PIN = 31, TFT_DC_PIN = 32, TFT_RESET_PIN = 33, TFT_BACKLIGHT_PIN = 34;
const int BUTTON_A_PIN = 5, BUTTON_B_PIN = 11;  // pressed = LOW
const int SPEAKER_PIN = 46;

// The maze on the floor. Squares are numbered from the top left, like day 3: x counts
// across from 0, y counts down from 0, and north is toward the top.
const int SQUARE_MM = 300;               // one square, from the middle of a wall to the middle of the next
const int START_X = 0, START_Y = 3;      // the square the rover is put down on, facing north
const int GOAL_X = 3, GOAL_Y = 0;        // the square it is looking for
const int MAX_ACROSS = 8, MAX_DOWN = 7;  // the biggest maze a solver has to remember
enum Side { NORTH, EAST, SOUTH, WEST };  // the four ways to face, clockwise

// A solver that has not found the goal after this many steps is going round in circles.
const int MAX_STEPS = 999;

Adafruit_ST7789 display(&SPI1, TFT_CS_PIN, TFT_DC_PIN, TFT_RESET_PIN);

bool motorsFound = false, distanceFound = false, headingFound = false;

void setup() {
  pinMode(BUTTON_A_PIN, INPUT_PULLUP);
  pinMode(BUTTON_B_PIN, INPUT_PULLUP);
  display.init(240, 240);
  display.setRotation(1);
  pinMode(TFT_BACKLIGHT_PIN, OUTPUT);
  digitalWrite(TFT_BACKLIGHT_PIN, HIGH);
  display.fillScreen(ST77XX_BLACK);
  display.setTextSize(2);
  showLine(0, "Rover: hold still", ST77XX_WHITE);

  unstickI2cBus();
  Wire.begin();
  motorsFound = startMotors();
  distanceFound = startDistance();
  headingFound = startHeading();
  placeRobotAtStart();
  showLine(0, "Rover", ST77XX_WHITE);
  showFound(1, "Motors", motorsFound);
  showFound(2, "Distance", distanceFound);
  showFound(3, "Gyro", headingFound);
  showLine(7, "A: solve the maze", ST77XX_WHITE);
  showLine(8, "B: test the wheels", ST77XX_WHITE);
}

void loop() {
  static uint32_t lastShownMs = 0;
  updateHeading();
  if (millis() - lastShownMs >= 200) {
    lastShownMs = millis();
    showReadings();
  }
  if (digitalRead(BUTTON_A_PIN) == LOW && motorsFound && distanceFound && headingFound) {
    solveTheMaze();
  }
  if (digitalRead(BUTTON_B_PIN) == LOW && motorsFound) {
    testWheels();
  }
  delay(5);
}

// One run: from the start square until the solver finds the goal or runs out of steps.
void solveTheMaze() {
  showLine(5, "Hands off!", ST77XX_YELLOW);
  tone(SPEAKER_PIN, 880, 200);
  while (digitalRead(BUTTON_A_PIN) == LOW) {  // or letting go of A would count as "stop"
    delay(5);
  }
  delay(1000);
  placeRobotAtStart();
  solverStart();
  while (!atGoal() && stepsTaken() < MAX_STEPS) {
    solverStep();
    showReadings();
  }
  drive(0, 0);
  tone(SPEAKER_PIN, atGoal() ? 1760 : 150, 400);
  showLine(5, atGoal() ? "Goal!" : "Gave up", atGoal() ? ST77XX_GREEN : ST77XX_RED);
}

// The emergency stop. The robot calls this many times a second while it moves. If
// button A is down it stops the wheels and restarts the board, which works whatever the
// solver was in the middle of.
void stopIfAsked() {
  if (digitalRead(BUTTON_A_PIN) == LOW) {
    stopWheels();
    NVIC_SystemReset();
  }
}

// Turns the left wheel forward for a second, then the right. Prop the rover up first.
void testWheels() {
  drive(0.5, 0);
  delay(1000);
  drive(0, 0.5);
  delay(1000);
  drive(0, 0);
}

// The line of live numbers: what the sensor sees, which way the rover points, how many
// steps it has taken and the square it believes it is on.
void showReadings() {
  char text[21];
  int mm = distanceAhead();
  int compass = (((int)heading() % 360) + 360) % 360;  // 0 to 359, however many times round
  if (mm < 0) {
    snprintf(text, sizeof(text), "---- mm  %4d deg", compass);
  } else {
    snprintf(text, sizeof(text), "%4d mm  %4d deg", mm, compass);
  }
  showLine(4, text, ST77XX_YELLOW);
  snprintf(text, sizeof(text), "%d steps  at %d,%d", stepsTaken(), squareX(), squareY());
  showLine(6, text, ST77XX_YELLOW);
}

// Writes one line of text on the screen, over whatever was on that line before.
void showLine(int line, const char *text, uint16_t color) {
  char padded[21];
  snprintf(padded, sizeof(padded), "%-20s", text);  // spaces to the end wipe the old text
  display.setTextColor(color, ST77XX_BLACK);
  display.setCursor(0, 4 + line * 24);
  display.print(padded);
}

// "Motors: found" in green, or "Motors: MISSING" in red.
void showFound(int line, const char *what, bool found) {
  char text[21];
  snprintf(text, sizeof(text), "%s: %s", what, found ? "found" : "MISSING");
  showLine(line, text, found ? ST77XX_GREEN : ST77XX_RED);
}

// True if something on the I2C wires answers at that address.
bool answersAt(int address) {
  Wire.beginTransmission(address);
  return Wire.endTransmission() == 0;
}

// An upload can reset the chip in the middle of reading a sensor, which leaves the sensor
// holding the data line low, and every later read would wait forever. Pulse the clock by
// hand until the sensor lets go, then send a stop. Wire takes the pins over after.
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
