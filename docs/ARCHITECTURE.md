# Architecture

    Serial (main.cpp) -> RobotController -> Gait / Actions
                                               |
                                          MotionPlayer (keyframe queue)
                                               |
                                     SpiderRobot -> Leg -> ServoJoint

| Class | Job |
|---|---|
| ServoJoint | one servo: direction, trim, limits, pulse |
| Leg | hip + lift |
| SpiderRobot | four legs, wake and relax |
| Pose | 8 target angles |
| MotionPlayer | eases between poses without blocking |
| PoseSequence | the recorded movement (up to 16 frames) |
| Tuning | movement settings that can change while running |
| Gait | creep gait for walking, turning, sidestepping |
| Actions | poses and tricks |
| RobotController | text commands to motion |

## Conventions
Angles are degrees from servo centre (90). Hip +: foot forward. Lift +: foot down, body up.

## Adding an action
Add a method in Actions that queues poses (max 32 frames), then add a line for its word in actionCommand() in RobotController.cpp.

## Layout
include/Config.h holds settings. include/<Class>/ holds each class and its README. src/main.cpp is the entry point.

WebControl (Wi-Fi page) also feeds RobotController, which uses CalibrationStore to keep trim and direction.
