#pragma once
#include <Arduino.h>

// All tunable numbers live here.
namespace cfg {

enum LegId : uint8_t { FRONT_LEFT, FRONT_RIGHT, HIND_LEFT, HIND_RIGHT, LEG_COUNT };

struct JointCfg { uint8_t pin; int8_t dir; int8_t trim; };
struct LegCfg   { const char* name; JointCfg hip; JointCfg lift; };

// hip  = x-y servo (positive = foot moves forward)
// lift = z servo   (positive = foot pushes down, body rises)
// dir (+1/-1) and trim (degrees) are GUESSES until you calibrate.
const LegCfg LEGS[LEG_COUNT] = {
  {"fl", {D8, -1, 0}, {D7,  1, 0}},
  {"fr", {D4,  1, 0}, {D2, -1, 0}},
  {"hl", {D6, -1, 0}, {D5,  1, 0}},
  {"hr", {D1,  1, 0}, {D0, -1, 0}},
};

const uint16_t PULSE_MIN_US = 544;    // servo 0 deg
const uint16_t PULSE_MAX_US = 2400;   // servo 180 deg

// Safe travel, in degrees from the 90 deg centre
const float HIP_LIMIT = 45;
const float LIFT_MIN  = -45;
const float LIFT_MAX  = 60;

const float STAND_LIFT = 25;   // body height when standing
const float SIT_LIFT   = -20;
const float STEP_UP    = -15;  // foot height while swinging
const float STRIDE     = 20;   // hip swing each side of centre
const float TILT       = 8;    // weight shift away from the lifted leg
const uint16_t STEP_MS = 140;  // duration of one gait frame
}
