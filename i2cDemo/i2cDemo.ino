// I2C demo: one I2C message for each button press, to look at on a scope.
//
// The day 1 sketch sends hundreds of messages a second down the I2C bus, so a scope shows
// a blur of them. This one keeps the bus silent until a button is pressed:
//
//   A  asks "is anyone at address 0x29?", which is the 8 by 8 distance sensor's address.
//      It is the shortest message there is: a start, the seven bits of the address, a bit
//      that says "I want to write", and a ninth bit left for a chip at that address to
//      pull the data line low, meaning "here". With nobody there the line stays high.
//   B  runs motor M1 for as long as it is held: one message to the motor bonnet when it is
//      pressed and one when it is let go. Each is the bonnet's address, which of its
//      settings to change, and the four bytes of the setting.
//
// The screen says what was sent and whether anyone answered. README.md has where to clip
// the scope on and what each message looks like.
//
// One tab sits next to this file, with a header saying what it adds and why. The Arduino
// IDE joins it to the end of this file, so the two are one program:
//
//   Motors.ino   the motor bonnet: waking it up, and the one message that runs M1 or stops it

#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <Wire.h>

// CLUE pin numbers.
const int TFT_CS_PIN = 31, TFT_DC_PIN = 32, TFT_RESET_PIN = 33, TFT_BACKLIGHT_PIN = 34;
const int BUTTON_A_PIN = 5, BUTTON_B_PIN = 11;  // pressed = LOW

const uint32_t I2C_HZ = 100000;     // bits a second: each one is 10 microseconds wide on the scope
const int DISTANCE_ADDRESS = 0x29;  // the 8 by 8 distance sensor's
const int BUTTON_CHECK_MS = 20;     // longer than a button's contacts bounce for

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
  Wire.begin();
  Wire.setClock(I2C_HZ);
  say("A: who is at 0x29?");
  say("B: hold to run M1");
  // The only messages no button asked for: a few to wake the bonnet, once.
  say(startMotors() ? "Motor bonnet ready" : "No motor bonnet");
}

void loop() {
  bool aDown = digitalRead(BUTTON_A_PIN) == LOW;
  bool bDown = digitalRead(BUTTON_B_PIN) == LOW;
  if (aDown && !aWasDown) {
    say(answers(DISTANCE_ADDRESS) ? "0x29 answered" : "0x29: nobody there");
  }
  if (bDown != bWasDown) {
    bool answered = runMotor(bDown);
    say(!answered ? "0x60: nobody there" : bDown ? "M1 on" : "M1 off");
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

// Adds a line to the screen and the serial monitor. A full screen starts again at the top.
void say(const char *line) {
  Serial.println(line);
  if (display.getCursorY() > display.height() - 16) {
    display.fillScreen(ST77XX_BLACK);
    display.setCursor(0, 0);
  }
  display.println(line);
}
