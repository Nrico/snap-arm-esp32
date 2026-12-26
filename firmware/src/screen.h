// What the 72x40 screen shows. Plain U8g2 C calls, so test_host/preview.cpp can draw it on a computer.
#pragma once
#include <stdio.h>
#include "arm_motion.h"

struct View {
  float now[JOINTS];
  bool moving[JOINTS], live[JOINTS];
  bool blocked;                // stopped early to miss the desk or the base
  bool phone;                  // a phone is connected
  const char *ssid, *pass;
  bool noServos = false;       // the servo board didn't answer
};

inline void drawView(u8g2_t *g, const View &v) {
  static const char *const NAME[JOINTS] = {"TURN", "LIFT", "ELBOW", "JAW"};
  char s[20];
  int count = 0, one = 0;
  for (int j = 0; j < JOINTS; j++) if (v.moving[j]) { count++; one = j; }

  u8g2_ClearBuffer(g);
  u8g2_SetDrawColor(g, 1);
  if (v.noServos) {            // nothing can move, so say why
    u8g2_SetFont(g, u8g2_font_6x10_tr);
    u8g2_DrawStr(g, 0, 12, "NO SERVO");
    u8g2_DrawStr(g, 0, 24, "BOARD");
    u8g2_SetFont(g, u8g2_font_5x7_tr);
    u8g2_DrawStr(g, 0, 37, "check wires");
  } else if (count == 1) {     // one servo moving: its name, its angle in big figures, where it is in its range
    u8g2_SetFont(g, u8g2_font_7x13B_tr);
    u8g2_DrawStr(g, 0, 11, NAME[one]);
    u8g2_SetFont(g, u8g2_font_5x7_tr);
    const char *what = v.blocked ? "limit" : "moving";
    u8g2_DrawStr(g, 72 - u8g2_GetStrWidth(g, what), 10, what);
    u8g2_SetFont(g, u8g2_font_logisoso16_tn);
    snprintf(s, sizeof s, "%d", (int)lroundf(v.now[one]));
    int w = u8g2_GetStrWidth(g, s), x = (72 - w - 6) / 2;
    u8g2_DrawStr(g, x, 31, s);
    u8g2_DrawCircle(g, x + w + 4, 17, 2, U8G2_DRAW_ALL);   // degree sign
    const JointCfg &c = JOINT[one];
    u8g2_DrawHLine(g, 0, 37, 72);
    u8g2_DrawBox(g, (int)lroundf((v.now[one] - c.lo) / (c.hi - c.lo) * 67), 35, 5, 5);
  } else if (count || v.phone) {   // several moving, or idle with a phone: all four, movers highlighted
    u8g2_SetFont(g, u8g2_font_6x10_tr);
    for (int j = 0; j < JOINTS; j++) {
      int y = j * 10;
      if (v.moving[j]) u8g2_DrawBox(g, 0, y, 72, 10);
      u8g2_SetDrawColor(g, v.moving[j] ? 0 : 1);
      u8g2_DrawStr(g, 2, y + 8, NAME[j]);
      if (v.live[j]) snprintf(s, sizeof s, "%d", (int)lroundf(v.now[j])); else snprintf(s, sizeof s, "off");
      u8g2_DrawStr(g, 70 - u8g2_GetStrWidth(g, s), y + 8, s);
      u8g2_SetDrawColor(g, 1);
    }
  } else {                     // idle, no phone: how to connect
    u8g2_SetFont(g, u8g2_font_5x7_tr);
    u8g2_DrawStr(g, 0, 8, v.ssid);
    snprintf(s, sizeof s, "pw %s", v.pass);
    u8g2_DrawStr(g, 0, 22, s);
    u8g2_DrawStr(g, 0, 36, "192.168.4.1");
  }
}
