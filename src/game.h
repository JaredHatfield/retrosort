#include <stdint.h>
enum {
  A = 1,
  B = 2,
  SELECT = 4,
  START = 8,
  RIGHT = 16,
  LEFT = 32,
  UP = 64,
  DOWN = 128,
  R = 256,
  L = 512
};
enum { TITLE, PLAY, HELP, PAUSE, WIN, LEVELS = 3 };
typedef struct {
  uint8_t slot[27], back[27];
  int moves;
} Board;
extern Board board;
extern int state, level, cursor, held, flash, match;
void init(void);
void begin(int n);
void input(int key);
void tone(int pitch);
int space(int shelf);
