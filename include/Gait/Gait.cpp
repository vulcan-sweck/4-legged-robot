#include "Gait/Gait.h"
using namespace cfg;

void Gait::queueCycle(Move m) {
  // Stride sign per leg, order FL, FR, HL, HR
  static const int8_t SIGN[][4] = {
    { 0, 0, 0, 0},   // NONE
    { 1, 1, 1, 1},   // FORWARD
    {-1,-1,-1,-1},   // BACKWARD
    {-1, 1,-1, 1},   // TURN_LEFT
    { 1,-1, 1,-1},   // TURN_RIGHT
    {-1, 1, 1,-1},   // STRAFE_LEFT
    { 1,-1,-1, 1},   // STRAFE_RIGHT
  };
  if (m == Move::NONE) return;
  static const uint8_t NORMAL[4]  = {HIND_LEFT, FRONT_LEFT, HIND_RIGHT, FRONT_RIGHT};
  static const uint8_t REVERSE[4] = {FRONT_LEFT, HIND_LEFT, FRONT_RIGHT, HIND_RIGHT};
  const uint8_t* order = (m == Move::BACKWARD) ? REVERSE : NORMAL;
  const int8_t* sign = SIGN[static_cast<int>(m)];

  // Where each foot is: -1 = fully back, +1 = fully forward.
  // The legs start spread out so they can take turns stepping.
  float pos[4];
  for (int k = 0; k < 4; k++) pos[order[k]] = -1 + k * 2.0f / 3;

  Pose p = Pose::flat(_tuning.standLift);
  for (int i = 0; i < 4; i++) p.hip[i] = sign[i] * pos[i] * _tuning.stride;
  _player.add(p, _tuning.stepMs * 2);

  for (int k = 0; k < 4; k++) {
    int leg = order[k];
    int diagonal = 3 - leg;                       // the opposite corner
    p.lift[diagonal] = _tuning.standLift - _tuning.tilt;         // shift weight
    p.lift[leg] = _tuning.stepUp();
    _player.add(p, _tuning.stepMs);                      // lift
    for (int i = 0; i < 4; i++) {
      if (i == leg) {
        pos[i] = 1;                               // lifted foot goes to the front
      } else {
        pos[i] = pos[i] - 2.0f / 3;               // other feet push back
      }
      p.hip[i] = sign[i] * pos[i] * _tuning.stride;
    }
    _player.add(p, _tuning.stepMs);                      // swing while others push
    p.lift[leg] = _tuning.standLift;
    p.lift[diagonal] = _tuning.standLift;
    _player.add(p, _tuning.stepMs);                      // put down
  }
}
