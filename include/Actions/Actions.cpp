#include "Actions/Actions.h"
using namespace cfg;

void Actions::center() { _player.add(Pose::flat(0), 500); }
void Actions::stand()  { _player.add(Pose::flat(_tuning.standLift), 400); }
void Actions::sit()    { _player.add(Pose::flat(SIT_LIFT), 600); }

void Actions::lean(float front, float left) {
  Pose p = Pose::flat(_tuning.standLift);
  for (int i = 0; i < 4; i++) {
    bool isFront = (i == FRONT_LEFT || i == FRONT_RIGHT);
    bool isLeft  = (i == FRONT_LEFT || i == HIND_LEFT);
    float frontSign = isFront ? 1 : -1;
    float leftSign  = isLeft ? 1 : -1;
    p.lift[i] -= 15 * (front * frontSign + left * leftSign);   // lower that side
  }
  _player.add(p, 400);
}

void Actions::wave() {
  Pose p = Pose::flat(_tuning.standLift);
  p.lift[HIND_LEFT] = 0;                   // lean back, away from the waving leg
  _player.add(p, 400);
  p.lift[FRONT_RIGHT] = LIFT_MIN;
  _player.add(p, 300);
  for (int n = 0; n < 3; n++) {
    p.hip[FRONT_RIGHT] = 30;  _player.add(p, 200);
    p.hip[FRONT_RIGHT] = -10; _player.add(p, 200);
  }
  stand();
}

void Actions::pushUp() {
  for (int n = 0; n < 4; n++) {
    _player.add(Pose::flat(0), 350);
    _player.add(Pose::flat(45), 350);
  }
  stand();
}

void Actions::bow() {
  lean(1, 0);
  lean(1, 0);   // twice = hold the bow
  stand();
}

void Actions::stretch() {
  lean(1, 0);    // front
  lean(-1, 0);   // back
  lean(0, 1);    // left
  lean(0, -1);   // right
  stand();
}

void Actions::wiggle() {                    // twist the body over planted feet
  Pose p = Pose::flat(_tuning.standLift);
  for (int n = 0; n < 8; n++) {
    float a = (n % 2) ? 20 : -20;
    p.hip[FRONT_LEFT]  = a;
    p.hip[HIND_LEFT]   = a;
    p.hip[FRONT_RIGHT] = -a;
    p.hip[HIND_RIGHT]  = -a;
    _player.add(p, 200);
  }
  stand();
}

void Actions::dance() {                     // alternate diagonals
  for (int n = 0; n < 8; n++) {
    Pose p = Pose::flat(_tuning.standLift);
    float a = (n % 2) ? 15 : -15;
    p.lift[FRONT_LEFT] += a;  p.lift[HIND_RIGHT] += a;
    p.lift[FRONT_RIGHT] -= a; p.lift[HIND_LEFT] -= a;
    _player.add(p, 250);
  }
  stand();
}

// Test pose for calibration: legs at zero height, every hip swung forward.
void Actions::hipsForward() {
  Pose p = Pose::flat(0);
  for (int i = 0; i < 4; i++) p.hip[i] = 20;
  _player.add(p, 600);
}
