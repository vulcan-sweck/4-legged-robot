#include <Arduino.h>
#include "RobotController/RobotController.h"
#include "WebControl/WebControl.h"

RobotController robot;
char line[40];
uint8_t len = 0;
uint32_t lastChar = 0;
WebControl web(robot);

void runLine() {
  line[len] = 0;
  robot.execute(line);
  len = 0;
}

void setup() {
  Serial.begin(115200);
  robot.begin();
  web.begin();
  Serial.println("\nRobot ready. All servos are centred.");
  robot.printMenu();
}

void loop() {
  while (Serial.available()) {
    char c = Serial.read();
    lastChar = millis();
    if (c == '\n' || c == '\r') {
      if (len > 0) runLine();
    } else if (len < sizeof(line) - 1) {
      line[len++] = c;
    }
  }
  // Some monitors send no "Enter". After a short pause, run what arrived.
  if (len > 0 && millis() - lastChar > 1000) runLine();

  web.update();
  robot.update();
}
