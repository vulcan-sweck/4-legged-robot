#include "MotionPlayer/MotionPlayer.h"

bool MotionPlayer::add(const Pose& p, uint16_t ms) {
  if (_count >= CAPACITY) return false;
  _queue[(_head + _count) % CAPACITY] = {p, ms};
  _count++;
  return true;
}
void MotionPlayer::clear() { _count = 0; _running = false; }

void MotionPlayer::update() {
  if (_count == 0) return;   // nothing to do
  uint32_t now = millis();
  if (!_running) {           // first call for this frame
    _from = _current;
    _start = now;
    _running = true;
  }
  const Frame& frame = _queue[_head];
  // progress: 0.0 = just started, 1.0 = arrived
  float progress = (now - _start) * _speed / max<uint16_t>(frame.ms, 1);
  bool done = progress >= 1.0f;
  if (!done && now - _lastWrite < 20) return;   // servos refresh at 50 Hz
  _lastWrite = now;
  if (done) progress = 1.0f;
  // start slowly, speed up, then slow down again
  float eased = progress * progress * (3 - 2 * progress);
  for (int i = 0; i < cfg::LEG_COUNT; i++) {
    _current.hip[i]  = _from.hip[i]  + (frame.pose.hip[i]  - _from.hip[i])  * eased;
    _current.lift[i] = _from.lift[i] + (frame.pose.lift[i] - _from.lift[i]) * eased;
  }
  _robot.apply(_current);
  if (done) {                // move on to the next frame
    _head = (_head + 1) % CAPACITY;
    _count--;
    _running = false;
  }
}
