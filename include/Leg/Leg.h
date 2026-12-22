#pragma once
#include "ServoJoint/ServoJoint.h"

// A leg is a hip (x-y) joint plus a lift (z) joint.
class Leg {
public:
  ServoJoint hip, lift;
  void begin(const cfg::LegCfg& c) {
    hip.begin(c.hip, -cfg::HIP_LIMIT, cfg::HIP_LIMIT);
    lift.begin(c.lift, cfg::LIFT_MIN, cfg::LIFT_MAX);
  }
  void set(float h, float l) { hip.write(h); lift.write(l); }
};
