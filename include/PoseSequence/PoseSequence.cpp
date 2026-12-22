#include "PoseSequence/PoseSequence.h"
#include <EEPROM.h>

bool PoseSequence::add(const PoseFrame& frame) {
  if (_count >= MAX_FRAMES) return false;
  _frames[_count] = frame;
  _count++;
  _version++;
  return true;
}

bool PoseSequence::remove(uint8_t index) {
  if (index >= _count) return false;
  for (uint8_t i = index; i < _count - 1; i++) {
    _frames[i] = _frames[i + 1];          // shift the later frames up
  }
  _count--;
  _version++;
  return true;
}

void PoseSequence::clear() {
  _count = 0;
  _version++;
}

void PoseSequence::load() {
  EEPROM.begin(256);
  Data data;
  EEPROM.get(OFFSET, data);
  if (data.marker != MARKER || data.count > MAX_FRAMES) return;   // nothing saved yet
  for (uint8_t i = 0; i < data.count; i++) _frames[i] = data.frames[i];
  _count = data.count;
  _version++;
}

void PoseSequence::save() {
  Data data = {};
  data.marker = MARKER;
  data.count = _count;
  for (uint8_t i = 0; i < _count; i++) data.frames[i] = _frames[i];
  EEPROM.put(OFFSET, data);
  EEPROM.commit();
}
