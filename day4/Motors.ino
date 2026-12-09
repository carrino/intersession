// Motors.ino: drives the rover's two wheels.
//
// What it adds: drive(left, right) sets how hard each wheel pushes, from -1 (flat out
// backward) through 0 (coasting) to 1 (flat out forward). stopWheels() puts the brakes on.
//
// Why it takes two chips: the CLUE cannot power a motor, and has no spare pins anyway.
// The motor board has a chip the CLUE talks to over the same two wires as the sensors (a
// PCA9685), which makes sixteen on/off signals. Six of them work a second chip (a TB6612)
// that switches the battery onto the motors. Each motor gets three signals: two that pick
// its direction, and one that flicks on and off 1600 times a second. The longer that one
// stays on in each flick, the harder the motor pushes. That is called PWM.

const int MOTOR_BOARD = 0x60;  // the motor board's address on the I2C wires

// Which of the sixteen signals does what. The left wheel is wired to the board's M1
// terminals and the right wheel to M2. If a wheel turns backward, swap its two IN numbers.
// If the wrong wheel turns, swap the two lines.
const int LEFT_PWM = 8, LEFT_IN1 = 10, LEFT_IN2 = 9;
const int RIGHT_PWM = 13, RIGHT_IN1 = 11, RIGHT_IN2 = 12;

// The PWM chip's registers: the numbered places in it that a value can be written to.
const int MODE_REGISTER = 0x00, SPEED_REGISTER = 0xFE, FIRST_SIGNAL_REGISTER = 0x06;
const int FULL = 4096;  // a signal's on-time is set in 4096ths; this means on all the time

int signalNow[16];  // what each signal was last set to, so nothing is sent twice

// Wakes the motor board with both wheels stopped. False if it does not answer.
bool startMotors() {
  if (!answersAt(MOTOR_BOARD)) {
    return false;
  }
  writeRegister(MODE_REGISTER, 0x10);   // asleep: the flick rate can only be set while it sleeps
  writeRegister(SPEED_REGISTER, 3);     // about 1600 flicks a second
  writeRegister(MODE_REGISTER, 0x00);   // awake
  delay(5);
  writeRegister(MODE_REGISTER, 0xA0);   // restart, and take several values in one message
  for (int signal = 0; signal < 16; signal++) {
    signalNow[signal] = -1;             // not known yet, so the first setting is always sent
  }
  drive(0, 0);
  return true;
}

// Sets how hard each wheel pushes, from -1 (backward) to 1 (forward). 0 lets it coast.
void drive(float left, float right) {
  driveWheel(LEFT_PWM, LEFT_IN1, LEFT_IN2, left);
  driveWheel(RIGHT_PWM, RIGHT_IN1, RIGHT_IN2, right);
}

// Stops both wheels quickly. Switching both of a motor's direction signals on joins its
// two wires together, and a spinning motor with its wires joined fights its own motion.
void stopWheels() {
  const int ALL[] = {LEFT_IN1, LEFT_IN2, LEFT_PWM, RIGHT_IN1, RIGHT_IN2, RIGHT_PWM};
  for (int signal : ALL) {
    setSignal(signal, FULL);
  }
}

// One wheel: the direction signal for the way we want to go, then how hard.
void driveWheel(int pwm, int in1, int in2, float push) {
  push = constrain(push, -1.0f, 1.0f);
  setSignal(in1, push > 0 ? FULL : 0);
  setSignal(in2, push < 0 ? FULL : 0);
  setSignal(pwm, fabsf(push) * FULL);
}

// Sets how much of each flick one signal stays on for: 0 is never, FULL is always.
// Each signal has four registers: when in the flick to turn on, then when to turn off.
void setSignal(int signal, int onTime) {
  if (signalNow[signal] == onTime) {
    return;
  }
  signalNow[signal] = onTime;
  Wire.beginTransmission(MOTOR_BOARD);
  Wire.write(FIRST_SIGNAL_REGISTER + 4 * signal);
  if (onTime >= FULL) {
    Wire.write(0x00);  // on from the start,
    Wire.write(0x10);  // and this bit says "all the time"
    Wire.write(0x00);
    Wire.write(0x00);
  } else {
    Wire.write(0x00);  // on from the start,
    Wire.write(0x00);
    Wire.write(onTime & 0xFF);  // off after onTime 4096ths: the low 8 bits, then the rest
    Wire.write(onTime >> 8);
  }
  Wire.endTransmission();
}

void writeRegister(int reg, int value) {
  Wire.beginTransmission(MOTOR_BOARD);
  Wire.write(reg);
  Wire.write(value);
  Wire.endTransmission();
}
