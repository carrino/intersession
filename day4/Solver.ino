// Solver.ino: the robot's brain. This is the tab you change.
//
// What it adds: solverStep(), which decides the robot's next move. It is called over and
// over until the robot is on the goal, so it only has to decide one move at a time.
//
// Why it is on its own: everything the solver knows, it found out by asking the robot.
// It cannot see the maze. That is what makes the same solver work on a real robot later.
//
// What the robot can do (Robot.ino has the details):
//
//   wallAhead()    true if there is a wall right in front of the robot
//   forward()      drive one square forward; a bump if there is a wall in the way
//   turnLeft()     a quarter turn to the left, staying on the same square
//   turnRight()    a quarter turn to the right
//   squareX()      which square the robot is on: across from the left, starting at 0
//   squareY()      and down from the top, starting at 0
//   facing()       which way it is pointing: NORTH, EAST, SOUTH or WEST
//   atGoal()       true once it is standing on the goal
//
// The score is the number of steps: every forward and every turn counts as one.

// Called once each time the robot is put on the start square. If your solver remembers
// anything from one move to the next, this is where it forgets it.
void solverStart() {
}

// Decides one move and makes it. This one drives until it meets a wall, then turns right.
// It solves the first maze. It does not solve the second.
void solverStep() {
  if (wallAhead()) {
    turnRight();
  } else {
    forward();
  }
}
