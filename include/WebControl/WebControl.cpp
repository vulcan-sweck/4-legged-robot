#include "WebControl/WebControl.h"
#include "WebControl/WebPage.h"
#include "WifiSettings.h"

void WebControl::begin() {
  WiFi.mode(WIFI_AP);                                  // AP = own network
  WiFi.softAP(cfg::WIFI_NAME, cfg::WIFI_PASSWORD);
  _server.on("/", [this]() { _server.send_P(200, "text/html", PAGE); });
  _server.on("/state", [this]() { sendState(); });
  _server.on("/cmd", [this]() { runCommand(); });
  _server.on("/seq", [this]() { sendSequence(); });
  _server.begin();
  Serial.println("Wi-Fi started. Join 4 legged robot and open http://192.168.4.1");
}

void WebControl::update() {
  _server.handleClient();
  // safety: stop a walk started from the page if the page goes quiet
  if (_startedWalk && _robot.walking() && millis() - _lastSeen > 3000) {
    _robot.execute("stop");
    _startedWalk = false;
  }
}

void WebControl::runCommand() {
  _lastSeen = millis();
  _robot.execute(_server.arg("c").c_str());
  _startedWalk = _robot.walking();
  sendState();
}

// Sends angles and calibration as text the page can read (JSON).
void WebControl::sendState() {
  _lastSeen = millis();
  char text[600];
  int n = snprintf(text, sizeof(text), "{\"status\":\"%s\",\"joints\":[", _robot.status());
  for (int i = 0; i < 8; i++) {
    int leg = i / 2;
    bool isHip = (i % 2 == 0);
    float angle = isHip ? _robot.pose().hip[leg] : _robot.pose().lift[leg];
    ServoJoint& j = _robot.joint(leg, isHip);
    n += snprintf(text + n, sizeof(text) - n, "%s[%d,%d,%d]",
                  i ? "," : "", (int)angle, j.trim(), j.direction());
  }
  const Tuning& t = _robot.tuning();
  snprintf(text + n, sizeof(text) - n, "],\"tune\":[%d,%d,%d,%d,%d],\"seqv\":%d}",
           (int)t.standLift, (int)t.stride, (int)t.stepRaise, (int)t.tilt, (int)t.stepMs, _robot.sequence().version());
  _server.send(200, "application/json", text);
}

// Sends the recorded frames: {"v":version,"frames":[[ms,h0..h3,l0..l3],...]}
void WebControl::sendSequence() {
  static char text[900];
  const PoseSequence& seq = _robot.sequence();
  int n = snprintf(text, sizeof(text), "{\"v\":%d,\"frames\":[", seq.version());
  for (int i = 0; i < seq.size(); i++) {
    const PoseFrame& f = seq.frame(i);
    n += snprintf(text + n, sizeof(text) - n, "%s[%d,%d,%d,%d,%d,%d,%d,%d,%d]", i ? "," : "",
                  f.ms, f.hip[0], f.hip[1], f.hip[2], f.hip[3], f.lift[0], f.lift[1], f.lift[2], f.lift[3]);
  }
  snprintf(text + n, sizeof(text) - n, "]}");
  _server.send(200, "application/json", text);
}
