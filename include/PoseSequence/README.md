# PoseSequence: your recorded movement
**What it is:** a list of up to 16 frames. A frame is one pose (all eight joint angles) plus the time to reach it. Played in order, the frames make a movement you invented. The list can be saved on the board.
**Open it when:** you want more than 16 frames, or want to store extra information with each frame.

## How to use it
Normally you use the **Record** tab on the control page (README step 10). In code:

    PoseFrame f = {{0,0,0,0}, {25,25,25,25}, 600};   // hips, lifts, milliseconds
    _sequence.add(f);        // append it
    _sequence.save();        // keep it after power-off

`RobotController::update()` plays the frames one after another using MotionPlayer.

## What you can safely change
`MAX_FRAMES` in PoseSequence.h (16). If you raise it, also check the saved data still fits: the board's saved memory is 256 bytes, this class starts at byte 64, and each frame takes 10 bytes. The `static char text[900]` in WebControl.cpp must also grow, or frames will be cut off on the page.

## Methods
| Method | Inputs | What it does |
|---|---|---|
| size | none | how many frames there are |
| frame | position (0 is the first) | gives that frame |
| version | none | a number that changes whenever the list changes, so the page knows to refresh |
| add | a frame | adds it at the end; false when full |
| remove | position | deletes that frame and shifts the rest up; false if it does not exist |
| clear | none | forgets all frames in memory (not on the board until you save) |
| load | none | reads the saved frames at startup |
| save | none | stores the frames on the board |

**Used by:** RobotController (plays and edits it), WebControl (sends it to the page).
