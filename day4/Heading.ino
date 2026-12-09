// Heading.ino: which way is the rover pointing?
//
// What it adds: heading() gives how far the rover has turned since zeroHeading(), in
// degrees. Turning right counts up and turning left counts down, and it does not wrap
// round: two full turns to the right is 720.
//
// Why the gyro: the gyro measures how fast the board is turning, in degrees a second.
// Add up "how fast" times "for how long", a couple of hundred times a second, and you
// have how far. The compass would be the easy way, but the motors have magnets in them.
// The catch is that a gyro sitting dead still does not read exactly zero, and adding up a
// small error for a minute makes a big one. So startHeading() measures what "still" reads
// and updateHeading() takes that off every reading.

const float STILL_ENOUGH = 0.05;  // radians a second: more wobble than this is not "still"
const int STILL_SAMPLES = 200;    // readings averaged to find what "still" reads, 5 ms apart

// CLUE boards ship with one of two nearly identical motion chips.
Adafruit_LSM6DS33 lsm6ds33;
Adafruit_LSM6DS3TRC lsm6ds3trc;
Adafruit_LSM6DS *gyroChip = NULL;

float turnedDegrees = 0;     // the heading
float stillReads = 0;        // what the gyro reads when the rover is not turning, in radians a second
uint32_t lastUpdateUs = 0;   // when the heading was last added to

// Finds the motion chip and measures what it reads while still. It keeps measuring until
// the rover has been left alone for a second. False if there is no chip.
bool startHeading() {
  if (lsm6ds33.begin_I2C()) {
    gyroChip = &lsm6ds33;
  } else if (lsm6ds3trc.begin_I2C()) {
    gyroChip = &lsm6ds3trc;
  } else {
    return false;
  }
  gyroChip->setGyroRange(LSM6DS_GYRO_RANGE_500_DPS);
  gyroChip->setGyroDataRate(LSM6DS_RATE_208_HZ);

  bool still = false;
  while (!still) {
    float sum = 0, lowest = 1000, highest = -1000;
    for (int i = 0; i < STILL_SAMPLES; i++) {
      float rate = turnRate();
      sum += rate;
      lowest = min(lowest, rate);
      highest = max(highest, rate);
      delay(5);
    }
    stillReads = sum / STILL_SAMPLES;
    still = highest - lowest < STILL_ENOUGH;
  }
  zeroHeading();
  return true;
}

// Calls the way the rover points now "zero".
void zeroHeading() {
  turnedDegrees = 0;
  lastUpdateUs = micros();
}

// Adds the turning since the last call to the heading. Call it often: every few
// milliseconds while the rover moves.
void updateHeading() {
  if (gyroChip == NULL) {
    return;
  }
  uint32_t nowUs = micros();
  float seconds = (nowUs - lastUpdateUs) / 1000000.0f;
  lastUpdateUs = nowUs;
  turnedDegrees += degrees(turnRate() - stillReads) * seconds;
}

float heading() {
  return turnedDegrees;
}

// How fast the rover is turning right now, in radians a second, to the right. With the
// CLUE screen up, the chip's z axis points down through the board, and turning about it
// is what the rover does when it turns right.
float turnRate() {
  sensors_event_t accel, gyro, temperature;
  gyroChip->getEvent(&accel, &gyro, &temperature);
  return gyro.gyro.z;
}
