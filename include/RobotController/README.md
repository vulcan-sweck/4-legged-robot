# RobotController: understands your words
**What it is:** reads the word you typed and starts the matching movement.
**Open it when:** you want to add or rename a command.

## How to use it
`src/main.cpp` already does this. From code you can also write:

    robot.execute("wave");

## Rename a command (example: `dance` to `party`)
In `RobotController.cpp`, find `is(command, "dance")` and change the word to `"party"`. In `printMenu` change the word there too. Save and upload.
To add a brand new trick, see ../Actions/README.md.

## What you can safely change
- The command words: edit the text in quotes, for example `"dance"` to `"party"`.
- The messages passed to `say` or `message`.
Do not change the order of the members in RobotController.h: `_tuning` must stay above `_gait` and `_actions`.

## Commands it understands
Walking: forward, back, left, right, sleft, sright. Poses: stand, sit, center, hipsfwd, lean front/back/left/right, stop, relax. Tricks: wave, pushup, bow, stretch, wiggle, dance. Recording: pose, addframe, delframe, clearframes, saveseq, play, playloop. Settings: speed, tune, savetune, resettune. Calibration: trim, dir, save, reset, help.

## Methods
| Method | Inputs | What it does |
|---|---|---|
| begin | none | starts the robot, all joints centred |
| update | none | keeps movement going |
| status | none | the last message, shown on the web page |
| walking | none | true while walking |
| pose | none | current joint angles |
| joint | leg 0 to 3, true for hip | gives one joint |
| flipCommand (internal) | word | reverses a joint |
| findLeg (internal) | leg name | name to number |
| say (internal) | text | prints and remembers a message |
| execute | a command word | runs it and reports |
| printMenu | none | lists commands |
| tuning | none | the movement settings (for the page) |
| sequence | none | the recorded frames (for the page) |
| tuneCommand (internal) | word | handles the `tune` command |
| recordCommand (internal) | word | handles pose, addframe, delframe, clearframes, saveseq, play and playloop |
| startPlaying (internal) | true for loop | starts playing the recorded frames |
| walkCommand (internal) | word | handles walking words |
| actionCommand (internal) | word | handles poses and tricks |
| trimCommand (internal) | word | handles calibration |
| prepare (internal) | none | stops old movement, wakes servos |
| halt (internal) | none | stops walking |

**Used by:** src/main.cpp.
