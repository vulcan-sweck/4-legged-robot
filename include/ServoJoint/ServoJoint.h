#pragma once
#include <Servo.h>
#include "Config.h"

// One servo. Angles are in degrees from the centre position.
class ServoJoint {
public:
  void begin(const cfg::JointCfg& settings, float minAngle, float maxAngle);
  void write(float angle);
  void attach();
  void detach();
  void setTrim(int trim);
  int  trim() const { return _trim; }
  void setDirection(int direction);
  int  direction() const { return _direction; }

private:
  int pulseWidth() const;

  Servo _servo;
  uint8_t _pin = 0;
  int8_t _direction = 1;
  int _trim = 0;
  float _minAngle = 0;
  float _maxAngle = 0;
  float _angle = 0;
};
