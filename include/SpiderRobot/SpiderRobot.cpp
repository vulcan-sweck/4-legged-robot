#include "SpiderRobot/SpiderRobot.h"

void SpiderRobot::configure() {
  for (int i = 0; i < cfg::LEG_COUNT; i++) _legs[i].begin(cfg::LEGS[i]);
}
void SpiderRobot::start(const Pose& pose) {
  apply(pose);
  wake();
}
void SpiderRobot::apply(const Pose& p) {
  for (int i = 0; i < cfg::LEG_COUNT; i++) _legs[i].set(p.hip[i], p.lift[i]);
}
void SpiderRobot::wake() {
  if (_awake) return;
  for (auto& l : _legs) {
    l.hip.attach();  delay(100);
    l.lift.attach(); delay(100);
  }
  _awake = true;
}
void SpiderRobot::relax() {
  for (auto& l : _legs) { l.hip.detach(); l.lift.detach(); }
  _awake = false;
}
