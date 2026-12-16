#include "art.h"
#include "game.h"
#include "version.h"
#define REG(n) (*(volatile uint16_t *)(0x04000000 + (n)))
static uint8_t frame[240 * 160] __attribute__((aligned(4)));

static void copy_screen(const void *src, void *dst) {
  volatile uint32_t *dma = (volatile uint32_t *)0x040000d4;
  __asm__ volatile("" ::: "memory");
  dma[0] = (uintptr_t)src;
  dma[1] = (uintptr_t)dst;
  dma[2] = 0x84000000 | 9600;
  __asm__ volatile("nop; nop" ::: "memory");
}
static void rect(int x, int y, int w, int h, int color) {
  for (int j = 0; j < h; j++)
    for (int i = 0; i < w; i++)
      frame[(y + j) * 240 + x + i] = color;
}
static void label(int x, int y, const char *s, int color) {
  for (; *s; s++, x += 8)
    for (int j = 0; j < 7; j++) {
      unsigned bits = font[(*s - 32) * 7 + j];
      for (int i = 0; i < 8; i++)
        if (bits & (128 >> i))
          frame[(y + j) * 240 + x + i] = color;
    }
}
static void number(int x, int y, int n, int color) {
  char digits[] = {'0' + n / 10, '0' + n % 10, 0};
  label(x, y, digits, color);
}
static void centered(int y, const char *s, int color) {
  int length = 0;
  while (s[length])
    length++;
  label(120 - length * 4, y, s, color);
}
void tone(int pitch) {
  REG(0x68) = 0x7180;
  REG(0x6c) = 0x8000 | pitch;
}
static inline __attribute__((always_inline)) void sprite(int x, int y, int id,
                                                         int scale) {
  if (!id)
    return;
  const unsigned char *p = items + (id - 1) * 484;
  for (int j = 0; j < 22; j++)
    for (int i = 0; i < 22; i++, p++)
      if (*p)
        rect(x + i * scale, y + j * scale, scale, scale, *p);
}
static void panel(int y, int h) {
  rect(6, y, 228, h, 0);
  rect(8, y + 2, 224, h - 4, 6);
  rect(10, y + 4, 220, h - 8, 1);
}
static void title(int tick) {
  for (int i = 0; i < 12; i++)
    rect(0, 8 + i * 5, 240, 4, i < 6 ? 2 : 8);
  for (int k = 0; k < 9; k++) {
    int x = 13 + k * 24, y = 19;
    for (int j = 0; j < 7; j++)
      for (int i = 0; i < 8; i++)
        if (font[("RETROSORT"[k] - 32) * 7 + j] & (128 >> i)) {
          rect(x + i * 3, y + j * 5 + 4, 3, 5, 0);
          rect(x + i * 3, y + j * 5, 3, 5, j < 3 ? 3 : k < 5 ? 4 : 6);
        }
  }
  for (int i = 0; i < 5; i++)
    sprite(2 + i * 47, 65 + (i % 2) * 4, i + 1, 2);
  rect(0, 113, 240, 3, 12);
  rect(0, 116, 240, 4, 10);
  centered(127, "PRESS START", tick < 36 ? 4 : 3);
  centered(140, "SELECT  HOW TO PLAY", 6);
  centered(151, version_label, 7);
}
static uint32_t shelves[9600];
static void prepare_shelves(void) {
  rect(0, 0, 240, 160, 0);
  for (int s = 0; s < 9; s++) {
    int x = 4 + s % 3 * 78, y = 17 + s / 3 * 42;
    rect(x, y, 76, 41, 9);
    rect(x + 2, y + 1, 72, 34, 1);
    rect(x + 2, y + 8, 72, 26, 2);
    rect(x, y + 35, 76, 6, 10);
    rect(x, y + 35, 76, 2, 12);
    rect(x + 3, y + 37, 70, 2, 11);
  }
  copy_screen(frame, shelves);
}
static void draw(int tick) {
  if (state == TITLE) {
    rect(0, 0, 240, 160, 0);
    title(tick);
    return;
  }
  copy_screen(shelves, frame);
  label(6, 5, "RETRO", 4);
  label(46, 5, "SORT", 6);
  label(87, 5, "STAGE", 7);
  number(134, 5, level + 1, 3);
  label(162, 5, "MOVES", 7);
  number(218, 5, board.moves % 100, 3);
  if (board.moves >= 100) {
    char h[] = {'0' + board.moves / 100 % 10, 0};
    label(210, 5, h, 3);
  }
  int full = 1;
  for (int s = 0; s < 9; s++) {
    int x = 4 + s % 3 * 78, y = 17 + s / 3 * 42;
    int dest = space(s);
    if (dest >= 0)
      full = 0;
    for (int i = s * 3; i < s * 3 + 3; i++) {
      int a = x + 3 + (i % 3) * 24, b = y + 12;
      if (board.back[i])
        sprite(a, y + 1, board.back[i], 1);
      if (board.back[i])
        rect(a, y + 10, 22, 24, 1);
      rect(a + 3, b + 20, 16, 2, 0);
      int active =
          held < 0 ? i == cursor
                   : cursor / 3 == s && (held / 3 == s ? i == held : i == dest);
      if (active) {
        rect(a - 1, b - 2, 24, 25, held < 0 ? 4 : 6);
        rect(a + 1, b, 20, 21, 8);
      }
      if (i != held)
        sprite(a, b - (active ? 2 : 0), board.slot[i], 1);
      if (active && held >= 0)
        sprite(a, b - 3, board.slot[held], 1);
      if (flash && match == s) {
        int t = 18 - flash;
        rect(a + 6, b + 12 - t / 2, 10, 2, 4);
        rect(a + 10, b + 8 - t / 2, 2, 10, 3);
      }
    }
    if (held >= 0 && cursor / 3 == s && dest < 0 && held / 3 != s)
      rect(x, y + 35, 76, 3, 5);
  }
  if (state == HELP) {
    panel(16, 130);
    centered(26, "HOW TO PLAY", 4);
    centered(42, "MATCH THREE ON ONE SHELF", 3);
    centered(54, "EMPTY IT TO REVEAL STOCK", 3);
    centered(72, "D-PAD  MOVE    A  PICK", 6);
    centered(85, "CARRY TO A SHELF AND TAP A", 3);
    centered(98, "B  CANCEL     L  UNDO", 6);
    centered(111, "START  PAUSE OR RESTART", 3);
    centered(129, "B  BACK", 4);
  } else if (state == PAUSE) {
    panel(41, 78);
    centered(52, "PAUSED", 4);
    centered(69, "START  RESUME", 3);
    centered(82, "R  RESTART STAGE", 3);
    centered(95, "L  TITLE", 3);
  } else if (state == WIN) {
    panel(53, 54);
    centered(65, level == LEVELS - 1 ? "ALL CLEAR!" : "STAGE CLEAR!", 4);
    centered(85, level == LEVELS - 1 ? "A  TITLE" : "A  NEXT STAGE", 6);
  } else
    centered(148,
             full       ? "SHELVES FULL!  L UNDO"
             : held < 0 ? "A PICK   L UNDO   START MENU"
             : space(cursor / 3) < 0 && cursor / 3 != held / 3
                 ? "FULL SHELF    B CANCEL"
                 : "A DROP    B CANCEL",
             full       ? 5
             : held < 0 ? 3
                        : 6);
}
void play(void) {
  REG(0) = 128;
  REG(0x204) = 0x4317;
  REG(0x84) = 128;
  REG(0x80) = 0xaa77;
  REG(0x82) = 2;
  volatile uint16_t *pal = (volatile uint16_t *)0x05000000;
  for (unsigned i = 0; i < sizeof palette / 2; i++)
    pal[i] = palette[i];
  prepare_shelves();
  init();
  REG(0x102) = 0x83;
  unsigned short last = REG(0x100);
  int old = 0, page = 0, repeat = 0, tick = 0, dirty = 1;
  for (;;) {
    if (dirty) {
      draw(tick);
      page ^= 1;
      copy_screen(frame, (void *)(0x06000000 + page * 0xa000));
      dirty = 0;
    }
    while (REG(6) >= 160) {
    }
    while (REG(6) < 160) {
    }
    REG(0) = 0x404 | (page << 4);
    unsigned short now = REG(0x100);
    int frames = ((unsigned short)(now - last) + 137) / 274;
    last = now;
    if (frames < 1)
      frames = 1;
    int keys = ~REG(0x130) & 1023, press = keys & ~old;
    old = keys;
    int pad = keys & (UP | DOWN | LEFT | RIGHT);
    if (!pad || (pad & press))
      repeat = 16;
    else if (state == PLAY && (repeat -= frames) <= 0) {
      press |= pad;
      repeat = 6;
    }
    tick = (tick + 1) % 60;
    if (state == TITLE && (tick == 0 || tick == 36))
      dirty = 1;
    if (flash && (state == PLAY || state == WIN)) {
      int before = flash;
      flash = flash > frames ? flash - frames : 0;
      if (before > 12 && flash <= 12)
        tone(1849);
      if (before > 6 && flash <= 6)
        tone(1912);
      dirty = 1;
    }
    if (press) {
      input(press);
      dirty = 1;
    }
  }
}
