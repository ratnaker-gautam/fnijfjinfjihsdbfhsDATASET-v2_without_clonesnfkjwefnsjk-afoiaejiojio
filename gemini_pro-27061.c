//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 20

int grid[ROWS][COLS];

void init_grid() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      grid[i][j] = rand() % 2;
    }
  }
}

void print_grid() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%d", grid[i][j]);
    }
    printf("\n");
  }
}

int count_neighbors(int x, int y) {
  int count = 0;
  for (int i = x - 1; i <= x + 1; i++) {
    for (int j = y - 1; j <= y + 1; j++) {
      if (i >= 0 && i < ROWS && j >= 0 && j < COLS && !(i == x && j == y) && grid[i][j]) {
        count++;
      }
    }
  }
  return count;
}

void update_grid() {
  int new_grid[ROWS][COLS];
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      int neighbors = count_neighbors(i, j);
      if (grid[i][j]) {
        if (neighbors == 2 || neighbors == 3) {
          new_grid[i][j] = 1;
        } else {
          new_grid[i][j] = 0;
        }
      } else {
        if (neighbors == 3) {
          new_grid[i][j] = 1;
        } else {
          new_grid[i][j] = 0;
        }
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
  srand(time(NULL));
  init_grid();
  print_grid();
  while (1) {
    update_grid();
    print_grid();
    sleep(1);
  }
  return 0;
}