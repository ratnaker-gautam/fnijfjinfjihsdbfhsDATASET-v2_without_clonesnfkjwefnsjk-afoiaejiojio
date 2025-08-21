//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

#define ROWS 20
#define COLS 20
#define ALIVE '*'
#define DEAD ' '

char grid[ROWS][COLS];
int neighbor_counts[ROWS][COLS];

void init_grid() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      grid[i][j] = (rand() % 2 == 0) ? ALIVE : DEAD;
    }
  }
}

void print_grid() {
  printf("\n");
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%c", grid[i][j]);
    }
    printf("\n");
  }
  printf("\n");
}

void count_neighbors() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      neighbor_counts[i][j] = 0;
      for (int m = -1; m <= 1; m++) {
        for (int n = -1; n <= 1; n++) {
          if (m == 0 && n == 0) continue;
          int row = (i + m + ROWS) % ROWS;
          int col = (j + n + COLS) % COLS;
          if (grid[row][col] == ALIVE) neighbor_counts[i][j]++;
        }
      }
    }
  }
}

void evolve() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      int count = neighbor_counts[i][j];
      if (grid[i][j] == ALIVE) {
        if (count < 2 || count > 3) grid[i][j] = DEAD;
      } else {
        if (count == 3) grid[i][j] = ALIVE;
      }
    }
  }
}

int main() {
  init_grid();
  print_grid();

  for (int i = 0; i < 100; i++) {
    count_neighbors();
    evolve();
    print_grid();
  }

  return 0;
}