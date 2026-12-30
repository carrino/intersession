// Motors.ino: the motor bonnet, a board that runs motors from numbers sent over I2C.
//
// What it adds: startMotors() wakes the bonnet's chip and points motor M1 forward, and
// runMotor() is the one message that runs M1 or stops it.
//
// Why: the bonnet has no pin per motor. One chip on it, a PCA9685, makes 16 on/off signals
// and is told what each should do over I2C. Three of them go to M1's driver: two choose
// the direction and one, switched on and off 1500 times a second, sets the power. The
// direction is set once at the start, so running the motor is a single short message.
// Day 1's Motors.ino is the fuller version: both motors, both directions, and a bonnet
// that can be plugged in at any time.

const int MOTOR_BOARD = 0x60;
const int MOTOR_POWER = 2048;  // how much of each cycle the motor is on, out of 4096

// The PCA9685's signal numbers for motor M1, from the bonnet's wiring.
const int POWER_SIGNAL = 8, BACKWARD_SIGNAL = 9, FORWARD_SIGNAL = 10;

// PCA9685 registers. Each signal has four, starting at FIRST_SIGNAL + 4 * its number: the
// count (0 to 4095) it turns on at, then the count it turns off at, low byte first.
const int MODE1 = 0x00, PRESCALE = 0xFE, FIRST_SIGNAL = 0x06;
const int ASLEEP = 0x10, NEXT_REGISTER = 0x20, ALL_CALL = 0x01;  // bits of MODE1
const int ALWAYS_ON = 4096;                                      // an "on" count that means never off

// Wakes the chip, sets how fast it switches and points M1 forward with no power, then says
// whether the bonnet answered. The chip wakes up asleep and forgets all of this whenever
// its power blinks, so the bonnet has to be plugged in before the CLUE starts.
bool startMotors() {
  writeMotorRegister(MODE1, ASLEEP | ALL_CALL);
  writeMotorRegister(PRESCALE, 3);  // 25 MHz / 4096 counts / (3 + 1) = 1500 cycles a second
  writeMotorRegister(MODE1, ALL_CALL);
  delay(5);  // its clock takes a moment to start
  // NEXT_REGISTER lets setSignal() write a signal's four registers in one message.
  writeMotorRegister(MODE1, NEXT_REGISTER | ALL_CALL);
  setSignal(FORWARD_SIGNAL, ALWAYS_ON, 0);
  setSignal(BACKWARD_SIGNAL, 0, 0);
  return runMotor(false);
}

// The message to look at, six bytes long: the bonnet's address, the number of the power
// signal's first register (0x26), the count the signal goes on at (0, as two bytes) and
// the count it goes off at (two bytes, low one first). Off at 2048 of 4096 is half power
// and off at 0 is stopped. Says whether the bonnet answered.
bool runMotor(bool running) {
  return setSignal(POWER_SIGNAL, 0, running ? MOTOR_POWER : 0);
}

// Signal number `signal` goes on at count `on` and off at count `off` of every cycle.
bool setSignal(int signal, int on, int off) {
  Wire.beginTransmission(MOTOR_BOARD);
  Wire.write(FIRST_SIGNAL + 4 * signal);
  Wire.write(on & 0xFF);
  Wire.write(on >> 8);
  Wire.write(off & 0xFF);
  Wire.write(off >> 8);
  return Wire.endTransmission() == 0;
}

void writeMotorRegister(int reg, int value) {
  Wire.beginTransmission(MOTOR_BOARD);
  Wire.write(reg);
  Wire.write(value);
  Wire.endTransmission();
}
