// Day 4: the rover. For now this is a bench check: does the CLUE reach the motor board
// and the distance sensor, and does each wheel turn?
//
// Needs the Adafruit nRF52 board package and the libraries listed in README.md, plus
// "STM32duino VL53L4CX" for the distance sensor.
//
// Prop the rover up so its wheels are off the table. The screen says whether each board
// answered, and shows the distance the sensor reads. Button A turns the left wheel
// forward for a second, button B the right wheel. A wheel that turns backward, or the
// wrong wheel turning, is fixed in Motors.ino, not with a screwdriver.
//
// The rest is in two tabs:
//
//   Motors.ino    drives the two wheels through the motor board
//   Distance.ino  reads the distance sensor on the front

#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <Wire.h>
#include <vl53l4cx_class.h>

// CLUE pin numbers.
const int TFT_CS_PIN = 31, TFT_DC_PIN = 32, TFT_RESET_PIN = 33, TFT_BACKLIGHT_PIN = 34;
const int BUTTON_A_PIN = 5, BUTTON_B_PIN = 11;  // pressed = LOW

const float TEST_SPEED = 0.5;  // how hard a button drives its wheel: 1 is flat out
const int TEST_MS = 1000;      // and for how long

Adafruit_ST7789 display(&SPI1, TFT_CS_PIN, TFT_DC_PIN, TFT_RESET_PIN);

bool motorsFound = false, distanceFound = false;

void setup() {
  pinMode(BUTTON_A_PIN, INPUT_PULLUP);
  pinMode(BUTTON_B_PIN, INPUT_PULLUP);
  display.init(240, 240);
  display.setRotation(1);
  pinMode(TFT_BACKLIGHT_PIN, OUTPUT);
  digitalWrite(TFT_BACKLIGHT_PIN, HIGH);
  display.fillScreen(ST77XX_BLACK);
  display.setTextSize(2);

  Wire.begin();
  motorsFound = startMotors();
  distanceFound = startDistance();
  showLine(0, "Rover check", ST77XX_WHITE);
  showLine(2, motorsFound ? "Motors: found" : "Motors: MISSING", motorsFound ? ST77XX_GREEN : ST77XX_RED);
  showLine(3, distanceFound ? "Distance: found" : "Distance: MISSING", distanceFound ? ST77XX_GREEN : ST77XX_RED);
  showLine(7, "A: left wheel", ST77XX_WHITE);
  showLine(8, "B: right wheel", ST77XX_WHITE);
}

void loop() {
  if (distanceFound) {
    char text[20];
    int mm = distanceAhead();
    if (mm < 0) {
      snprintf(text, sizeof(text), "nothing in sight");
    } else {
      snprintf(text, sizeof(text), "%d mm", mm);
    }
    showLine(5, text, ST77XX_YELLOW);
  }
  if (motorsFound && digitalRead(BUTTON_A_PIN) == LOW) {
    drive(TEST_SPEED, 0);
    delay(TEST_MS);
    drive(0, 0);
  }
  if (motorsFound && digitalRead(BUTTON_B_PIN) == LOW) {
    drive(0, TEST_SPEED);
    delay(TEST_MS);
    drive(0, 0);
  }
  delay(100);
}

// Writes one line of text on the screen, over whatever was on that line before.
void showLine(int line, const char *text, uint16_t color) {
  char padded[21];
  snprintf(padded, sizeof(padded), "%-20s", text);  // spaces to the end wipe the old text
  display.setTextColor(color, ST77XX_BLACK);
  display.setCursor(0, 4 + line * 24);
  display.print(padded);
}

// True if something on the I2C wires answers at that address.
bool answersAt(int address) {
  Wire.beginTransmission(address);
  return Wire.endTransmission() == 0;
}
