// Motors.ino: runs two DC motors from Adafruit's DC & Stepper Motor Bonnet.
//
// What it adds: checkMotors() starts the bonnet when it is plugged into the STEMMA QT port,
// motorsReady() says whether it is there, and runMotor(1 or 2, direction) turns M1 or M2
// forward (1) or backward (-1), or stops it (0).
//
// Why: the bonnet has no pin per motor. One chip on it, a PCA9685, makes 16 on/off signals
// and is told what each should do over I2C; three of them go to each motor's driver: two
// choose the direction and one, switched on and off 1500 times a second, sets the power.
// The registers here are from the PCA9685's datasheet, and the signal numbers are the
// bonnet's wiring, taken from Adafruit's Motor Shield V2 library.

const int MOTOR_BOARD = 0x60;
// The bonnet's chip also answers here, which a NeoDriver (0x60 as well) does not.
const int MOTOR_ALL_CALL = 0x70;
const int MOTOR_POWER = 2048;  // how much of the time the motor is on, out of 4096

// The PCA9685's signal numbers for each motor, M1 then M2.
const int POWER_SIGNAL[2] = {8, 13};
const int FORWARD_SIGNAL[2] = {10, 11};
const int BACKWARD_SIGNAL[2] = {9, 12};

// PCA9685 registers. Each signal has four, starting at FIRST_SIGNAL + 4 * its number: the
// count (0 to 4095) it turns on at, then the count it turns off at, low byte first.
const int MODE1 = 0x00, PRESCALE = 0xFE, FIRST_SIGNAL = 0x06;
const int ASLEEP = 0x10, NEXT_REGISTER = 0x20, ALL_CALL = 0x01;  // bits of MODE1
const int ALWAYS_ON = 4096;                                      // an "on" count that means never off

bool motorsStarted = false;
int motorDirection[2] = {0, 0};

bool motorsReady() {
  return motorsStarted;
}

// Twice a second: start the bonnet when it appears, and notice when it has gone. A bonnet
// whose power blinked, as it does while its plug is being pushed in, wakes up asleep with
// its settings forgotten but still answers, so one that is not as startMotors() left it is
// started again.
void checkMotors() {
  bool there = answers(MOTOR_BOARD) && answers(MOTOR_ALL_CALL);
  if (there && !(motorsStarted && motorsAwake())) {
    startMotors();
    note(motorsStarted ? "Motor bonnet had lost its settings: started again" : "Motor bonnet ready: A runs M1, B runs M2");
  }
  motorsStarted = there;
}

// True while the chip is awake and taking a signal's registers in one message.
bool motorsAwake() {
  return (readMotorRegister(MODE1) & (ASLEEP | NEXT_REGISTER)) == NEXT_REGISTER;
}

// Turns one motor, 1 or 2, at MOTOR_POWER: direction 1 is forward and -1 backward. 0 lets
// it coast to a stop.
void runMotor(int motor, int direction) {
  int m = motor - 1;
  if (direction == motorDirection[m]) {
    return;  // already doing that; no need to say it again 30 times a second
  }
  motorDirection[m] = direction;
  setSignal(FORWARD_SIGNAL[m], direction > 0 ? ALWAYS_ON : 0, 0);
  setSignal(BACKWARD_SIGNAL[m], direction < 0 ? ALWAYS_ON : 0, 0);
  setSignal(POWER_SIGNAL[m], 0, direction != 0 ? MOTOR_POWER : 0);
}

// The chip wakes up asleep. Its speed can only be set while it sleeps, and the bonnet may
// have kept running a motor through a reset of the CLUE, so both are stopped here.
void startMotors() {
  writeMotorRegister(MODE1, ASLEEP | ALL_CALL);
  writeMotorRegister(PRESCALE, 3);  // 25 MHz / 4096 counts / (3 + 1) = 1500 cycles a second
  writeMotorRegister(MODE1, ALL_CALL);
  delay(5);  // its clock takes a moment to start
  // NEXT_REGISTER lets setSignal() write a signal's four registers in one message.
  writeMotorRegister(MODE1, NEXT_REGISTER | ALL_CALL);
  for (int motor = 1; motor <= 2; motor++) {
    motorDirection[motor - 1] = 1;  // whatever it was doing, so that runMotor() does stop it
    runMotor(motor, 0);
  }
}

// Signal number `signal` goes on at count `on` and off at count `off` of every cycle.
void setSignal(int signal, int on, int off) {
  Wire.beginTransmission(MOTOR_BOARD);
  Wire.write(FIRST_SIGNAL + 4 * signal);
  Wire.write(on & 0xFF);
  Wire.write(on >> 8);
  Wire.write(off & 0xFF);
  Wire.write(off >> 8);
  Wire.endTransmission();
}

void writeMotorRegister(int reg, int value) {
  Wire.beginTransmission(MOTOR_BOARD);
  Wire.write(reg);
  Wire.write(value);
  Wire.endTransmission();
}

int readMotorRegister(int reg) {
  Wire.beginTransmission(MOTOR_BOARD);
  Wire.write(reg);
  Wire.endTransmission();
  Wire.requestFrom(MOTOR_BOARD, 1);
  return Wire.read();  // -1, every bit set, if it did not answer
}
