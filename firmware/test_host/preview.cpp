// Prints each screen as text. Needs the U8g2 library, which "pio run" downloads. From the firmware folder:
//   U=.pio/libdeps/servo_board/U8g2/src/clib
//   mkdir -p /tmp/u8 && (cd /tmp/u8 && cc -c "$OLDPWD"/$U/*.c) && c++ -std=c++17 -I$U test_host/preview.cpp /tmp/u8/*.o -o /tmp/preview && /tmp/preview
#include "u8g2.h"
#include "../src/screen.h"
static uint8_t none(u8x8_t *, uint8_t, uint8_t, void *) { return 1; }
static void show(u8g2_t *g, const char *t, View v) {
  drawView(g, v); printf("%s\n", t);
  uint8_t *b = u8g2_GetBufferPtr(g); int w = u8g2_GetBufferTileWidth(g) * 8;
  for (int y = 0; y < 40; y += 2) { putchar('|'); for (int x = 0; x < 72; x++) {
    int a = b[y / 8 * w + x] >> (y % 8) & 1, c = b[(y + 1) / 8 * w + x] >> ((y + 1) % 8) & 1;
    fputs(a && c ? "█" : a ? "▀" : c ? "▄" : " ", stdout); } puts("|"); }
}
int main() {
  u8g2_t g; u8g2_Setup_ssd1306_i2c_72x40_er_f(&g, U8G2_R0, none, none);
  View v = {{0, 45, -60, 28}, {0, 0, 0, 0}, {1, 1, 1, 1}, false, false, "ROBOT-ARM", "12345678"};
  show(&g, "idle, no phone", v);
  v.phone = true; show(&g, "idle, phone", v);
  v.moving[0] = true; v.now[0] = -85; show(&g, "turning", v);
  v.moving[0] = false; v.moving[2] = true; v.now[2] = -123; show(&g, "elbow", v); v.blocked = true; show(&g, "elbow stopped", v);
  v.moving[0] = v.moving[1] = true; show(&g, "two moving", v);
  v.moving[0] = v.moving[1] = v.moving[2] = false; v.live[3] = false; show(&g, "jaw off", v);
  v.noServos = true; show(&g, "servo board not answering", v);
}
