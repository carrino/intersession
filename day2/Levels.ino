// Levels.ino: the mazes. Add your own.
//
// Each maze is drawn in text; Maze.ino explains the drawing. S is the start, G the goal
// and O a hole. A hole fills its square, so the marble cannot squeeze past one: leave a
// way round. A maze can be up to 8 squares across and 7 down, and every line of one maze
// has to be the same length. To add a maze: copy one, change it, give it a new name, and
// add the name to LEVELS at the bottom.

const char *FIRST_ROLL[] = {
  "+--+--+--+--+",
  "|S       |  |",
  "+--+--+  +  +",
  "|        |  |",
  "+  +--+--+  +",
  "|           |",
  "+  +--+--+  +",
  "|        |G |",
  "+--+--+--+--+",
  NULL,
};

const char *MIND_THE_GAP[] = {
  "+--+--+--+--+--+--+",
  "|S    |     |     |",
  "+--+  +  +  +  +  +",
  "|     |  |O    |  |",
  "+  +--+  +--+--+  +",
  "|  |O             |",
  "+  +--+--+  +--+  +",
  "|        |  |O |  |",
  "+  +--+  +  +  +  +",
  "|     |        |G |",
  "+--+--+--+--+--+--+",
  NULL,
};

const char *SWISS_CHEESE[] = {
  "+--+--+--+--+--+--+--+--+",
  "|S       |        O     |",
  "+  +--+  +  +--+  +  +  +",
  "|     |O          |  |  |",
  "+--+  +--+--+  +  +  +  +",
  "|        O     |O    |  |",
  "+  +--+  +--+--+--+  +  +",
  "|  |O       |        |  |",
  "+  +  +  +  +  +--+--+  +",
  "|        |     |O       |",
  "+--+--+  +--+  +  +  +--+",
  "|O             |  |     |",
  "+  +--+--+  +--+  +--+  +",
  "|        |O          |G |",
  "+--+--+--+--+--+--+--+--+",
  NULL,
};

const char **LEVELS[] = {FIRST_ROLL, MIND_THE_GAP, SWISS_CHEESE};

// How many mazes there are, and the lines of text of one of them, counting from 0.
int levelCount() {
  return sizeof(LEVELS) / sizeof(LEVELS[0]);
}

const char **levelLines(int number) {
  return LEVELS[number];
}
