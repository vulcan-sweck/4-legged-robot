#pragma once
#include "Gait/Gait.h"
#include "Actions/Actions.h"
#include "CalibrationStore/CalibrationStore.h"
#include "Tuning/Tuning.h"
#include "PoseSequence/PoseSequence.h"

// Turns text commands into motion.
class RobotController {
public:
  RobotController() : _player(_robot), _gait(_player, _tuning), _actions(_player, _tuning) {}
  void begin();
  void update();
  void execute(const char* command);
  void printMenu();
  const char* status() const { return _status; }   // last message
  bool walking() const { return _move != Move::NONE; }
  const Tuning& tuning() const { return _tuning; }
  const PoseSequence& sequence() const { return _sequence; }
  const Pose& pose() const { return _player.current(); }
  ServoJoint& joint(int leg, bool isHip);

private:
  bool walkCommand(const char* command);
  bool actionCommand(const char* command);
  void trimCommand(const char* command);
  void flipCommand(const char* command);
  void tuneCommand(const char* command);
  bool recordCommand(const char* command);
  void startPlaying(bool loop);
  int  findLeg(const char* name);
  void say(const char* message);
  void prepare();
  void halt();

  SpiderRobot _robot;
  MotionPlayer _player;
  Tuning _tuning;          // must come before _gait and _actions
  Gait _gait;
  CalibrationStore _store;
  PoseSequence _sequence;
  bool _playing = false;
  bool _loop = false;
  uint8_t _playIndex = 0;
  char _status[80] = "Ready";
  Actions _actions;
  Move _move = Move::NONE;
  bool _actionRunning = false;   // so we can report when it finishes
};
