#pragma once
#include "Config.h"

// Movement settings you can change while the robot is running (from the web page).
// They start at the values in Config.h and can be saved on the board.
class Tuning {
public:
  float standLift;     // body height: how far the lift joints are pushed down
  float stride;        // step length: how far each hip swings
  float stepRaise;     // how far a foot is lifted above standing height
  float tilt;          // how far weight shifts away from the lifted leg
  uint16_t stepMs;     // time for one walking frame, in milliseconds

  Tuning() { reset(); }
  void reset();                                  // back to the Config.h values
  bool set(const char* name, float value);       // returns false for an unknown name
  float stepUp() const;                          // lift angle of a foot in the air
  void load();
  void save();
  void erase();

private:
  struct Data {
    uint32_t marker;
    float standLift, stride, stepRaise, tilt;
    uint16_t stepMs;
  };
  static const uint32_t MARKER = 0x54554E31;
  static const int OFFSET = 32;                  // after the calibration data
};
