#include "Tuning/Tuning.h"
#include <EEPROM.h>

static bool is(const char* a, const char* b) { return strcmp(a, b) == 0; }

void Tuning::reset() {
  standLift = cfg::STAND_LIFT;
  stride    = cfg::STRIDE;
  stepRaise = cfg::STAND_LIFT - cfg::STEP_UP;
  tilt      = cfg::TILT;
  stepMs    = cfg::STEP_MS;
}

// Names: height, stride, raise, tilt, step. Each value is kept inside a safe range.
bool Tuning::set(const char* name, float value) {
  if      (is(name, "height")) standLift = constrain(value, 0.0f, 45.0f);
  else if (is(name, "stride")) stride    = constrain(value, 5.0f, 35.0f);
  else if (is(name, "raise"))  stepRaise = constrain(value, 10.0f, 70.0f);
  else if (is(name, "tilt"))   tilt      = constrain(value, 0.0f, 20.0f);
  else if (is(name, "step"))   stepMs    = constrain(value, 80.0f, 400.0f);
  else return false;
  return true;
}

float Tuning::stepUp() const {
  return max(cfg::LIFT_MIN, standLift - stepRaise);
}

void Tuning::load() {
  EEPROM.begin(256);
  Data data;
  EEPROM.get(OFFSET, data);
  if (data.marker != MARKER) return;   // nothing saved yet
  set("height", data.standLift);
  set("stride", data.stride);
  set("raise",  data.stepRaise);
  set("tilt",   data.tilt);
  set("step",   data.stepMs);
}

void Tuning::save() {
  Data data;
  data.marker = MARKER;
  data.standLift = standLift;
  data.stride = stride;
  data.stepRaise = stepRaise;
  data.tilt = tilt;
  data.stepMs = stepMs;
  EEPROM.put(OFFSET, data);
  EEPROM.commit();
}

void Tuning::erase() {
  Data data = {};
  EEPROM.put(OFFSET, data);
  EEPROM.commit();
  reset();
}
