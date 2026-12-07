// Distance.ino: how far away is whatever is in front of the rover?
//
// What it adds: distanceAhead() gives the distance to the nearest thing the sensor on the
// front can see, in millimetres.
//
// Why a library: the sensor (a VL53L4CX) sends out flashes of invisible laser light and
// times how long they take to come back. Light covers a millimetre in three trillionths
// of a second, so the timing and the arithmetic to make sense of it take pages of code.
// The maker of the chip wrote that code, and this tab only asks it for the answer.

const int DISTANCE_SENSOR = 0x29;  // the sensor's address on the I2C wires
const int NOTHING_IN_SIGHT = -1;   // what distanceAhead() gives when no light comes back

VL53L4CX distanceSensor(&Wire, -1);  // -1: its off switch is not wired to the CLUE
int latestMm = NOTHING_IN_SIGHT;

// Starts the sensor measuring over and over. False if it does not answer.
bool startDistance() {
  if (!answersAt(DISTANCE_SENSOR)) {
    return false;
  }
  distanceSensor.begin();
  if (distanceSensor.InitSensor(DISTANCE_SENSOR * 2) != 0) {  // the library counts addresses in twos
    return false;
  }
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
  distanceSensor.VL53L4CX_ClearInterruptAndStartMeasurement();
  return latestMm;
}
