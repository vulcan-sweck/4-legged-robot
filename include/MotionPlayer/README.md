# MotionPlayer: makes movement smooth
**What it is:** a waiting line of poses. It glides from one to the next, a little on each pass of the program, so the board can still hear `stop`.
**Open it when:** movement feels jerky or you want a different speed range.

## How to use it
    _player.add(p, 400);   // reach pose p in 400 milliseconds (0.4 s)

`update()` is already called for you. Do not use `delay()` to wait.

## What you can safely change
The range in `setSpeed` (0.25 to 2.0). `CAPACITY` (32) is the most poses that can wait; extra ones are ignored.

## Methods
| Method | Inputs | What it does |
|---|---|---|
| add | pose, milliseconds | joins the line; false if full |
| update | none | moves a bit further |
| clear | none | forgets waiting poses, holds still |
| busy | none | true while still moving |
| setSpeed | 0.25 to 2 | faster or slower |
| current | none | where the body is now |

**Used by:** Gait, Actions, RobotController.
