#include "ServoJoint/ServoJoint.h"

void ServoJoint::begin(const cfg::JointCfg& settings, float minAngle, float maxAngle) {
  _pin = settings.pin;
  _direction = settings.dir;
  _trim = settings.trim;
  _minAngle = minAngle;
  _maxAngle = maxAngle;
}

// Converts our angle (0 = centre) into the pulse length the servo expects.
int ServoJoint::pulseWidth() const {
  float servoAngle = 90 + _trim + _direction * _angle;   // 0 to 180
  servoAngle = constrain(servoAngle, 0.0f, 180.0f);
  float pulseRange = cfg::PULSE_MAX_US - cfg::PULSE_MIN_US;
  return cfg::PULSE_MIN_US + servoAngle * pulseRange / 180.0f;
}

void ServoJoint::write(float angle) {
  _angle = constrain(angle, _minAngle, _maxAngle);
  if (_servo.attached()) {
    _servo.writeMicroseconds(pulseWidth());
  }
}

void ServoJoint::attach() {
  if (!_servo.attached()) {
    _servo.attach(_pin, cfg::PULSE_MIN_US, cfg::PULSE_MAX_US, pulseWidth());
  }
}

void ServoJoint::detach() {
  _servo.detach();
}

void ServoJoint::setDirection(int direction) {
  _direction = (direction < 0) ? -1 : 1;
  write(_angle);
}

void ServoJoint::setTrim(int trim) {
  _trim = constrain(trim, -30, 30);
  write(_angle);   // move now so you can see the change
}
