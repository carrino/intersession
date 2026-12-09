# TODO

- **Read the plug-in sensors.** The board names whatever is plugged into the STEMMA QT port;
  reading one takes its library and a characteristic of its own, one sensor at a time as
  students pick them.
- **Try days 2 and 3 on a board.** Both have only been run off the board. Day 2's tilt
  signs and how the marble feels are the things to check.
- **Try the rover on real hardware.** Day 4 is written and has driven a simulated rover
  through mazes, but nothing in it has touched a motor. Bench check first, then tune the
  numbers at the top of `Robot.ino`; [`WEEK.md`](WEEK.md) has the order.
- **Correct the rover's heading from the walls.** Nothing puts right a crooked start or
  slow gyro drift. Two distance readings of the same wall, a few degrees apart, would
  give the angle to it.
