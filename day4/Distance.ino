// Distance.ino: how far away is whatever is in front of the rover?
//
// What it adds: distanceAhead() gives the distance to the nearest thing the sensor on the
// nose can see, in millimetres. freshDistance() does the same but waits for a measurement
// made after it was asked, for when the rover has just moved.
//
// Why a library: the sensor (a VL53L4CX) sends out flashes of invisible laser light and
// times how long they take to come back. Light covers a millimetre in three trillionths
// of a second, so the timing and the arithmetic to make sense of it take pages of code.
// The maker of the chip wrote that code, and this tab only asks it for the answer.

const int DISTANCE_SENSOR = 0x29;  // the sensor's address on the I2C wires
const int NOTHING_IN_SIGHT = -1;   // what distanceAhead() gives when no light comes back

VL53L4CX distanceSensor(&Wire, -1);  // -1: its off switch is not wired to the CLUE
const int FRESH_LIMIT_MS = 300;    // the longest freshDistance() waits for the sensor

int latestMm = NOTHING_IN_SIGHT;
int measurements = 0;              // how many the sensor has finished since it started

// Starts the sensor measuring over and over. False if it does not answer.
bool startDistance() {
  if (!answersAt(DISTANCE_SENSOR)) {
    return false;
  }
  distanceSensor.begin();
  if (distanceSensor.InitSensor(DISTANCE_SENSOR * 2) != 0) {  // the library counts addresses in twos
    return false;
  }
  // The sensor sees through a grid of 16 by 16 tiny detectors, a cone about 18 degrees
  // wide. In a corridor that cone catches the side walls a metre off and takes them for a
  // wall ahead. Using only the middle 6 by 6 narrows it to about a third.
  VL53L4CX_UserRoi_t middle = {5, 10, 10, 5};  // left, top, right, bottom, each counted 0 to 15
  distanceSensor.VL53L4CX_SetUserROI(&middle);
  return distanceSensor.VL53L4CX_StartMeasurement() == 0;
}

// The distance to the nearest thing in front, in millimetres, or NOTHING_IN_SIGHT. The
// sensor finishes a measurement about thirty times a second; in between this gives the
// last one again.
int distanceAhead() {
  uint8_t ready = 0;
  if (distanceSensor.VL53L4CX_GetMeasurementDataReady(&ready) != 0 || !ready) {
    return latestMm;
  }
  VL53L4CX_MultiRangingData_t found;
  if (distanceSensor.VL53L4CX_GetMultiRangingData(&found) == 0) {
    // It can see up to four things at once, one behind another. Keep the nearest good one.
    latestMm = NOTHING_IN_SIGHT;
    for (int i = 0; i < found.NumberOfObjectsFound; i++) {
      int mm = found.RangeData[i].RangeMilliMeter;
      if (found.RangeData[i].RangeStatus == 0 && (latestMm == NOTHING_IN_SIGHT || mm < latestMm)) {
        latestMm = mm;
      }
    }
  }
  measurements++;
  distanceSensor.VL53L4CX_ClearInterruptAndStartMeasurement();
  return latestMm;
}

// The distance from a measurement that began after this was called. The one the sensor
// is in the middle of may have begun while the rover was still moving, so this waits for
// the one after it.
int freshDistance() {
  distanceAhead();
  int enough = measurements + 2;
  uint32_t began = millis();
  while (measurements < enough && millis() - began < FRESH_LIMIT_MS) {
    delay(2);
    distanceAhead();
  }
  return latestMm;
}
