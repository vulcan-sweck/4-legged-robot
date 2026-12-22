#pragma once
#include "Config.h"

// One saved pose: where every joint goes, and how long the robot takes to get there.
struct PoseFrame {
  int8_t hip[cfg::LEG_COUNT];    // degrees, order: front left, front right, hind left, hind right
  int8_t lift[cfg::LEG_COUNT];
  uint16_t ms;                   // milliseconds to reach this pose
};

// A list of frames that makes up a movement you recorded. Can be saved on the board.
class PoseSequence {
public:
  static const uint8_t MAX_FRAMES = 16;

  uint8_t size() const { return _count; }
  const PoseFrame& frame(uint8_t index) const { return _frames[index]; }
  uint16_t version() const { return _version; }     // changes every time the list changes

  bool add(const PoseFrame& frame);                 // false when full
  bool remove(uint8_t index);                       // false when index does not exist
  void clear();
  void load();
  void save();

private:
  struct Data {
    uint32_t marker;
    uint8_t count;
    PoseFrame frames[MAX_FRAMES];
  };
  static const uint32_t MARKER = 0x53455131;
  static const int OFFSET = 64;                     // after calibration and tuning

  PoseFrame _frames[MAX_FRAMES];
  uint8_t _count = 0;
  uint16_t _version = 0;
};
