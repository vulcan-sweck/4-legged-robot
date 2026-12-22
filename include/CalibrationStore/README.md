# CalibrationStore: remembers calibration
**What it is:** saves each joint's trim and direction on the board, so they survive switching off.
**Open it when:** you want to store something else as well.

## How to use it
Press **Save** on the web page, or type `save`. `reset` goes back to Config.h.
The calibration uses bytes 0 to 31 of the board's saved memory. Tuning uses bytes 32 to 63 and PoseSequence uses bytes 64 onward.
**Note:** saved values win over Config.h. After editing trim or direction in Config.h, send `reset`.

    _store.save(_robot);   // inside RobotController

## What you can safely change
Nothing is needed. If you change `Data`, change `MARKER` too, so old saved data is ignored.

## Methods
| Method | Inputs | What it does |
|---|---|---|
| load | the robot | applies saved values at startup |
| save | the robot | stores current values |
| erase | none | forgets them |

**Used by:** RobotController.
