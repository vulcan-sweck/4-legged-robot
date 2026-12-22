#pragma once
#include "SpiderRobot/SpiderRobot.h"

// Non-blocking queue of keyframes with smooth interpolation between them.
class MotionPlayer {
public:
  MotionPlayer(SpiderRobot& r) : _robot(r), _current(Pose::flat(0)), _from(Pose::flat(0)) {}
  bool add(const Pose& p, uint16_t ms);
  void update();                 // call every loop()
  void clear();                  // drop queued motion, hold position
  bool busy() const { return _count > 0; }
  void setSpeed(float s) { _speed = constrain(s, 0.25f, 2.0f); }
  const Pose& current() const { return _current; }
private:
  static const uint8_t CAPACITY = 32;
  struct Frame { Pose pose; uint16_t ms; };
  SpiderRobot& _robot;
  Frame _queue[CAPACITY];
  Pose _current, _from;
  uint8_t _head = 0, _count = 0;
  bool _running = false;
  uint32_t _start = 0, _lastWrite = 0;
  float _speed = 1.0f;
};
