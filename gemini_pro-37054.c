//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

#define ALIVE '.'
#define DEAD ' '

int grid[WIDTH][HEIGHT];

void init_grid() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      grid[i][j] = DEAD;
    }
  }
}

void print_grid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      putchar(grid[j][i]);
    }
    putchar('\n');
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
      count += grid[nx][ny] == ALIVE;
    }
  }
  return count;
}

void update_grid() {
  int new_grid[WIDTH][HEIGHT];
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      int count = count_neighbors(i, j);
      if (grid[i][j] == ALIVE) {
        new_grid[i][j] = count == 2 || count == 3 ? ALIVE : DEAD;
      } else {
        new_grid[i][j] = count == 3 ? ALIVE : DEAD;
      }
    }
  }
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      grid[i][j] = new_grid[i][j];
    }
  }
}

int main() {
  init_grid();

  // Randomly set some cells to alive
  srand(time(NULL));
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      if (rand() % 10 == 0) {
        grid[i][j] = ALIVE;
      }
    }
  }

  while (1) {
    print_grid();
    update_grid();
    usleep(100000);
  }

  return 0;
}