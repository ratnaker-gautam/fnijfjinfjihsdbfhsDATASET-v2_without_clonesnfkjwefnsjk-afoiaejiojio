//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define ROWS 20
#define COLS 20
#define GENERATIONS 100
#define LIVING(x) ((x) == '*')
#define DEAD(x) ((x) == ' ')
#define TOGGLE(x) ((x) == '*' ? ' ' : '*')
#define COUNT(r, c) \
  (LIVING(grid[(r - 1 + ROWS) % ROWS][(c - 1 + COLS) % COLS]) + \
   LIVING(grid[(r - 1 + ROWS) % ROWS][c]) + \
   LIVING(grid[(r - 1 + ROWS) % ROWS][(c + 1 + COLS) % COLS]) + \
   LIVING(grid[r][(c - 1 + COLS) % COLS]) + \
   LIVING(grid[r][(c + 1 + COLS) % COLS]) + \
   LIVING(grid[(r + 1 + ROWS) % ROWS][(c - 1 + COLS) % COLS]) + \
   LIVING(grid[(r + 1 + ROWS) % ROWS][c]) + \
   LIVING(grid[(r + 1 + ROWS) % ROWS][(c + 1 + COLS) % COLS]));
char grid[ROWS][COLS];
void init_grid() {
  int i, j;
  srand(time(NULL));
  for (i = 0; i < ROWS; i++) {
    for (j = 0; j < COLS; j++) {
      grid[i][j] = (rand() % 10) ? DEAD(' ') : LIVING('*');
    }
  }
}
void print_grid() {
  int i, j;
  for (i = 0; i < ROWS; i++) {
    for (j = 0; j < COLS; j++) {
      printf("%c", grid[i][j]);
    }
    printf("\n");
  }
}
void update_grid() {
  char new_grid[ROWS][COLS];
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      int count = COUNT(i, j);
      if (LIVING(grid[i][j])) {
        new_grid[i][j] = (count == 2 || count == 3) ? LIVING('*') : DEAD(' ');
      } else {
        new_grid[i][j] = (count == 3) ? LIVING('*') : DEAD(' ');
      }
    }
  }
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      grid[i][j] = new_grid[i][j];
    }
  }
}
int main() {
  init_grid();
  print_grid();
  for (int i = 0; i < GENERATIONS; i++) {
    update_grid();
    print_grid();
    printf("\n");
  }
  return 0;
}