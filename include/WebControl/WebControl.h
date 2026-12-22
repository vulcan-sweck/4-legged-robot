#pragma once
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include "RobotController/RobotController.h"

// Makes the board create its own Wi-Fi network and serve the control page.
class WebControl {
public:
  WebControl(RobotController& robot) : _robot(robot), _server(80) {}
  void begin();
  void update();

private:
  void sendState();
  void sendSequence();
  void runCommand();

  RobotController& _robot;
  ESP8266WebServer _server;
  uint32_t _lastSeen = 0;
  bool _startedWalk = false;
};
