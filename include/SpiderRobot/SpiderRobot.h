#pragma once
#include "Leg/Leg.h"
#include "Pose/Pose.h"

// The hardware: four legs.
class SpiderRobot {
public:
  void configure();               // load settings from Config.h
  void start(const Pose& pose);   // move to a pose and switch servos on
  void apply(const Pose& p);
  void wake();    // attach servos, one at a time to limit current spikes
  void relax();   // stop sending pulses
  Leg& leg(int i) { return _legs[i]; }
private:
  Leg _legs[cfg::LEG_COUNT];
  bool _awake = false;
};
