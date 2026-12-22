# Leg: two motors
![Hip and lift joints](../../docs/images/joints.svg)

**What it is:** one leg. The `hip` servo sits on the body and swings the whole leg. It carries **link 1**, and at the end of link 1 sits the `lift` servo, which swings **link 2** (the foot) up and down. Each servo is a ServoJoint.
**Open it when:** you add a third joint to a leg. Otherwise you will not need to.

## How to use it
    _robot.leg(cfg::HIND_LEFT).set(10, 25);   // hip 10, lift 25

Positive hip is forward. Positive lift pushes the foot down, raising the body. Leg names: `FRONT_LEFT`, `FRONT_RIGHT`, `HIND_LEFT`, `HIND_RIGHT`.

## What you can safely change
Nothing in this folder is meant to be changed. To change pins, directions or limits, edit include/Config.h.

## Methods
| Method | Inputs | What it does |
|---|---|---|
| begin | the leg's settings from Config.h | prepares both joints |
| set | hip angle, lift angle | moves both at once |

**Used by:** SpiderRobot.
