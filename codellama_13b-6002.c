//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: visionary
#include <stdio.h>
#include <stdlib.h>

#define MAX_ROWS 100
#define MAX_COLS 100

typedef struct {
  int alive;
  int x;
  int y;
} Cell;

Cell grid[MAX_ROWS][MAX_COLS];

int get_neighbors(int x, int y) {
  int count = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0) continue;
      if (grid[x + i][y + j].alive) count++;
    }
  }
  return count;
}

void update_grid() {
  for (int i = 0; i < MAX_ROWS; i++) {
    for (int j = 0; j < MAX_COLS; j++) {
      int neighbors = get_neighbors(i, j);
      if (grid[i][j].alive) {
        if (neighbors < 2) grid[i][j].alive = 0;
        else if (neighbors > 3) grid[i][j].alive = 0;
      } else {
        if (neighbors == 3) grid[i][j].alive = 1;
      }
    }
  }
}

void print_grid() {
  for (int i = 0; i < MAX_ROWS; i++) {
    for (int j = 0; j < MAX_COLS; j++) {
      if (grid[i][j].alive) printf("X");
      else printf(" ");
    }
    printf("\n");
  }
}

int main() {
  for (int i = 0; i < MAX_ROWS; i++) {
    for (int j = 0; j < MAX_COLS; j++) {
      grid[i][j].alive = 0;
      grid[i][j].x = i;
      grid[i][j].y = j;
    }
  }
  grid[MAX_ROWS / 2][MAX_COLS / 2].alive = 1;
  print_grid();
  for (int i = 0; i < 10; i++) {
    update_grid();
    print_grid();
  }
  return 0;
}