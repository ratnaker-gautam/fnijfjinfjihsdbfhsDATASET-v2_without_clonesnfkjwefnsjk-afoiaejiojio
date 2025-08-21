//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 24

char grid[HEIGHT][WIDTH];
int neighbours[HEIGHT][WIDTH];

void init_grid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = rand() % 2;
    }
  }
}

void count_neighbours() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      neighbours[i][j] = 0;
      for (int di = -1; di <= 1; di++) {
        for (int dj = -1; dj <= 1; dj++) {
          if (di == 0 && dj == 0) {
            continue;
          }
          int ni = (i + di + HEIGHT) % HEIGHT;
          int nj = (j + dj + WIDTH) % WIDTH;
          neighbours[i][j] += grid[ni][nj];
        }
      }
    }
  }
}

void update_grid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (grid[i][j] == 1 && (neighbours[i][j] == 2 || neighbours[i][j] == 3)) {
        grid[i][j] = 1;
      } else if (grid[i][j] == 0 && neighbours[i][j] == 3) {
        grid[i][j] = 1;
      } else {
        grid[i][j] = 0;
      }
    }
  }
}

void print_grid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", grid[i][j] ? 'o' : ' ');
    }
    printf("\n");
  }
}

int main() {
  init_grid();
  count_neighbours();
  update_grid();
  print_grid();
  return 0;
}