// Go.ino: the page's Go buttons and its Stop.
//
// What it adds: checkGo() watches `go`, which the page's Go and Stop buttons set, and says
// whether yourCode() should be called. Each time `go` changes it stops both motors, so a
// sequence starts from rest and ends at rest, and tells the page. buttonStops() lets
// either of the board's buttons stop a sequence.
//
// Why: your code and the drive buttons cannot both have the motors, and code that has gone
// wrong must not be able to keep them. So the motors are yourCode()'s only while a Go
// button's sequence is on, and Stop does not ask yourCode() to stop: it is no longer
// called. A sequence carries on if the page goes away, because the car drives itself; a
// button on the board still stops it.

uint8_t goWas = 0;  // what `go` was on the last pass of loop()

// Every pass of loop(): true while a Go button's sequence is on.
bool checkGo() {
  uint8_t now = go;  // read once: the page can change it at any moment
  if (now != goWas) {
    goWas = now;
    if (motorsReady()) {
      runMotor(1, 0);
      runMotor(2, 0);
    }
    fresh.go = now != 0;
    readings.going = now;
    publish(goingChar);
    char message[16];
    snprintf(message, sizeof(message), "Go %d", now);
    note(now != 0 ? message : "Stopped");
  }
  return now != 0;
}

// Either of the board's buttons stops a sequence. True for as long as that press lasts,
// so that it does not go on to run a motor or beep as well.
bool buttonStops(uint8_t buttons) {
  static bool held = false;
  if (go != 0 && buttons != 0) {
    go = 0;
    held = true;
  } else if (buttons == 0) {
    held = false;
  }
  return held;
}
