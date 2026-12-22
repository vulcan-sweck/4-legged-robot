#pragma once
#include "SpiderRobot/SpiderRobot.h"

// Keeps trim and direction in the board's flash memory, so they survive power off.
class CalibrationStore {
public:
  void load(SpiderRobot& robot);
  void save(SpiderRobot& robot);
  void erase();

private:
  struct Data {
    uint32_t marker;        // tells us whether anything was saved
    int8_t trim[8];
    int8_t direction[8];
  };
  static const uint32_t MARKER = 0x53504431;
};
