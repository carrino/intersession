# Day 1: every sensor, an orientation, and a web page

The CLUE's factory demo, plus an orientation fused from the motion sensors and every
reading sent over Bluetooth to `orientation.html`. Setting up and running it is in the
[main README](../README.md); this page is what is inside.

## The sketch's tabs

`day1.ino` is the whole picture: the pins, the list of readings, `setup()` and `loop()`.
Your own code goes in its `yourCode()`. While one of the Go buttons on `drive.html` is on,
`loop()` calls it after every motion sample, about 416 times a second, with the
orientation at the sample before, the orientation now and the seconds between the two,
and the motors are its to run. Slower readings do not change on every call: `fresh` says
which have, and the distance sensor's last two frames are kept, each with its time.
`fresh.go` is true on the first call after a Go button starts a sequence, which is when to
put your own numbers back to the start; the Go 3 example in `yourCode()` shows a sequence
of steps.
To see what your code is doing, `print("turned %d degrees", angle)` puts a line in the log
on either page. Print faster than the radio can send and the log says how many lines it lost.
Anything that takes more than one library call has its own tab, starting with a header
that says what it adds and why. Open the ones your project uses:

| Tab | What it is |
|---|---|
| `Orientation` | Which way the board is facing, from the gyro, accelerometer and compass |
| `Calibration` | This board's sensor offsets, kept in its flash |
| `MotionEvents` | Taps, double taps, falls and steps, spotted by the motion chip itself |
| `Sound` | The microphone's loudness and its spectrum |
| `Beat` | Finds the beat in music and flashes the back NeoPixel on it |
| `Touch` | The P0, P1 and P2 ring pads as touch pads |
| `Plugins` | Notices STEMMA QT boards being plugged in |
| `Motors` | Runs two motors from the motor bonnet, from the buttons or the page |
| `Distance` | The 8 by 8 distance sensor: 64 distances, a small depth camera |
| `Go` | The page's Go buttons and Stop: when `yourCode()` runs and has the motors |
| `Bluetooth` | How the readings get to the page |
| `Name` | A name for each board |
| `Storage` | Small files in the chip's flash, saved so a power cut cannot spoil them |
| `Screen` | The readings on the board's own screen |
| `Log` | What the board has to say: `note()`, `print()` and `warn()` |
| `Watchdog` | Gets the board going again by itself when the loop stops |

## Things to try once it is running

- **Turn the board.** The page's picture follows it, and the arrows for down and for
  magnetic north hold still.
- **Plug in a STEMMA QT board.** Within half a second the screen's `Plug-in:` line and the
  page's plug-ins row name it. Plug it in with the board off when you can: pushing the
  connector in while a sensor is being read can jam the I2C bus, and the board then spends
  two seconds noticing and rebooting itself. Reading the new sensor takes its own library.
- **Tap it, tap it twice, walk with it, drop it on a pillow.** The page counts taps,
  double taps, steps and falls and says how long ago the last one was. The motion chip
  spots these itself; it needs the LSM6DS3TR-C of the CLUE's 2025 revision, and the
  board's "Started with the ..." log line says which chip it has.
- **Touch the ring pads** P0, P1 and P2 on the bottom edge. The `Touch:` line and the
  page's touch row count higher while a finger is on one, or on anything conductive
  clipped to it.
- **Make a noise.** The mic row is the loudness in dBA, and the grid of dots under the
  table is the sound split into 13 bands from bass to treble.
- **Play dance music.** After a few seconds the NeoPixel on the back flashes on the beat,
  a new color each time, and the beat row shows the tempo. Music with soft or loose drums
  mostly leaves it dark, and a fast song may flash on every other beat.
- **Lift it.** The pressure row turns into feet above sea level, and a lift from the
  floor to over your head shows.
- **Pick a color** for the NeoPixel on the back with the page's Back LED box, and hold
  button B to light the white LEDs for the color sensor.
- **Build the car.** Follow Adafruit's
  [Assemble the chassis](https://learn.adafruit.com/tri-layer-mini-round-robot-chassis-kit/assemble-the-chassis)
  guide for the round three-layer chassis; it is hard to work out without it.
- **Plug in the motor bonnet,** with batteries on its power terminals. Button A then runs
  motor M1 and button B runs M2, and the page's Fwd, Left, Right and Back buttons, or the
  keyboard's arrow keys, drive both for as long as one is held. If a wheel turns the wrong
  way, swap its two wires.
- **Drive it from a phone.** `drive.html` is a second, smaller page for driving: a cross
  of hold-to-drive buttons, three Go buttons and a big Stop. A Go button starts that
  sequence in `yourCode()`, which gets the motors until it sets `go` to 0 or something
  stops it: Stop on the page, the space bar, or either button on the board. Stop does not
  ask your code to stop. It stops the motors and your code is no longer called. A
  sequence carries on if the phone goes out of range, so keep a hand near the board.
- **Plug in the 8 by 8 distance sensor** (VL53L5CX). The board stops for about five seconds
  while it sends the sensor its program, then the page draws what the sensor sees under
  the table, fifteen times a second: 64 squares, each with its distance in millimeters.
  The nearest square is the brightest and the others dim quickly the farther they are, so
  the shades compare the squares with each other and the numbers say how far. Wave a hand
  in front of it to find which side of the picture is which.
