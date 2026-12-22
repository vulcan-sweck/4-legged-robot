#pragma once
#include "MotionPlayer/MotionPlayer.h"
#include "Tuning/Tuning.h"

enum class Move : uint8_t { NONE, FORWARD, BACKWARD, TURN_LEFT, TURN_RIGHT, STRAFE_LEFT, STRAFE_RIGHT };

// Creep gait: one foot in the air, three on the ground.
class Gait {
public:
  Gait(MotionPlayer& p, const Tuning& t) : _player(p), _tuning(t) {}
  void queueCycle(Move m);
private:
  MotionPlayer& _player;
  const Tuning& _tuning;
};
