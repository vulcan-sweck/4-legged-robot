#pragma once
#include "Config.h"

// Target angles for all 8 joints.
struct Pose {
  float hip[cfg::LEG_COUNT];
  float lift[cfg::LEG_COUNT];

  static Pose flat(float liftDeg) {
    Pose p;
    for (int i = 0; i < cfg::LEG_COUNT; i++) { p.hip[i] = 0; p.lift[i] = liftDeg; }
    return p;
  }
};
