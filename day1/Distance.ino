// Distance.ino: the VL53L5CX, a distance sensor that sees an 8 by 8 square of distances.
//
// What it adds: checkDistance() starts the sensor when it is plugged into the STEMMA QT
// port, and readDistance() puts each new frame in readings.distance: 64 distances in
// millimeters, a row at a time from the top, and when the frame came. The frame before
// moves to readings.distanceBefore.
//
// Why: the sensor times a flash of infrared light out to whatever is in front of it and
// back, for each of 64 directions across a view 45 degrees wide and 45 tall. That makes it
// a small depth camera: enough to tell a wall from a gap, and how square the car is to it.
// It keeps no program of its own, so its 86 kB program is in the library and is sent to it
// every time it starts, which takes about five seconds.

const int DISTANCE_ADDRESS = 0x29;
// Frames a second: 15 is the most the sensor makes of all 64 zones. Each one takes 13 ms to
// read at this bus speed, and nothing else in loop() happens meanwhile: the motion chip's
// samples in that time are skipped. Fifteen a second leaves the loop four fifths of its time.
const int DISTANCE_HZ = 15;
// A frame's bytes: 52 of labels, then for each of the 64 zones a byte for how many surfaces
// it saw, two for the distance and one for the status, each list behind a 4-byte label.
const int DISTANCE_FRAME_BYTES = 52 + 68 + 132 + 68;
const uint32_t DISTANCE_QUIET_MS = 2000;  // this long with no frame and it gets started again

Adafruit_VL53L5CX distanceSensor;
VL53L5CX_ResultsData distanceFrame;  // one frame, as the library unpacks it
bool distanceAnswered = false;       // on the last check
bool distanceTried = false;          // started, or found not to be this sensor, since it was plugged in
bool distanceRunning = false;
uint32_t distanceFrameMs = 0;  // when the last frame came, or the sensor was started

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
                    distanceSensor.setRangingFrequency(DISTANCE_HZ) && startShortFrames();
  resumeStallCheck();
  distanceTried = true;
  distanceFrameMs = millis();
  note(distanceRunning ? "8x8 distance sensor running" : "The sensor at 0x29 is not an 8x8 VL53L5CX, or did not start");
}

// Sets the sensor measuring, sending short frames. The library's own startRanging() has it
// send all nine things it knows about each zone, 1444 bytes a frame, and the only way to
// choose is to edit the library. So this does what startRanging() does, with the sensor's
// commands copied from it, and picks three of the nine: surfaces seen, distance and status.
// The library still reads the frames and unpacks them.
bool startShortFrames() {
  VL53L5CX_Configuration *sensor = distanceSensor.getConfig();
  // Everything a frame can hold, in the sensor's order, then a bit for each part wanted:
  // the three labels every frame has, and numbers 5, 8 and 10 of the list.
  uint32_t parts[] = {VL53L5CX_START_BH, VL53L5CX_METADATA_BH, VL53L5CX_COMMONDATA_BH,
                      VL53L5CX_AMBIENT_RATE_BH, VL53L5CX_SPAD_COUNT_BH, VL53L5CX_NB_TARGET_DETECTED_BH,
                      VL53L5CX_SIGNAL_RATE_BH, VL53L5CX_RANGE_SIGMA_MM_BH, VL53L5CX_DISTANCE_BH,
                      VL53L5CX_REFLECTANCE_BH, VL53L5CX_TARGET_STATUS_BH, VL53L5CX_MOTION_DETECT_BH};
  uint32_t wanted[] = {0b111 | bit(5) | bit(8) | bit(10), 0, 0, 0xC0000000};
  uint32_t frame[] = {DISTANCE_FRAME_BYTES, 13};  // how long a frame is, and one more than the list is
  uint8_t start[] = {0x00, 0x03, 0x00, 0x00};
  uint8_t failed = vl53l5cx_dci_write_data(sensor, (uint8_t *)parts, VL53L5CX_DCI_OUTPUT_LIST, sizeof(parts));
  failed |= vl53l5cx_dci_write_data(sensor, (uint8_t *)frame, VL53L5CX_DCI_OUTPUT_CONFIG, sizeof(frame));
  failed |= vl53l5cx_dci_write_data(sensor, (uint8_t *)wanted, VL53L5CX_DCI_OUTPUT_ENABLES, sizeof(wanted));
  failed |= WrByte(&sensor->platform, 0x7fff, 0x00);
  failed |= WrByte(&sensor->platform, 0x09, 0x05);
  failed |= WrByte(&sensor->platform, 0x7fff, 0x02);
  failed |= WrMulti(&sensor->platform, VL53L5CX_UI_CMD_END - 3, start, sizeof(start));
  // The sensor answers 3 once it is measuring. It gets two seconds.
  uint8_t answer[4] = {0};
  for (int tries = 0; tries < 200 && answer[1] != 3; tries++) {
    failed |= RdMulti(&sensor->platform, VL53L5CX_UI_CMD_STATUS, answer, sizeof(answer));
    delay(10);
  }
  // Then it is asked how long its frames are, to be sure it took the list.
  uint8_t report[12] = {0};
  failed |= vl53l5cx_dci_read_data(sensor, report, 0x5440, sizeof(report));
  sensor->data_read_size = DISTANCE_FRAME_BYTES;  // how much the library reads for each frame
  sensor->streamcount = 255;                      // and its mark for no frame read yet
  return !failed && answer[1] == 3 && (report[8] | report[9] << 8) == DISTANCE_FRAME_BYTES;
}

// Takes a frame if the sensor has a new one, and says whether it did. A zone with nothing
// in range, or with a reading the sensor does not trust, is 0.
bool readDistance() {
  if (!distanceRunning || !distanceSensor.isDataReady()) {
    return false;
  }
  uint32_t readyMs = millis();  // before the read, which takes a while
  if (!distanceSensor.getRangingData(&distanceFrame)) {
    return false;
  }
  distanceFrameMs = readyMs;
  readings.distanceBefore = readings.distance;
  readings.distance.ms = readyMs;
  for (int row = 0; row < 8; row++) {
    for (int column = 0; column < 8; column++) {
      // The sensor numbers its zones its own way. This is the order Adafruit's examples
      // print them in; which way is up depends on how the board is mounted.
      int zone = (7 - row) + 8 * (7 - column);
      int status = distanceFrame.target_status[zone];
      bool trusted = status == 5 || status == 9;  // the sensor's two codes for a good reading
      readings.distance.mm[row * 8 + column] = trusted ? max((int)distanceFrame.distance_mm[zone], 1) : 0;
    }
  }
  publish(distanceChar);
  return true;
}
