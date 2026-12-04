// Vitas32 boot splash.
// initVariant() is called by the esp32 core on every boot (power on, RESET button,
// ESP.restart(), after upload), before setup(). It shows "Vitas32" on the OLED with a
// short progress bar, then clears the screen and hands the I2C bus back to the sketch.
//
// Tools > Boot Splash chooses how long it shows (or turns it off): VITAS32_SPLASH_MS.
// It is skipped when waking from deep sleep, and when no OLED answers on the bus.

#include "Arduino.h"
#include "esp32-hal-i2c.h"
#include "esp_system.h"
#include "pins_arduino.h"

#ifndef VITAS32_SPLASH_MS
#define VITAS32_SPLASH_MS 1500
#endif

namespace {

const uint8_t kI2C = 0;        // I2C port 0 (Wire uses it too; it is released afterwards)
const uint8_t kW = 128, kH = 64;
uint8_t buf[kW * kH / 8];

// 5x7 glyphs (same font as the vitas32 library), column-major, bit0 = top row
struct Glyph { char c; uint8_t col[5]; };
const Glyph kFont[] = {
  {'V', {0x1F, 0x20, 0x40, 0x20, 0x1F}},
  {'i', {0x00, 0x44, 0x7D, 0x40, 0x00}},
  {'t', {0x04, 0x3F, 0x44, 0x40, 0x20}},
  {'a', {0x20, 0x54, 0x54, 0x54, 0x78}},
  {'s', {0x48, 0x54, 0x54, 0x54, 0x20}},
  {'3', {0x21, 0x41, 0x45, 0x4B, 0x31}},
  {'2', {0x42, 0x61, 0x51, 0x49, 0x46}},
};

void px(int x, int y) {
  if (x < 0 || x >= kW || y < 0 || y >= kH) return;
  buf[x + (y >> 3) * kW] |= (uint8_t)(1 << (y & 7));
}

void box(int x, int y, int w, int h) {
  for (int i = x; i < x + w; i++)
    for (int j = y; j < y + h; j++) px(i, j);
}

void glyph(int x, int y, char c, int s) {
  for (const Glyph &g : kFont) {
    if (g.c != c) continue;
    for (int col = 0; col < 5; col++)
      for (int row = 0; row < 7; row++)
        if (g.col[col] & (1 << row)) box(x + col * s, y + row * s, s, s);
  }
}

bool cmds(uint8_t addr, const uint8_t *list, size_t n) {
  uint8_t pkt[32];
  pkt[0] = 0x00;                                   // control byte: commands follow
  memcpy(pkt + 1, list, n);
  return i2cWrite(kI2C, addr, pkt, n + 1, 50) == ESP_OK;
}

void flush(uint8_t addr) {
  const uint8_t window[] = {0x21, 0, kW - 1, 0x22, 0, kH / 8 - 1};
  cmds(addr, window, sizeof(window));
  uint8_t pkt[17];
  pkt[0] = 0x40;                                   // control byte: data follows
  for (size_t i = 0; i < sizeof(buf); i += 16) {
    memcpy(pkt + 1, buf + i, 16);
    i2cWrite(kI2C, addr, pkt, sizeof(pkt), 50);
  }
}

void splash() {
#if VITAS32_SPLASH_MS > 0
  if (esp_reset_reason() == ESP_RST_DEEPSLEEP) return;
  if (i2cIsInit(kI2C)) return;                     // someone else already owns the bus
  if (i2cInit(kI2C, VITAS32_OLED_SDA, VITAS32_OLED_SCL, 400000) != ESP_OK) return;

  // find the display: 0x3C (most modules) or 0x3D
  uint8_t addr = 0;
  const uint8_t nop[] = {0xE3};
  if (cmds(0x3C, nop, 1)) addr = 0x3C;
  else if (cmds(0x3D, nop, 1)) addr = 0x3D;

  if (addr) {
    const uint8_t init[] = {0xAE, 0xD5, 0x80, 0xA8, kH - 1, 0xD3, 0x00, 0x40, 0x8D, 0x14,
                            0x20, 0x00, 0xA1, 0xC8, 0xDA, 0x12, 0x81, 0xCF, 0xD9, 0xF1,
                            0xDB, 0x40, 0xA4, 0xA6};
    cmds(addr, init, sizeof(init));

    // "Vitas32" at 3x size, centered: 7 chars x 18 px - 3 = 123 px wide, 21 px high
    memset(buf, 0, sizeof(buf));
    const char *name = "Vitas32";
    const int s = 3, w = 7 * 6 * s - s, x0 = (kW - w) / 2, y0 = 12;
    for (int i = 0; name[i]; i++) glyph(x0 + i * 6 * s, y0, name[i], s);

    // progress bar frame
    const int bx = 14, by = 46, bw = kW - 28, bh = 7;
    box(bx, by, bw, 1); box(bx, by + bh - 1, bw, 1);
    box(bx, by, 1, bh); box(bx + bw - 1, by, 1, bh);
    flush(addr);
    const uint8_t on[] = {0xAF};
    cmds(addr, on, 1);

    // fill the bar over VITAS32_SPLASH_MS
    const int steps = 20;
    for (int k = 1; k <= steps; k++) {
      box(bx + 2, by + 2, (bw - 4) * k / steps, bh - 4);
      flush(addr);
      delay(VITAS32_SPLASH_MS / steps);
    }

    // clear and switch the display off; the sketch (or oled.begin()) turns it on again
    memset(buf, 0, sizeof(buf));
    flush(addr);
    const uint8_t off[] = {0xAE};
    cmds(addr, off, 1);
  }
  i2cDeinit(kI2C);                                 // give the bus back, Wire.begin() works as usual
#endif
}

}  // namespace

extern "C" void initVariant(void) {
  splash();
}
