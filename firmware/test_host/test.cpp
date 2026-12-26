#include "../src/arm_motion.h"
#include "../src/pca9685.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
int main() {
  Tune t;
  for (int j = 0; j < JOINTS; j++) assert(pulseUs(j, JOINT[j].home, t) == 1450);   // home is servo 90
  assert(pulseUs(TURN, 40, t) > 1450 && pulseUs(LIFT, 60, t) < 1450 && pulseUs(ELBOW, -30, t) > 1450 && pulseUs(GRIP, 45, t) < 1450);
  for (int j = 0; j < JOINTS; j++) for (int f = 0; f < 2; f++) for (int tr = -20; tr <= 20; tr++) for (int a = -400; a <= 400; a++) {
    Tune u; u.flip = f; u.trim = tr; int p = pulseUs(j, a, u); assert(p >= 500 && p <= 2400);
  }
  // The servo board: 50 pulses a second, each within one step of the length asked for.
  assert(pcaPrescale() == 121);
  for (int us = 500; us <= 2500; us++) for (int c = 0; c < 4; c++) {
    uint8_t b[4]; pcaBytes(c, us, b);
    int on = b[0] | b[1] << 8, off = b[2] | b[3] << 8;
    float real = (off - on) * 122 / 25.0f;
    assert(off < 4096 && off > on && fabsf(real - us) < 2.6f);
  }
  uint8_t none[4]; pcaBytes(3, 0, none);
  assert(!none[0] && !none[1] && !none[2] && none[3] == 0x10);
  auto run = [](const Pose *p, int n, const char *name) {
    Mover m; m.play(p, n, false); float s = 0;
    while (m.seq && s < 60) {
      float was[JOINTS]; for (int j = 0; j < JOINTS; j++) was[j] = m.now[j];
      m.tick(0.02f); s += 0.02f;
      for (int j = 0; j < JOINTS; j++) {
        assert(m.now[j] >= JOINT[j].lo && m.now[j] <= JOINT[j].hi);
        assert(fabsf(m.now[j] - was[j]) <= JOINT[j].speed * 0.02f + 1e-3f);
      }
      assert(safePose(m.now[TURN], m.now[LIFT], m.now[ELBOW]));
    }
    assert(!m.seq && m.arrived() && !m.blocked && m.step == n);
    printf("%s: %.1f s, ends turn %.0f lift %.0f elbow %.0f jaw %.0f\n", name, s, m.now[0], m.now[1], m.now[2], m.now[3]);
  };
  run(HELLO, sizeof HELLO / sizeof *HELLO, "hello");
  run(FETCH, sizeof FETCH / sizeof *FETCH, "fetch");
  Mover m; m.play(FETCH, sizeof FETCH / sizeof *FETCH, false); for (int i = 0; i < 100; i++) m.tick(0.02f);
  m.stop(); float a = m.now[TURN]; m.tick(1); assert(m.now[TURN] == a && !m.seq);
  // From random poses: random targets never leave the clear zone, and home and fetch always finish.
  srand(1); int stuck = 0, tried = 0, homeStuck = 0, fetchStuck = 0;
  auto rnd = [](int j) { return JOINT[j].lo + (JOINT[j].hi - JOINT[j].lo) * (rand() / (float)RAND_MAX); };
  while (tried < 3000) {
    Mover q; for (int j = 0; j < JOINTS; j++) q.now[j] = q.want[j] = rnd(j);
    if (!safePose(q.now[0], q.now[1], q.now[2])) continue;
    tried++;
    Mover h = q, f = q;
    for (int j = 0; j < JOINTS; j++) q.aim(j, rnd(j));
    for (int i = 0; i < 400 && !q.arrived(); i++) { q.tick(0.06f); assert(safePose(q.now[0], q.now[1], q.now[2])); }
    assert(q.arrived()); stuck += q.blocked;
    for (int j = 0; j < JOINTS; j++) h.aim(j, JOINT[j].home);
    for (int i = 0; i < 400 && !h.arrived(); i++) h.tick(0.02f);
    homeStuck += h.blocked;
    f.play(FETCH, sizeof FETCH / sizeof *FETCH, false);
    for (int i = 0; i < 3000 && f.seq; i++) f.tick(0.02f);
    assert(!f.seq); fetchStuck += f.blocked;
  }
  printf("%d random starts: %d random moves stopped early, home stopped %d, fetch stopped %d\n", tried, stuck, homeStuck, fetchStuck);
  assert(!homeStuck && !fetchStuck);
  puts("all passed");
}
