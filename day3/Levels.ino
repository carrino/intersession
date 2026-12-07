// Levels.ino: the mazes. Add your own.
//
// Each maze is drawn in text; Maze.ino explains the drawing. S is where the robot starts,
// facing north (up), and G is the goal. A maze can be up to 8 squares across and 7 down,
// and every line of one maze has to be the same length. To add a maze: copy one, change
// it, give it a new name, and add the name to LEVELS at the bottom.
//
// They are in order of how much thinking the solver has to do.

// Turning right at every wall is all this one takes.
const char *SPIRAL[] = {
  "+--+--+--+--+--+",
  "|              |",
  "+  +--+--+--+  +",
  "|  |        |  |",
  "+  +  +--+  +  +",
  "|  |  |G |  |  |",
  "+  +  +  +  +  +",
  "|  |  |     |  |",
  "+  +  +--+--+  +",
  "|S |           |",
  "+--+--+--+--+--+",
  NULL,
};

// Here turning right at every wall goes round in circles.
const char *FIRST_MAZE[] = {
  "+--+--+--+--+--+",
  "|        |   G |",
  "+--+--+  +  +  +",
  "|        |  |  |",
  "+  +--+--+--+  +",
  "|     |     |  |",
  "+--+  +  +  +  +",
  "|S       |     |",
  "+--+--+--+--+--+",
  NULL,
};

// Keeping a hand on one wall gets you there. One hand is a lot quicker than the other.
const char *WHICH_HAND[] = {
  "+--+--+--+--+--+--+--+",
  "|           |      G |",
  "+--+--+--+  +--+  +  +",
  "|  |     |        |  |",
  "+  +  +  +--+--+--+  +",
  "|     |     |        |",
  "+  +--+--+  +  +--+--+",
  "|  |     |     |     |",
  "+  +--+  +--+--+--+  +",
  "|     |           |  |",
  "+--+  +--+  +--+  +  +",
  "|S          |        |",
  "+--+--+--+--+--+--+--+",
  NULL,
};

// The walls round the goal touch no other wall, so a hand on the wall never finds them.
const char *ISLAND[] = {
  "+--+--+--+--+--+--+--+",
  "|                    |",
  "+  +--+--+  +--+--+  +",
  "|  |              |  |",
  "+  +  +--+--+--+  +  +",
  "|  |  |        |  |  |",
  "+  +  +  +--+  +  +  +",
  "|  |  |   G |  |  |  |",
  "+  +  +  +--+  +  +  +",
  "|  |  |        |  |  |",
  "+  +  +--+  +--+  +  +",
  "|  |              |  |",
  "+  +--+--+--+--+--+  +",
  "|S                   |",
  "+--+--+--+--+--+--+--+",
  NULL,
};

// Many ways through, some much shorter than others.
const char *RACE[] = {
  "+--+--+--+--+--+--+--+--+",
  "|                 |     |",
  "+--+--+  +  +--+  +--+  +",
  "|        |     |        |",
  "+  +  +  +--+  +  +--+  +",
  "|     |                 |",
  "+  +  +  +--+--+  +--+--+",
  "|  |  |      G |        |",
  "+  +  +--+--+  +--+--+  +",
  "|  |     |        |  |  |",
  "+  +--+  +  +--+  +  +  +",
  "|     |     |           |",
  "+  +  +--+--+--+--+--+  +",
  "|S |                    |",
  "+--+--+--+--+--+--+--+--+",
  NULL,
};

const char **LEVELS[] = {SPIRAL, FIRST_MAZE, WHICH_HAND, ISLAND, RACE};

// How many mazes there are, and the lines of text of one of them, counting from 0.
int levelCount() {
  return sizeof(LEVELS) / sizeof(LEVELS[0]);
}

const char **levelLines(int number) {
  return LEVELS[number];
}
