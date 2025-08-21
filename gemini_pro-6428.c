//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define WIDTH 80
#define HEIGHT 25

char grid[HEIGHT][WIDTH];
int neighbor_count[HEIGHT][WIDTH];

void init_grid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = '.';
    }
  }
}

void print_grid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", grid[i][j]);
    }
    printf("\n");
  }
}

void count_neighbors() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      neighbor_count[i][j] = 0;
      for (int di = -1; di <= 1; di++) {
        for (int dj = -1; dj <= 1; dj++) {
          if (di == 0 && dj == 0) {
            continue;
          }
          int ni = (i + di + HEIGHT) % HEIGHT;
          int nj = (j + dj + WIDTH) % WIDTH;
          if (grid[ni][nj] == '#') {
            neighbor_count[i][j]++;
          }
        }
      }
    }
  }
}

void update_grid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int n = neighbor_count[i][j];
      if (grid[i][j] == '#' && (n < 2 || n > 3)) {
        grid[i][j] = '.';
      } else if (grid[i][j] == '.' && n == 3) {
        grid[i][j] = '#';
      }
    }
  }
}

int main() {
  init_grid();
  print_grid();
  while (true) {
    count_neighbors();
    update_grid();
    print_grid();
    usleep(100000);
  }
  return 0;
}