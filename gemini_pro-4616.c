//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 24

char grid[HEIGHT][WIDTH];

void init_grid() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      grid[y][x] = rand() % 2;
    }
  }
}

void print_grid() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      printf("%c", grid[y][x] ? '#' : '.');
    }
    printf("\n");
  }
}

int count_neighbors(int x, int y) {
  int count = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0) {
        continue;
      }
      int nx = (x + i + WIDTH) % WIDTH;
      int ny = (y + j + HEIGHT) % HEIGHT;
      count += grid[ny][nx];
    }
  }
  return count;
}

void update_grid() {
  char new_grid[HEIGHT][WIDTH];
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      int neighbors = count_neighbors(x, y);
      new_grid[y][x] = (grid[y][x] && neighbors == 2) || neighbors == 3;
    }
  }
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      grid[y][x] = new_grid[y][x];
    }
  }
}

int main() {
  init_grid();

  while (1) {
    system("clear");
    print_grid();
    update_grid();
    usleep(100000);
  }

  return 0;
}