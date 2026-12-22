# Pose: a snapshot of the body
**What it is:** eight angles, saying where every joint should be. Think of one frame of a cartoon.
**Open it when:** you want to understand how tricks are built.

## How to use it
    Pose p = Pose::flat(25);             // start from standing
    p.lift[cfg::FRONT_RIGHT] = -30;      // raise the front right foot
    p.hip[cfg::FRONT_RIGHT]  = 20;       // swing it forward

A pose does nothing by itself. Give it to MotionPlayer to make the robot move.

## What you can safely change
The numbers you put into a pose when you build one in Actions.cpp. Joint limits (include/Config.h) still apply, so extreme angles are cut back.

## Methods
| Method | Inputs | What it does |
|---|---|---|
| flat | lift angle | pose with hips at 0 and all lifts the same |

**Used by:** SpiderRobot, MotionPlayer, Gait, Actions, RobotController.
