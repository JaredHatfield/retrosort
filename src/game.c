#include "game.h"
// Three slots per shelf. The second string is the stock behind the front.
static const char levels[LEVELS][2][28] = {
    {"120110230330440550460560260", "000000000000000000000000000"},
    {"781770890990120230340450560", "000812000345000000660000000"},
    {"123234345456567678789891000", "129000000000000000000000000"}};
Board board;
static Board history[128];
static int count, head, previous;
int state, level, cursor, held, flash, match;

void begin(int n) {
  level = n;
  for (int i = 0; i < 27; i++) {
    board.slot[i] = levels[n][0][i] - '0';
    board.back[i] = levels[n][1][i] - '0';
  }
  board.moves = count = head = flash = cursor = 0;
  held = -1;
  state = PLAY;
}
void init(void) {
  begin(0);
  state = TITLE;
}
int space(int s) {
  for (int i = s * 3; i < s * 3 + 3; i++)
    if (!board.slot[i])
      return i;
  return -1;
}
static void reveal(int s) {
  int p = 3 * s;
  if (board.slot[p] || board.slot[p + 1] || board.slot[p + 2])
    return;
  for (int i = p; i < p + 3; i++) {
    board.slot[i] = board.back[i];
    board.back[i] = 0;
  }
}
static void drop(void) {
  int s = cursor / 3, p = s * 3, d = space(s);
  if (s == held / 3) {
    cursor = held;
    held = -1;
    return;
  }
  if (d < 0) {
    tone(900);
    return;
  }
  history[head] = board;
  head = (head + 1) % 128;
  if (count < 128)
    count++;
  board.moves++;
  int item = board.slot[held];
  board.slot[d] = item;
  board.slot[held] = 0;
  reveal(held / 3);
  held = -1;
  cursor = d;
  if (board.slot[p] != item || board.slot[p + 1] != item ||
      board.slot[p + 2] != item) {
    tone(1690);
    return;
  }
  for (int i = p; i < p + 3; i++)
    board.slot[i] = 0;
  reveal(s);
  flash = 18;
  match = s;
  tone(1798);
  for (int i = 0; i < 27; i++)
    if (board.slot[i])
      return;
  state = WIN;
}
void input(int k) {
  if (state == HELP) {
    if (k & (A | B | START | SELECT))
      state = previous;
    return;
  }
  if (k & SELECT) {
    previous = state;
    state = HELP;
    return;
  }
  if (state == TITLE || state == WIN) {
    if (k & (A | START)) {
      if (state == WIN && level == LEVELS - 1)
        init();
      else
        begin(state == TITLE ? 0 : level + 1);
      tone(1800);
    }
    return;
  }
  if (state == PAUSE) {
    if (k & R)
      begin(level);
    else if (k & L)
      init();
    else if (k & (START | B | A))
      state = PLAY;
    return;
  }
  if (k & START) {
    state = PAUSE;
    return;
  }
  if (k & B) {
    if (held >= 0) {
      cursor = held;
      held = -1;
    }
    return;
  }
  if (k & L) {
    if (count) {
      head = (head + 127) % 128;
      board = history[head];
      count--;
      held = -1;
      flash = 0;
      tone(1440);
    }
    return;
  }
  int step = held < 0 ? 1 : 3;
  int x = cursor % 9, y = cursor / 9;
  if (k & LEFT)
    x = (x + 9 - step) % 9;
  if (k & RIGHT)
    x = (x + step) % 9;
  if (k & UP)
    y = (y + 2) % 3;
  if (k & DOWN)
    y = (y + 1) % 3;
  cursor = y * 9 + x;
  if (k & A) {
    if (held >= 0)
      drop();
    else if (board.slot[cursor]) {
      held = cursor;
      tone(1735);
    } else
      tone(900);
  }
}
