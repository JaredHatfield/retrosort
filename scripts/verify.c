#include "game.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
void tone(int pitch) {}
int main(void) {
  FILE *solutions = fopen("scripts/solutions.txt", "r");
  assert(solutions);
  init();
  for (int n = 0; n < LEVELS; n++) {
    input(A);
    assert(state == PLAY && level == n);
    int counts[10] = {0};
    for (int i = 0; i < 27; i++) {
      assert(board.slot[i] <= 9 && board.back[i] <= 9);
      counts[board.slot[i]]++;
      counts[board.back[i]]++;
    }
    for (int i = 1; i < 10; i++)
      assert(counts[i] % 3 == 0);
    while (state == PLAY) {
      int from, to;
      assert(fscanf(solutions, "%d%d", &from, &to) == 2);
      assert(from >= 0 && from < 27 && to >= 0 && to < 9);
      Board before = board;
      cursor = from;
      input(A);
      assert(held == from);
      cursor = 3 * to;
      input(A);
      assert(board.moves == before.moves + 1);
      if (state == PLAY) {
        input(L);
        assert(memcmp(&before, &board, sizeof board) == 0);
        cursor = from;
        input(A);
        cursor = 3 * to;
        input(A);
      }
    }
    assert(state == WIN);
    for (int i = 0; i < 27; i++)
      assert(!board.slot[i] && !board.back[i]);
  }
  input(A);
  assert(state == TITLE);
  fclose(solutions);
}
