//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int grid[WIDTH][HEIGHT];

void init() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      grid[i][j] = rand() % 2;
    }
  }
}

void print() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      printf("%c", grid[i][j] ? '*' : ' ');
    }
    printf("\n");
  }
}

// The "rules" of the "game"
int next(int x, int y) {
  int neighbors = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0) continue;
      if (x + i < 0 || x + i >= WIDTH || y + j < 0 || y + j >= HEIGHT) continue;
      neighbors += grid[x + i][y + j];
    }
  }
  return neighbors == 3 || (neighbors == 2 && grid[x][y]);
}

int main() {
  srand(time(NULL));
  init();
  while (1) {
    // Initialize the next generation grid
    int next_grid[WIDTH][HEIGHT];
    for (int i = 0; i < WIDTH; i++) {
      for (int j = 0; j < HEIGHT; j++) {
        next_grid[i][j] = next(i, j);
      }
    }
    // Copy the next generation grid to the current generation grid
    for (int i = 0; i < WIDTH; i++) {
      for (int j = 0; j < HEIGHT; j++) {
        grid[i][j] = next_grid[i][j];
      }
    }
    print();
    printf("\n");
    // Sleep for a bit to slow down the animation
    usleep(100000);
  }
  return 0;
}