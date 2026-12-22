# ServoJoint: one motor
**What it is:** the code for a single servo. A *class* is a bundle of data and the actions you can do with it.
**Open it when:** a servo moves too far, the wrong way, or is slightly off centre. Usually you only need to edit Config.h, not this folder.

## How to use it
You reach a joint through a leg. 0 is the middle, angles are in degrees.

    ServoJoint& joint = _robot.leg(cfg::FRONT_LEFT).hip;  // inside RobotController
    joint.write(20);      // move 20 degrees forward

Normally you queue a Pose instead (see ../Actions/README.md), which moves smoothly. A direct write jumps.

## What you can safely change (in include/Config.h)
- `HIP_LIMIT`, `LIFT_MIN`, `LIFT_MAX`: how far joints may travel. Lower them if a leg hits the body.
- The direction and trim numbers in `LEGS`.

## Methods
| Method | Inputs | What it does |
|---|---|---|
| begin | pin settings, lowest and highest angle | prepares the joint |
| write | angle | moves there, never past the limits |
| attach | none | switches the servo signal on |
| detach | none | switches it off, servo goes loose |
| setTrim | degrees, -30 to 30 | shifts the middle point |
| trim | none | tells you the current trim |
| setDirection | 1 or -1 | reverses the joint |
| direction | none | tells you the direction |
| pulseWidth (internal) | none | turns the angle into the signal the servo reads |

**Used by:** Leg, and RobotController for the `trim` command.
