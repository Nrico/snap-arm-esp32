// Joint limits, servo mapping and move sequences. No Arduino code, so test_host can run it.
#pragma once
#include <math.h>
#include <stdint.h>

enum Joint { TURN, LIFT, ELBOW, GRIP, JOINTS };

struct JointCfg {
  float lo, hi;    // allowed joint angle, degrees (a little inside the model's hard limits)
  float home;      // joint angle when the servo is at 90, which is how the horns go on
  int dir;         // +1 if a rising servo angle raises the joint angle
  float speed;     // degrees per second
};

// The lift and jaw shafts point one way, so a rising servo angle lowers the arm and closes the jaw.
// The elbow shaft points the other way, so there a rising servo angle raises the forearm.
static const JointCfg JOINT[JOINTS] = {
  {-85, 85, 0, +1, 90},   // turn: + is counterclockwise from above
  {1, 84, 45, -1, 60},    // lift: + is up, 0 is level
  {-123, -1, -60, +1, 60}, // elbow: + is up, 0 is in line with the upper arm
  {2, 48, 28, -1, 120},   // jaw: + is open
};

struct Tune { int8_t trim = 0; bool flip = false; };   // set from the phone page

inline float clampf(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }

// Typical SG90: 500 us at 0, 1450 at 90, 2400 at 180.
inline int pulseUs(int j, float angle, const Tune &t) {
  const JointCfg &c = JOINT[j];
  float a = clampf(angle, c.lo, c.hi);
  float servo = 90 + (t.flip ? -c.dir : c.dir) * (a - c.home) + t.trim;
  return (int)lroundf(500 + clampf(servo, 2, 178) * 1900.0f / 180.0f);
}

struct Pose { float a[JOINTS]; uint16_t dwell; };      // dwell in ms once it gets there
#define KEEP 999.0f                                    // leave that joint where it is

// True if the arm clears the desk and the base in this pose (the jaw doesn't matter).
// Follows the underside of the forearm and claw; numbers in mm, from the model.
inline bool safePose(float turn, float lift, float elbow) {
  static const float D = 0.01745329f, K = 0.70710678f;
  static const float OUT[][2] = {     // along and up from the elbow, in line with the forearm
    {-7, -16}, {0, -20}, {7, -16}, {10, -12.8f},
    {36 + K * (-14 - 13.2f), K * (-13.2f + 14)}, {36 + K * (10 - 13.6f), K * (-13.6f - 10)},
    {36 + K * (24 - 14.6f), K * (-14.6f - 24)}, {36 + K * (44 - 13.2f), K * (-13.2f - 44)},
    {36 + K * (56 - 9.5f), K * (-9.5f - 56)}, {36 + K * (62.3f - 6.5f), K * (-6.5f - 62.3f)},
    {36 + K * (62.5f - 4), K * (-4 - 62.5f)},
  };
  static const float SIDE[] = {-18, -9, 0, 14.5f};
  const int n = sizeof OUT / sizeof *OUT;
  float er = 48 * cosf(lift * D), ez = 56.9f + 48 * sinf(lift * D);
  float cf = cosf((lift + elbow) * D), sf = sinf((lift + elbow) * D), ct = cosf(turn * D), st = sinf(turn * D);
  for (int i = 0; i < n - 1; i++) for (int k = 0; k < (i == n - 2 ? 5 : 4); k++) {
    float q = k / 4.0f, u = OUT[i][0] + q * (OUT[i + 1][0] - OUT[i][0]), w = OUT[i][1] + q * (OUT[i + 1][1] - OUT[i][1]);
    float r = er + u * cf - w * sf, z = ez + u * sf + w * cf;
    if (z < 0.8f) return false;       // desk
    if (z < 37) for (float s : SIDE) {   // base, a square with its corners cut off
      float x = fabsf(s * ct + r * st), y = fabsf(s * st - r * ct);
      if (x < 54 && y < 54 && x + y < 98) return false;
    }
  }
  return true;
}

static const Pose HELLO[] = {
  {{0, 65, -40, 28}, 100}, {{25, KEEP, -20, 5}, 0}, {{KEEP, KEEP, -50, 42}, 0}, {{-25, KEEP, -20, 5}, 0},
  {{KEEP, KEEP, -50, 42}, 0}, {{0, 45, -60, 28}, 0},
};
// The fixed lower jaw can't come down on top of a thing. So: down beside it with the
// jaws open, turn in from the + side, close, lift, carry, put down.
static const Pose FETCH[] = {
  {{KEEP, 58, -60, 46}, 0}, {{57, KEEP, KEEP, KEEP}, 0},
  {{KEEP, KEEP, -38.7f, KEEP}, 0}, {{KEEP, 19.5f, KEEP, KEEP}, 300}, {{40, KEEP, KEEP, KEEP}, 300},
  {{KEEP, KEEP, KEEP, 19}, 400}, {{KEEP, 50, KEEP, KEEP}, 100}, {{-40, KEEP, KEEP, KEEP}, 200},
  {{KEEP, 27.7f, KEEP, KEEP}, 300}, {{KEEP, KEEP, KEEP, 46}, 300}, {{KEEP, 55, KEEP, KEEP}, 0},
  {{KEEP, KEEP, -70, KEEP}, 0}, {{0, 45, -60, 28}, 0},
};

struct Mover {
  float now[JOINTS], want[JOINTS];
  const Pose *seq = nullptr; int count = 0, step = 0; bool loop = false; float waited = 0;
  bool blocked = false;     // stopped early to stay clear of the desk or the base

  Mover() { for (int j = 0; j < JOINTS; j++) now[j] = want[j] = JOINT[j].home; }
  void aim(int j, float a) { want[j] = clampf(a, JOINT[j].lo, JOINT[j].hi); blocked = false; }
  void apply(const Pose &p) { for (int j = 0; j < JOINTS; j++) if (p.a[j] != KEEP) aim(j, p.a[j]); }
  void play(const Pose *p, int n, bool again) {
    if (n < 1) return;
    seq = p; count = n; step = 0; loop = again; waited = 0; apply(p[0]);
  }
  void cancel() { seq = nullptr; }
  void stop() { cancel(); for (int j = 0; j < JOINTS; j++) want[j] = now[j]; }
  bool arrived() const { for (int j = 0; j < JOINTS; j++) if (fabsf(now[j] - want[j]) > 0.01f) return false; return true; }
  void tick(float dt) {
    while (dt > 1e-5f) { float d = dt < 0.0101f ? dt : 0.01f; move(d); dt -= d; }   // under 1 degree at a time
  }
  void move(float dt) {
    // Each joint goes only as far as the arm stays clear; one that can't yet waits for the others.
    // Lift and elbow go before turn, so a low claw rises before it swings.
    static const int ORDER[] = {LIFT, ELBOW, TURN, GRIP};
    bool went = false;
    for (int j : ORDER) {
      float most = JOINT[j].speed * dt, d = clampf(want[j] - now[j], -most, most), was = now[j];
      if (d == 0) continue;
      now[j] += d;
      if (j != GRIP && !safePose(now[TURN], now[LIFT], now[ELBOW])) now[j] = was;
      else if (fabsf(d) > 0.001f) went = true;
    }
    if (!went && !arrived()) { stop(); blocked = true; return; }
    if (!seq || !arrived()) return;
    waited += dt * 1000;
    if (waited < seq[step].dwell) return;
    waited = 0;
    if (++step >= count) { if (!loop) { seq = nullptr; return; } step = 0; }
    apply(seq[step]);
  }
};
