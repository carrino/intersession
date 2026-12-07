# Day 2: a marble maze

Tilt the board and a marble rolls through a maze on its screen, bouncing off the walls.
Fall in a hole and it is back to the start; reach the green square and the clock stops.
Button A starts the level again, button B goes to the next one. There is no web page for
this one: the whole game is on the board. Uploading is the same as in the
[main README](../README.md#every-day).

## The sketch's tabs

`day2.ino` is the game: `setup()`, `loop()`, and what happens at a hole and at the goal.

| Tab | What it is |
|---|---|
| `Levels` | The mazes, drawn in text. Add your own here |
| `Maze` | Reads a maze from its text and draws it |
| `Marble` | How the marble rolls and bounces off the walls |

## Things to try

- **Play it.** If the marble rolls uphill on your board, the comment in `loop()` says
  which two signs to change.
- **Change how it feels.** The constants at the top of `Marble.ino` are the physics: how
  hard tilt pushes, how much friction there is, how bouncy the walls are. Change one at a
  time and upload. What makes a marble of steel? Of rubber? One rolling through honey?
- **Draw a maze.** Copy a maze in `Levels.ino`, change it, and add its name to the list at
  the bottom. Then hand your board to someone else and time them.
- **Find the hundredth of a second.** `rollMarble()` never works out where the marble will
  end up. It only moves it on by one small step, a hundred times a second. Set `STEP_MS`
  in `day2.ino` to 50 and see what that does to the rolling and to the walls.

## Ideas to add

- A buzz or a click that gets louder the harder the marble hits.
- The best time for each level, kept in the board's flash the way day 1 keeps its
  calibration (`Storage.ino` there).
- A square that speeds the marble up, or ice with no friction, as new letters in the maze.
- Two marbles.
