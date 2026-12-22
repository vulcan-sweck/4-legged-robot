#include "CalibrationStore/CalibrationStore.h"
#include <EEPROM.h>

void CalibrationStore::load(SpiderRobot& robot) {
  EEPROM.begin(256);   // shared: Tuning uses bytes 32+, PoseSequence 64+
  Data data;
  EEPROM.get(0, data);
  if (data.marker != MARKER) return;   // nothing saved yet
  for (int i = 0; i < cfg::LEG_COUNT; i++) {
    Leg& leg = robot.leg(i);
    leg.hip.setTrim(data.trim[i * 2]);
    leg.lift.setTrim(data.trim[i * 2 + 1]);
    leg.hip.setDirection(data.direction[i * 2]);
    leg.lift.setDirection(data.direction[i * 2 + 1]);
  }
}

void CalibrationStore::save(SpiderRobot& robot) {
  Data data;
  data.marker = MARKER;
  for (int i = 0; i < cfg::LEG_COUNT; i++) {
    Leg& leg = robot.leg(i);
    data.trim[i * 2]          = leg.hip.trim();
    data.trim[i * 2 + 1]      = leg.lift.trim();
    data.direction[i * 2]     = leg.hip.direction();
    data.direction[i * 2 + 1] = leg.lift.direction();
  }
  EEPROM.put(0, data);
  EEPROM.commit();
}

void CalibrationStore::erase() {
  Data data = {};
  EEPROM.put(0, data);
  EEPROM.commit();
}
