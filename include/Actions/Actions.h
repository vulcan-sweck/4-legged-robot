#pragma once
#include "MotionPlayer/MotionPlayer.h"
#include "Tuning/Tuning.h"

// Poses and one-shot tricks.
class Actions {
public:
  Actions(MotionPlayer& p, const Tuning& t) : _player(p), _tuning(t) {}
  void center();  void stand();   void sit();
  void wave();    void pushUp();  void bow();
  void hipsForward();
  void stretch(); void wiggle();  void dance();
  void lean(float front, float left);   // -1..1
private:
  MotionPlayer& _player;
  const Tuning& _tuning;
};
