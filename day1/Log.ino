// Log.ino: what the board has to say.
//
// What it adds: note() sends a line to the serial port and to the log characteristic,
// which both pages print. print() is note() with numbers put into the line, the way
// printf does it. warn() is note() for a problem: also on the screen in red, and flagged
// as an error on the page. halt() is for a problem there is no carrying on from.
//
// Why: once the board is off the cable there is no serial monitor, and the screen is
// small. This is the way to see what the board is thinking from the page. The lines wait
// in a short queue until a page is listening, so what the board said while starting up,
// such as why it rebooted, is the first thing a page hears when it connects. Lines that
// come faster than the radio takes them are dropped, and the page is told how many.

const int LOG_LINES = 8;  // how many lines can wait; older ones are dropped
const uint32_t LOG_LOST_MS = 1000;  // the page is told about dropped lines this often at most
char logQueue[LOG_LINES][sizeof(logLine)];
volatile int logSaid = 0;  // lines said so far
int logSent = 0;           // lines handed to the radio, or dropped, so far
int logLost = 0;           // lines dropped that a listening page has not been told about yet
uint32_t lastLogLostMs = 0;

void note(const char *message) {
  // Only if the serial port has room: a write to a port that is open but not being read
  // waits forever, and that would freeze whatever called this.
  if (Serial.availableForWrite() >= (int)strlen(message) + 2) {
    Serial.println(message);
  }
  strncpy(logQueue[logSaid % LOG_LINES], message, sizeof(logLine) - 1);
  logSaid++;
}

// note() with numbers in it: print("ahead %d mm in %.2f s", ahead, gap) puts ahead where
// the %d is and gap, to two decimal places, where the %.2f is. A line holds 63 characters.
void print(const char *format, ...) {
  char line[sizeof(logLine)];
  va_list values;
  va_start(values, format);
  vsnprintf(line, sizeof(line), format, values);
  va_end(values);
  note(line);
}

// Sends the next waiting line, once a page is listening and the line before has gone.
// When lines were dropped, a line saying how many goes first: once a second at most, so
// that under a flood the telling does not take the place of the lines themselves.
void sendLog() {
  int dropped = logSaid - logSent - LOG_LINES;  // written over before they could be sent
  if (dropped > 0) {
    logSent += dropped;
    logLost += dropped;
  }
  if (!logChar.notifyEnabled()) {
    logLost = 0;  // nobody was listening, so nobody missed them
    return;
  }
  if (find(logChar).changed) {
    return;
  }
  if (logLost > 0 && every(LOG_LOST_MS, lastLogLostMs)) {
    snprintf(logLine, sizeof(logLine), "(lines lost: %d, printed faster than the radio can send)", logLost);
    logLost = 0;
  } else if (logSent != logSaid) {
    memcpy(logLine, logQueue[logSent % LOG_LINES], sizeof(logLine));
    logSent++;
  } else {
    return;
  }
  publish(logChar);
}

// Sends the newest line straight to the radio. For the stall check, which runs while
// loop() is stuck and sendLog() is not being called.
void sendNewestLineNow() {
  memcpy(logLine, logQueue[(logSaid - 1) % LOG_LINES], sizeof(logLine));
  notify(find(logChar));
}

// Like note(), for a problem: also on the screen in red, and flagged as an error on the page.
void warn(const char *message) {
  display.setTextColor(ST77XX_RED);
  display.println(message);
  char line[sizeof(logLine)];
  snprintf(line, sizeof(line), "ERROR: %s", message);
  note(line);
}

void halt(const char *message) {
  warn(message);
  while (true) {
  }
}
