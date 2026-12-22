# Actions: poses and tricks
**What it is:** every non-walking movement. Each one is a list of poses.
**Open it when:** you want to change a trick or make your own.

## How to use it
Type the word in the Serial Monitor, for example `wave`.

## Make your own trick: "nod"
**1.** In `Actions.h`, under `void wiggle();  void dance();` add:

    void nod();

**2.** At the bottom of `Actions.cpp` add:

    void Actions::nod() {
      lean(1, 0);    // dip the front
      stand();
      lean(1, 0);
      stand();
    }

**3.** In `../RobotController/RobotController.cpp`, in `actionCommand`, above the line `else return false;` add:

    else if (is(command, "nod")) { prepare(); _actions.nod(); message = "Nodding."; }

**4.** Save all, upload, type `nod`.

## What you can safely change
- The numbers inside a trick, such as the `200` (milliseconds) in `wiggle()` or the `20` degrees of swing. Change one at a time and watch.
- Body height comes from the Tune tab, so tricks follow it.
- Keep each trick under 32 poses, which is the most the queue holds.

## Methods
| Method | Inputs | What it does |
|---|---|---|
| constructor | the player, the tuning settings | connects the actions to them |
| center | none | all joints to 0 |
| stand | none | walking height |
| sit | none | lowers body |
| hipsForward | none | calibration test: all hips swing 20 degrees forward |
| lean | front (-1 to 1), left (-1 to 1) | tilts; negative means back or right |
| wave | none | waves front right leg |
| pushUp | none | four push-ups |
| bow | none | dips the front |
| stretch | none | leans four ways |
| wiggle | none | twists the body |
| dance | none | rocks side to side |

**Used by:** RobotController.
