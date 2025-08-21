//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 24
#define ALIVE '#'
#define DEAD '.'

char grid[HEIGHT][WIDTH];
int generation;

void init_grid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = (rand() % 2) ? ALIVE : DEAD;
    }
  }
}

void print_grid() {
  printf("Generation: %d\n", generation);
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", grid[i][j]);
    }
    printf("\n");
  }
}

int count_neighbors(int x, int y) {
  int count = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0) continue;
      if (x + i >= 0 && x + i < HEIGHT && y + j >= 0 && y + j < WIDTH) {
        count += (grid[x + i][y + j] == ALIVE);
      }
    }
  }
  return count;
}

void update_grid() {
  char next_grid[HEIGHT][WIDTH];
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int neighbors = count_neighbors(i, j);
      if (grid[i][j] == ALIVE) {
        next_grid[i][j] = (neighbors == 2 || neighbors == 3) ? ALIVE : DEAD;
      } else {
        next_grid[i][j] = (neighbors == 3) ? ALIVE : DEAD;
      }
    }
  }
  memcpy(grid, next_grid, sizeof(grid));
  generation++;
}

int main() {
  init_grid();
  print_grid();
  while (1) {
    update_grid();
    print_grid();
    getchar();
  }
  return 0;
}