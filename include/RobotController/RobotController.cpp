#include "RobotController/RobotController.h"

// true when two pieces of text are the same
static bool is(const char* a, const char* b) { return strcmp(a, b) == 0; }

void RobotController::begin() {
  _robot.configure();
  _store.load(_robot);           // saved calibration, if any
  _tuning.load();                // saved movement settings, if any
  _sequence.load();              // saved recorded movement, if any
  _robot.start(Pose::flat(0));   // everything centred: safe for assembly
}

void RobotController::update() {
  // when walking, queue the next step cycle as soon as the last one ends
  if (_move != Move::NONE && !_player.busy()) {
    _gait.queueCycle(_move);
  }

  // when playing a recorded movement, queue the next frame as soon as the last one ends
  if (_playing && !_player.busy()) {
    if (_playIndex < _sequence.size()) {
      const PoseFrame& f = _sequence.frame(_playIndex);
      Pose p;
      for (int i = 0; i < cfg::LEG_COUNT; i++) {
        p.hip[i] = f.hip[i];
        p.lift[i] = f.lift[i];
      }
      _player.add(p, f.ms);
      _playIndex++;
    } else if (_loop) {
      _playIndex = 0;
    } else {
      _playing = false;
      say("Recorded movement finished. Ready for the next command.");
    }
  }

  _player.update();

  if (_actionRunning && !_player.busy()) {
    _actionRunning = false;
    say("Done. Ready for the next command.");
  }
}

void RobotController::printMenu() {
  Serial.println();
  Serial.println("===== SPIDER ROBOT COMMANDS =====");
  Serial.println("Walk (keeps going until you type stop):");
  Serial.println("  forward, back    walk");
  Serial.println("  left, right      turn on the spot");
  Serial.println("  sleft, sright    sidestep (experimental)");
  Serial.println("Poses:");
  Serial.println("  stand, sit, center, hipsfwd (calibration test)");
  Serial.println("  lean front, lean back, lean left, lean right");
  Serial.println("Tricks:");
  Serial.println("  wave, pushup, bow, stretch, wiggle, dance");
  Serial.println("Control:");
  Serial.println("  stop             halt and stand");
  Serial.println("  speed 1.0        0.25 (slow) to 2 (fast)");
  Serial.println("  relax            let the servos go loose");
  Serial.println("  trim fl hip 5    calibrate one joint");
  Serial.println("  dir fl hip       reverse one joint");
  Serial.println("  save, reset      keep or forget calibration");
  Serial.println("  play, playloop   play the movement you recorded on the page");
  Serial.println("  tune height 30   change movement (height, stride, raise, tilt, step)");
  Serial.println("  savetune, resettune");
  Serial.println("  help             show this list again");
  Serial.println("=================================");
}

void RobotController::execute(const char* command) {
  Serial.printf("\n> %s\n", command);

  if (is(command, "help")) {
    printMenu();
  } else if (strncmp(command, "trim", 4) == 0) {
    trimCommand(command);
  } else if (strncmp(command, "speed ", 6) == 0) {
    float speed = constrain(atof(command + 6), 0.25, 2.0);
    _player.setSpeed(speed);
    snprintf(_status, sizeof(_status), "Speed set to %d%% of normal.", (int)(speed * 100));
    Serial.println(_status);
  } else if (strncmp(command, "dir ", 4) == 0) {
    flipCommand(command);
  } else if (strncmp(command, "tune ", 5) == 0) {
    tuneCommand(command);
  } else if (is(command, "savetune")) {
    _tuning.save();
    say("Movement settings saved on the board.");
  } else if (is(command, "resettune")) {
    _tuning.erase();
    say("Movement settings reset to the values in Config.h.");
  } else if (is(command, "save")) {
    _store.save(_robot);
    say("Calibration saved on the board.");
  } else if (is(command, "reset")) {
    _store.erase();
    _robot.configure();
    _robot.wake();
    _robot.apply(_player.current());
    say("Calibration reset to the values in Config.h.");
  } else if (is(command, "relax")) {
    halt();
    _robot.relax();
    say("Servos released. Any movement command wakes them.");
  } else if (!walkCommand(command) && !actionCommand(command) && !recordCommand(command)) {
    say("I don't know that command. Type help to see the list.");
  }
}

bool RobotController::walkCommand(const char* command) {
  Move move = Move::NONE;
  if      (is(command, "forward")) move = Move::FORWARD;
  else if (is(command, "back"))    move = Move::BACKWARD;
  else if (is(command, "left"))    move = Move::TURN_LEFT;
  else if (is(command, "right"))   move = Move::TURN_RIGHT;
  else if (is(command, "sleft"))   move = Move::STRAFE_LEFT;
  else if (is(command, "sright"))  move = Move::STRAFE_RIGHT;
  else return false;

  prepare();
  _move = move;
  snprintf(_status, sizeof(_status), "Moving: %s. Send stop to halt.", command);
  Serial.println(_status);
  return true;
}

bool RobotController::actionCommand(const char* command) {
  const char* message;   // what to tell the user

  if (is(command, "stop"))            { prepare(); _actions.stand();   message = "Stopping and standing up."; }
  else if (is(command, "stand"))      { prepare(); _actions.stand();   message = "Standing up."; }
  else if (is(command, "center"))     { prepare(); _actions.center();  message = "All joints are at zero. Fit or check the legs now."; }
  else if (is(command, "hipsfwd"))    { prepare(); _actions.hipsForward(); message = "Hips swung forward. Each foot should now point toward the front."; }
  else if (is(command, "sit"))        { prepare(); _actions.sit();     message = "Sitting down."; }
  else if (is(command, "wave"))       { prepare(); _actions.wave();    message = "Waving the front right leg."; }
  else if (is(command, "pushup"))     { prepare(); _actions.pushUp();  message = "Doing four push-ups."; }
  else if (is(command, "bow"))        { prepare(); _actions.bow();     message = "Bowing."; }
  else if (is(command, "stretch"))    { prepare(); _actions.stretch(); message = "Stretching: front, back, left, right."; }
  else if (is(command, "wiggle"))     { prepare(); _actions.wiggle();  message = "Wiggling."; }
  else if (is(command, "dance"))      { prepare(); _actions.dance();   message = "Dancing."; }
  else if (is(command, "lean front")) { prepare(); _actions.lean(1, 0);  message = "Leaning forward."; }
  else if (is(command, "lean back"))  { prepare(); _actions.lean(-1, 0); message = "Leaning back."; }
  else if (is(command, "lean left"))  { prepare(); _actions.lean(0, 1);  message = "Leaning left."; }
  else if (is(command, "lean right")) { prepare(); _actions.lean(0, -1); message = "Leaning right."; }
  else return false;

  say(message);
  _actionRunning = true;
  return true;
}

void RobotController::say(const char* message) {
  snprintf(_status, sizeof(_status), "%s", message);
  Serial.println(_status);
}

int RobotController::findLeg(const char* name) {
  for (int i = 0; i < cfg::LEG_COUNT; i++) {
    if (is(name, cfg::LEGS[i].name)) return i;
  }
  return -1;   // not found
}

ServoJoint& RobotController::joint(int leg, bool isHip) {
  if (isHip) return _robot.leg(leg).hip;
  return _robot.leg(leg).lift;
}

// Command format: trim <fl|fr|hl|hr> <hip|lift> <degrees>
void RobotController::trimCommand(const char* command) {
  char legName[3], jointName[5];
  int degrees;
  if (sscanf(command, "trim %2s %4s %d", legName, jointName, &degrees) == 3
      && findLeg(legName) >= 0 && (is(jointName, "hip") || is(jointName, "lift"))) {
    ServoJoint& j = joint(findLeg(legName), is(jointName, "hip"));
    j.setTrim(degrees);
    snprintf(_status, sizeof(_status), "%s %s trim = %d (send save to keep it)", legName, jointName, j.trim());
    Serial.println(_status);
  } else {
    say("Use: trim <fl|fr|hl|hr> <hip|lift> <degrees>");
  }
}

// Commands for recording a movement:
//   pose h0 h1 h2 h3 l0 l1 l2 l3        move to a pose now (hips, then lifts)
//   addframe ms h0 h1 h2 h3 l0 l1 l2 l3 save a pose as the next frame
//   delframe n, clearframes, saveseq, play, playloop
bool RobotController::recordCommand(const char* command) {
  int a[9];
  if (sscanf(command, "pose %d %d %d %d %d %d %d %d", &a[0], &a[1], &a[2], &a[3], &a[4], &a[5], &a[6], &a[7]) == 8
      || sscanf(command, "addframe %d %d %d %d %d %d %d %d %d", &a[8], &a[0], &a[1], &a[2], &a[3], &a[4], &a[5], &a[6], &a[7]) == 9) {
    Pose p;
    PoseFrame frame;
    for (int i = 0; i < cfg::LEG_COUNT; i++) {
      frame.hip[i]  = constrain(a[i], (int)-cfg::HIP_LIMIT, (int)cfg::HIP_LIMIT);
      frame.lift[i] = constrain(a[4 + i], (int)cfg::LIFT_MIN, (int)cfg::LIFT_MAX);
      p.hip[i] = frame.hip[i];
      p.lift[i] = frame.lift[i];
    }
    if (strncmp(command, "pose", 4) == 0) {
      prepare();
      _player.add(p, 150);              // no message: the sliders send these all the time
    } else {
      frame.ms = constrain(a[8], 100, 5000);
      if (_sequence.add(frame)) {
        snprintf(_status, sizeof(_status), "Frame %d added (%d ms).", _sequence.size(), frame.ms);
        Serial.println(_status);
      } else {
        say("The sequence is full (16 frames). Delete a frame or clear all.");
      }
    }
    return true;
  }

  int n;
  if (sscanf(command, "delframe %d", &n) == 1) {
    if (_sequence.remove(n - 1)) say("Frame deleted.");
    else say("There is no such frame.");
  } else if (is(command, "clearframes")) {
    _sequence.clear();
    say("All frames cleared. Press Save to forget them on the board too.");
  } else if (is(command, "saveseq")) {
    _sequence.save();
    say("Recorded movement saved on the board.");
  } else if (is(command, "play")) {
    startPlaying(false);
  } else if (is(command, "playloop")) {
    startPlaying(true);
  } else {
    return false;
  }
  return true;
}

void RobotController::startPlaying(bool loop) {
  if (_sequence.size() == 0) {
    say("Nothing recorded yet. Add frames on the Record tab first.");
    return;
  }
  prepare();
  _playing = true;
  _loop = loop;
  _playIndex = 0;
  say(loop ? "Playing your movement on a loop. Press Stop to end it." : "Playing your movement once.");
}

// Command format: tune <height|stride|raise|tilt|step> <number>
void RobotController::tuneCommand(const char* command) {
  char name[10];
  const char* space = strchr(command + 5, ' ');
  if (sscanf(command, "tune %9s", name) == 1 && space != nullptr && _tuning.set(name, atof(space + 1))) {
    snprintf(_status, sizeof(_status), "Setting changed: %s. It applies from the next movement.", name);
    Serial.println(_status);
  } else {
    say("Use: tune <height|stride|raise|tilt|step> <number>");
  }
}

// Command format: dir <fl|fr|hl|hr> <hip|lift>
void RobotController::flipCommand(const char* command) {
  char legName[3], jointName[5];
  if (sscanf(command, "dir %2s %4s", legName, jointName) == 2
      && findLeg(legName) >= 0 && (is(jointName, "hip") || is(jointName, "lift"))) {
    ServoJoint& j = joint(findLeg(legName), is(jointName, "hip"));
    j.setDirection(-j.direction());
    snprintf(_status, sizeof(_status), "%s %s reversed (send save to keep it)", legName, jointName);
    Serial.println(_status);
  } else {
    say("Use: dir <fl|fr|hl|hr> <hip|lift>");
  }
}

// get ready for a new movement
void RobotController::prepare() {
  halt();
  _robot.wake();
}

void RobotController::halt() {
  _move = Move::NONE;
  _playing = false;
  _actionRunning = false;
  _player.clear();
}
