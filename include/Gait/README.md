# Gait: walking
**What it is:** the pattern of steps. One foot lifts, swings and lands while three hold the body.
**Open it when:** you want to change how it walks or turns.

## How to use it
Type `forward`, then `stop`. In code, `_gait.queueCycle(Move::FORWARD);` makes each leg step once.

## What you can safely change
Use the **Tune** tab on the control page (see the README step 9). The starting values are in include/Config.h.

(Same settings, by name:)
| Setting | Raise it to |
|---|---|
| STRIDE | take longer steps |
| STEP_UP | (more negative) lift feet higher |
| TILT | shift more weight off the lifted leg |
| STEP_MS | step more slowly |

Change one, upload, test.

## Methods
| Method | Inputs | What it does |
|---|---|---|
| constructor | the player, the tuning settings | connects the gait to them |
| queueCycle | FORWARD, BACKWARD, TURN_LEFT, TURN_RIGHT, STRAFE_LEFT, STRAFE_RIGHT | queues one full round of steps |

**Used by:** RobotController.
