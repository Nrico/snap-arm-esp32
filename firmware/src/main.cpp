// Snap-together robot arm: four SG90s on an ESP32-C3 with a 0.42" OLED.
// At power-up every servo goes to 90 degrees, which is also the pose for fitting the horns.
#include <Arduino.h>
#include <Preferences.h>
#include <U8g2lib.h>
#include <WebServer.h>
#include <WiFi.h>
#include "arm_motion.h"
#include "page.h"
#include "screen.h"
#include "servos.h"

static const char *TRIM_KEY[JOINTS] = {"trimT", "trimL", "trimE", "trimG"};
static const char *FLIP_KEY[JOINTS] = {"flipT", "flipL", "flipE", "flipG"};
static const char *POSES = "poses4";
static const char *SSID = "ROBOT-ARM";
static const int MAX_POSES = 20;

U8G2_SSD1306_72X40_ER_F_HW_I2C oled(U8G2_R0, U8X8_PIN_NONE, 6, 5);
WebServer web(80);
Preferences prefs;
Mover arm;
Tune tune[JOINTS];
Pose saved[MAX_POSES];
int savedCount = 0;
bool live[JOINTS] = {};
bool servosOk = true;          // false if the servo board didn't answer
char pass[9];

void drive(int j) {
  servoPulse(j, live[j] ? pulseUs(j, arm.now[j], tune[j]) : 0);
}

// Wakes the servos one at a time, so they don't all pull their starting current at once.
void wake() {
  for (int j = 0; j < JOINTS; j++) if (!live[j]) { live[j] = true; drive(j); delay(250); }
}

bool command(const String &c) {
  if (c == "stop") { arm.stop(); return true; }
  if (c == "relax") { arm.stop(); for (int j = 0; j < JOINTS; j++) { live[j] = false; drive(j); } return true; }
  if (c == "clear") { arm.stop(); savedCount = 0; prefs.remove(POSES); return true; }
  if (c == "save") {
    if (savedCount >= MAX_POSES) return false;
    arm.cancel();
    Pose &p = saved[savedCount++];
    for (int j = 0; j < JOINTS; j++) p.a[j] = arm.want[j];
    p.dwell = 300;
    prefs.putBytes(POSES, saved, savedCount * sizeof(Pose));
    return true;
  }
  if (c == "home") { wake(); arm.cancel(); for (int j = 0; j < JOINTS; j++) arm.aim(j, JOINT[j].home); return true; }
  if (c == "hello") { wake(); arm.play(HELLO, sizeof HELLO / sizeof *HELLO, false); return true; }
  if (c == "fetch") { wake(); arm.play(FETCH, sizeof FETCH / sizeof *FETCH, false); return true; }
  if (c == "play") { if (!savedCount) return false; wake(); arm.play(saved, savedCount, true); return true; }
  return false;
}

void setJoint(int j, float a) { wake(); arm.cancel(); arm.aim(j, a); }

void sendState() {
  String s = "{";
  auto list = [&](const char *k, auto f) {
    s += String("\"") + k + "\":[";
    for (int j = 0; j < JOINTS; j++) { if (j) s += ','; s += f(j); }
    s += "],";
  };
  list("lo", [](int j) { return String(JOINT[j].lo, 0); });
  list("hi", [](int j) { return String(JOINT[j].hi, 0); });
  list("want", [](int j) { return String(arm.want[j], 1); });
  list("trim", [](int j) { return String((int)tune[j].trim); });
  list("flip", [](int j) { return String(tune[j].flip ? "true" : "false"); });
  s += "\"poses\":" + String(savedCount) + "}";
  web.send(200, "application/json", s);
}

void saveTune(int j) {
  prefs.putChar(TRIM_KEY[j], tune[j].trim);
  prefs.putBool(FLIP_KEY[j], tune[j].flip);
}

int jointArg() {
  if (!web.hasArg("j")) return -1;
  int j = web.arg("j").toInt();
  return j >= 0 && j < JOINTS ? j : -1;
}

// Redraws ten times a second while something moves, and keeps that view up briefly after it stops.
void showScreen() {
  static uint32_t last = 0, movedAt[JOINTS] = {};
  uint32_t now = millis();
  View v;
  bool any = false;
  for (int j = 0; j < JOINTS; j++) {
    if (live[j] && fabsf(arm.now[j] - arm.want[j]) > 0.01f) movedAt[j] = now ? now : 1;
    v.moving[j] = live[j] && movedAt[j] && now - movedAt[j] < 700;
    v.live[j] = live[j];
    v.now[j] = arm.now[j];
    any |= v.moving[j];
  }
  if (last && now - last < (any ? 100u : 250u)) return;
  last = now;
  v.blocked = arm.blocked;
  v.phone = WiFi.softAPgetStationNum() > 0;
  v.noServos = !servosOk;
  v.ssid = SSID;
  v.pass = pass;
  drawView(oled.getU8g2(), v);
  oled.sendBuffer();
}

void readSerial() {
  static String s;
  while (Serial.available()) {
    char c = Serial.read();
    if (c != '\n' && c != '\r') { if (s.length() < 30) s += c; continue; }
    s.trim();
    if (!s.length()) continue;
    int j = s[0] == 't' ? TURN : s[0] == 'l' ? LIFT : s[0] == 'e' ? ELBOW : s[0] == 'g' ? GRIP : -1;
    bool ok = true;
    if (j >= 0 && s.length() > 2 && s[1] == ' ') setJoint(j, s.substring(2).toFloat());
    else ok = command(s);
    if (!servosOk) Serial.println("The servo board isn't answering. Check its four small wires, then restart.");
    if (ok) Serial.printf("turn %.0f  lift %.0f  elbow %.0f  jaw %.0f\n", arm.want[TURN], arm.want[LIFT], arm.want[ELBOW], arm.want[GRIP]);
    else Serial.println("t 20, l 40, e 20, g 30, home, stop, relax, hello, fetch, save, play, clear");
    s = "";
  }
}

void setup() {
  Serial.begin(115200);
  Serial.setTxTimeoutMs(0);   // never stall the arm when no computer is listening
  prefs.begin("snaparm");
  for (int j = 0; j < JOINTS; j++) {
    tune[j].trim = constrain(prefs.getChar(TRIM_KEY[j], 0), -20, 20);
    tune[j].flip = prefs.getBool(FLIP_KEY[j], false);
  }
  oled.begin();
  servosOk = servosBegin();     // after the screen, which starts the wires they share

  size_t n = prefs.isKey(POSES) ? prefs.getBytesLength(POSES) : 0;
  if (n && n % sizeof(Pose) == 0 && n <= sizeof saved) { prefs.getBytes(POSES, saved, n); savedCount = n / sizeof(Pose); }

  WiFi.mode(WIFI_AP);
  String p = prefs.getString("pass", "");
  if (p.length() != 8) {          // made once, with the radio on for good randomness
    char b[9];
    snprintf(b, sizeof b, "%08lu", (unsigned long)(esp_random() % 100000000UL));
    p = b;
    prefs.putString("pass", p);
  }
  strlcpy(pass, p.c_str(), sizeof pass);
  WiFi.softAP(SSID, pass);
  WiFi.setTxPower(WIFI_POWER_8_5dBm);   // plenty across a room, and gentler on the 5 V supply

  web.on("/", HTTP_GET, [] { web.send(200, "text/html", PAGE); });
  web.on("/state", HTTP_POST, sendState);
  web.on("/set", HTTP_POST, [] { int j = jointArg(); if (j >= 0 && web.hasArg("a")) setJoint(j, web.arg("a").toFloat()); sendState(); });
  web.on("/do", HTTP_POST, [] { command(web.arg("c")); sendState(); });
  web.on("/tune", HTTP_POST, [] {
    int j = jointArg();
    if (j >= 0) {
      tune[j].trim = constrain(web.arg("trim").toInt(), -20, 20);
      tune[j].flip = web.arg("flip") == "1";
      saveTune(j);
    }
    sendState();
  });
  web.begin();
  showScreen();
  wake();
}

void loop() {
  static uint32_t last = millis();
  web.handleClient();
  readSerial();
  uint32_t now = millis();
  if (now - last >= 20) {
    float dt = min<uint32_t>(now - last, 60) / 1000.0f;   // a slow web request can't cause a jump
    last = now;
    arm.tick(dt);
    for (int j = 0; j < JOINTS; j++) drive(j);
  }
  showScreen();
  delay(1);
}
