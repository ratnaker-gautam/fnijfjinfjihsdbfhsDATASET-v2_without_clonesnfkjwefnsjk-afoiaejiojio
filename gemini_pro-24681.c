//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 25

int grid[HEIGHT][WIDTH];

void init_grid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = 0;
    }
  }
}

void print_grid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", grid[i][j] ? '#' : '.');
    }
    printf("\n");
  }
}

int count_neighbors(int x, int y) {
  int count = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0) continue;
      int nx = (x + i + WIDTH) % WIDTH;
      int ny = (y + j + HEIGHT) % HEIGHT;
      count += grid[ny][nx];
    }
  }
  return count;
}

void update_grid() {
  int new_grid[HEIGHT][WIDTH];
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int count = count_neighbors(i, j);
      new_grid[i][j] = (count == 3 || (count == 2 && grid[i][j]));
    }
  }
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = new_grid[i][j];
    }
  }
}

int main() {
  init_grid();
  grid[10][10] = 1;
  grid[10][11] = 1;
  grid[10][12] = 1;
  grid[11][11] = 1;

  while (1) {
    print_grid();
    update_grid();
    sleep(1);
  }

  return 0;
}