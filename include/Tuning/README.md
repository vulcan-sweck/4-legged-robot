# Tuning: movement settings you can change while running
**What it is:** the five numbers that decide how the robot moves (body height, step length, foot lift, weight shift and step time). They start at the values in `include/Config.h`. The Tune tab on the control page changes them, and they can be saved on the board.
**Open it when:** you want a new slider, or different limits for an existing one.

## How to use it
Use the Tune tab, or send a command (Serial Monitor or the page code):

    robot.execute("tune stride 25");   // longer steps
    robot.execute("savetune");         // keep them after power-off

In the code, Gait and Actions read the values, for example `_tuning.stride`.

## What you can safely change
- The limits inside `set()` in Tuning.cpp, for example `constrain(value, 5.0f, 35.0f)` for step length. Keep them inside the joint limits in Config.h.
- The starting values, in Config.h (`STAND_LIFT`, `STRIDE`, `TILT`, `STEP_MS`, `STEP_UP`).

## Methods
| Method | Inputs | What it does |
|---|---|---|
| reset | none | returns to the Config.h values |
| set | name (`height`, `stride`, `raise`, `tilt`, `step`), number | changes one setting, kept in range; false if the name is unknown |
| stepUp | none | lift angle of a foot that is in the air |
| load | none | applies saved settings at startup |
| save | none | stores the current settings on the board |
| erase | none | forgets saved settings and resets |

The settings use bytes 32 to 63 of the board's saved memory.

**Used by:** RobotController (owns it), Gait and Actions (read it), WebControl (shows it).
