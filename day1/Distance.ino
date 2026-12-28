// Distance.ino: the VL53L5CX, a distance sensor that sees an 8 by 8 square of distances.
//
// What it adds: checkDistance() starts the sensor when it is plugged into the STEMMA QT
// port, and readDistance() puts each new frame in readings.distance: 64 distances in
// millimeters, a row at a time from the top.
//
// Why: the sensor times a flash of infrared light out to whatever is in front of it and
// back, for each of 64 directions across a view 45 degrees wide and 45 tall. That makes it
// a small depth camera: enough to tell a wall from a gap, and how square the car is to it.
// It keeps no program of its own, so its 86 kB program is in the library and is sent to it
// every time it starts, which takes about five seconds.

const int DISTANCE_ADDRESS = 0x29;
// Frames a second. Each one is 1300 bytes, which at this bus speed takes 60 ms to read, and
// nothing else in loop() happens meanwhile: the motion chip's samples in that time are
// skipped. Five a second leaves the loop two thirds of its time.
const int DISTANCE_HZ = 5;
const uint32_t DISTANCE_QUIET_MS = 2000;  // this long with no frame and it gets started again

Adafruit_VL53L5CX distanceSensor;
VL53L5CX_ResultsData distanceFrame;  // everything the sensor says about one frame
bool distanceAnswered = false;       // on the last check
bool distanceTried = false;          // started, or found not to be this sensor, since it was plugged in
bool distanceRunning = false;
uint32_t distanceFrameMs = 0;  // when the last frame came

// Twice a second: start the sensor once it has answered two checks running, so its plug is
// all the way in, and start it again if it goes quiet, which is what a blink in its power
// does to it. Unplugging it forgets it.
void checkDistance() {
  bool answering = answers(DISTANCE_ADDRESS);
  bool settled = answering && distanceAnswered;
  distanceAnswered = answering;
  if (!answering) {
    distanceRunning = false;
    distanceTried = false;
    return;
  }
  bool quiet = distanceRunning && millis() - distanceFrameMs > DISTANCE_QUIET_MS;
  if (settled && (!distanceTried || quiet)) {
    startDistance();
  }
}

// Sends the sensor its program and sets it going. The loop stops for those five seconds, so
// the motors are stopped first and the stall check is told to wait. Other distance sensors
// answer at the same address; begin() can tell, and then this one is left alone.
void startDistance() {
  note("Starting the 8x8 distance sensor: about five seconds");
  sendLog();  // now, so the page hears before the loop stops
  flushPublished();
  if (motorsReady()) {
    runMotor(1, 0);
    runMotor(2, 0);
  }
  pauseStallCheck();
  distanceRunning = distanceSensor.begin(DISTANCE_ADDRESS, &Wire, I2C_HZ) &&
                    distanceSensor.setResolution(VL53L5CX_RESOLUTION_8X8) &&
                    distanceSensor.setRangingFrequency(DISTANCE_HZ) && distanceSensor.startRanging();
  resumeStallCheck();
  distanceTried = true;
  distanceFrameMs = millis();
  note(distanceRunning ? "8x8 distance sensor running" : "The sensor at 0x29 is not an 8x8 VL53L5CX, or did not start");
}

// Takes a frame if the sensor has a new one. A zone with nothing in range, or with a
// reading the sensor does not trust, is 0.
void readDistance() {
  if (!distanceRunning || !distanceSensor.isDataReady() || !distanceSensor.getRangingData(&distanceFrame)) {
    return;
  }
  distanceFrameMs = millis();
  for (int row = 0; row < 8; row++) {
    for (int column = 0; column < 8; column++) {
      // The sensor numbers its zones its own way. This is the order Adafruit's examples
      // print them in; which way is up depends on how the board is mounted.
      int zone = (7 - row) + 8 * (7 - column);
      int status = distanceFrame.target_status[zone];
      bool trusted = status == 5 || status == 9;  // the sensor's two codes for a good reading
      readings.distance[row * 8 + column] = trusted ? max((int)distanceFrame.distance_mm[zone], 1) : 0;
    }
  }
  publish(distanceChar);
}
