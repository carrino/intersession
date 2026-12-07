# Day 3: a robot in a maze

A robot on the board's screen looks for the goal of a maze. It can only do what a small
real robot can: tell whether there is a wall right in front of it, drive one square
forward, and turn. You write the part that decides what it does next. Button A starts the
maze again, button B goes to the next one. Uploading is the same as in the
[main README](../README.md#every-day).

The score is the number of steps. Every forward and every turn counts, and the robot has
to turn to look, so looking is not free.

## The sketch's tabs

`day3.ino` runs the show: it puts the robot at the start, asks the solver for one move
after another, and keeps score.

| Tab | What it is |
|---|---|
| `Solver` | The robot's brain. **This is the tab you change** |
| `Levels` | The mazes, drawn in text. Add your own here |
| `Maze` | Reads a maze from its text and draws it: the same tab as day 2 |
| `Robot` | What the robot can sense and do, and how it is drawn |

## The five mazes

Work through them in order. Each one breaks the solver that got through the one before.

1. **Spiral.** The solver you are given gets through this: drive until there is a wall,
   then turn right.
2. **First maze.** The same solver goes round in circles here. Watch where, and why. In a
   real maze you can get out by keeping one hand on the wall and walking. Teach the robot
   to do that. It has no hands, only `wallAhead()`: what does it have to do to find out
   whether there is a wall beside it?
3. **Which hand.** Try your solver with the right hand and with the left. Why is one so
   much quicker here? Is that hand always the better one?
4. **Island.** Now the hand on the wall fails too. Look at the walls round the goal and
   work out why. The blue dots show where the robot has been, and they get bigger each
   time it comes back. The robot could keep that count itself: a table with a number for
   every square. What should it do with it?
5. **Race.** Fewest steps wins. There are many ways through.

## Ideas for the race

- The robot looks at the same walls again and again. What if it wrote down every wall the
  first time it saw it?
- Run the maze twice: once to learn it, once to drive the best way through. What does the
  solver have to keep between the two runs, and what should `solverStart()` forget?
- Draw a maze in `Levels.ino` that breaks someone else's solver.
- `MOVE_MS` at the top of `Robot.ino` is how long a step takes. A smaller number is a
  quicker robot, which saves a lot of waiting while you try things.
