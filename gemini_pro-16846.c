//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int grid[HEIGHT][WIDTH];

void initialise_grid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = rand() % 2;
    }
  }
}

void print_grid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", grid[i][j] ? '#' : ' ');
    }
    printf("\n");
  }
}

int count_neighbours(int x, int y) {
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
  int new_grid[HEIGHT][WIDTH];
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int neighbours = count_neighbours(i, j);
      if (grid[i][j]) {
        new_grid[i][j] = (neighbours == 2 || neighbours == 3);
      } else {
        new_grid[i][j] = (neighbours == 3);
      }
    }
  }
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = new_grid[i][j];
    }
  }
}

int main() {
  srand(time(NULL));
  initialise_grid();
  while (1) {
    print_grid();
    update_grid();
    usleep(100000);
  }
  return 0;
}