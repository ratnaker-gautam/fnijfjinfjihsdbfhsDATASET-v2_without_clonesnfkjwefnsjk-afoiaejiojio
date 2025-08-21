//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20
#define CELL_SIZE 10
#define BLACK 0
#define WHITE 1

void print_grid(int grid[WIDTH][HEIGHT]) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (grid[j][i] == BLACK) {
        printf("X");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

void update_grid(int grid[WIDTH][HEIGHT]) {
  int next_grid[WIDTH][HEIGHT];
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int neighbors = 0;
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (i + k >= 0 && i + k < HEIGHT && j + l >= 0 && j + l < WIDTH && (k != 0 || l != 0)) {
            neighbors += grid[j + l][i + k];
          }
        }
      }
      if (grid[j][i] == BLACK) {
        if (neighbors == 2 || neighbors == 3) {
          next_grid[j][i] = BLACK;
        } else {
          next_grid[j][i] = WHITE;
        }
      } else {
        if (neighbors == 3) {
          next_grid[j][i] = BLACK;
        } else {
          next_grid[j][i] = WHITE;
        }
      }
    }
  }
  memcpy(grid, next_grid, sizeof(int) * WIDTH * HEIGHT);
}

int main() {
  int grid[WIDTH][HEIGHT];
  srand(time(NULL));
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (rand() % 2) {
        grid[j][i] = BLACK;
      } else {
        grid[j][i] = WHITE;
      }
    }
  }
  while (1) {
    print_grid(grid);
    update_grid(grid);
    sleep(1);
  }
  return 0;
}