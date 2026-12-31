// I2C demo: one I2C message for each button press, to look at on a scope.
//
// The day 1 sketch sends hundreds of messages a second down the I2C bus, so a scope shows
// a blur of them. This one keeps the bus silent until a button is pressed, and needs
// nothing plugged in: it talks to the chips on the CLUE itself.
//
//   A  asks "is anyone at address 0x29?", which is the 8 by 8 distance sensor's address.
//      It is the shortest message there is: a start, the seven bits of the address, a bit
//      that says "I want to write", and a ninth bit left for a chip at that address to
//      pull the data line low, meaning "here". With nobody there the line stays high.
//   B  asks the CLUE's pressure sensor, at address 0x77, for its part number. The CLUE
//      sends the address and which register it wants, then the address again with "I want
//      to read", and the sensor answers with one byte: 0x58, as its datasheet says.
//
// The screen says what was sent and what came back. README.md has where to clip the scope
// on and what each message looks like.
//
// The small red LED on the back is lit at half brightness the whole time. That is not I2C:
// it is there to show that a pin which is only ever on or off dims an LED by being on for
// part of the time, here half, about 63,000 times a second.
//
// This sketch has no tabs: it is all in this file.

#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <Wire.h>

// CLUE pin numbers.
const int TFT_CS_PIN = 31, TFT_DC_PIN = 32, TFT_RESET_PIN = 33, TFT_BACKLIGHT_PIN = 34;
const int BUTTON_A_PIN = 5, BUTTON_B_PIN = 11;  // pressed = LOW
const int RED_LED_PIN = 17;

const uint32_t I2C_HZ = 100000;  // bits a second: each one is 10 microseconds wide on the scope
const int DISTANCE_ADDRESS = 0x29;  // the 8 by 8 distance sensor's: nobody, unless one is plugged in
const int PRESSURE_ADDRESS = 0x77;  // the BMP280 pressure sensor on the CLUE
const int PRESSURE_ID_REGISTER = 0xD0;  // holds its part number, 0x58: page 24 of its datasheet
const int BUTTON_CHECK_MS = 20;  // longer than a button's contacts bounce for
const int RED_LED_LEVEL = 128;  // of 255: the share of the time the red LED is on, so half

Adafruit_ST7789 display(&SPI1, TFT_CS_PIN, TFT_DC_PIN, TFT_RESET_PIN);
bool aWasDown = false, bWasDown = false;

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_A_PIN, INPUT_PULLUP);
  pinMode(BUTTON_B_PIN, INPUT_PULLUP);
  display.init(240, 240);
  display.setRotation(1);
  display.fillScreen(ST77XX_BLACK);
  pinMode(TFT_BACKLIGHT_PIN, OUTPUT);
  digitalWrite(TFT_BACKLIGHT_PIN, HIGH);
  display.setTextSize(2);
  analogWrite(RED_LED_PIN, RED_LED_LEVEL);  // the chip keeps switching it from here on
  Wire.begin();
  Wire.setClock(I2C_HZ);
  say("A: who is at 0x29?");
  say("B: ask 0x77 its ID");
}

void loop() {
  bool aDown = digitalRead(BUTTON_A_PIN) == LOW;
  bool bDown = digitalRead(BUTTON_B_PIN) == LOW;
  if (aDown && !aWasDown) {
    say(answers(DISTANCE_ADDRESS) ? "0x29 answered" : "0x29: nobody there");
  }
  if (bDown && !bWasDown) {
    int id = readRegister(PRESSURE_ADDRESS, PRESSURE_ID_REGISTER);
    char line[24];
    snprintf(line, sizeof(line), "0x77 says 0x%02X", id);
    say(id < 0 ? "0x77: nobody there" : line);
  }
  aWasDown = aDown;
  bWasDown = bDown;
  delay(BUTTON_CHECK_MS);
}

// Sends an address with nothing after it, and says whether a chip answered.
bool answers(int address) {
  Wire.beginTransmission(address);
  return Wire.endTransmission() == 0;
}

// Reads one register of the chip at an address: its number goes out, one byte comes back.
// -1 if the chip did not answer.
int readRegister(int address, int reg) {
  Wire.beginTransmission(address);
  Wire.write(reg);
  if (Wire.endTransmission(false) != 0) {  // false is no stop: the read follows straight on
    return -1;
  }
  Wire.requestFrom(address, 1);
  return Wire.read();
}

// Adds a line to the screen and the serial monitor. A full screen starts again at the top.
void say(const char *line) {
  Serial.println(line);
  if (display.getCursorY() > display.height() - 16) {
    display.fillScreen(ST77XX_BLACK);
    display.setCursor(0, 0);
  }
  display.println(line);
}
