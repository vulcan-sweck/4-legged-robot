# SpiderRobot: the whole body
**What it is:** all four legs together.
**Open it when:** you want to change how servos switch on or off.

## How to use it
    robot.apply(Pose::flat(25));   // all hips 0, all lifts 25, instantly
    robot.relax();                 // all servos loose
    robot.wake();                  // all servos on again

## What you can safely change
The `delay(100)` in `wake()`: the pause between switching servos on, so they do not all draw power at once.

## Methods
| Method | Inputs | What it does |
|---|---|---|
| configure | none | loads each leg's settings from Config.h |
| start | first pose | moves there and switches on |
| apply | a pose | sends it to all 8 servos |
| wake | none | switches servos on one by one |
| relax | none | switches all off |
| leg | 0 to 3 | gives you that leg |

**Used by:** MotionPlayer and RobotController.
