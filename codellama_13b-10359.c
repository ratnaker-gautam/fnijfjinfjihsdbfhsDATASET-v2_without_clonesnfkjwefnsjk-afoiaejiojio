//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 10
#define NUM_ITERATIONS 100

typedef struct {
  int x;
  int y;
  int is_alive;
} Cell;

void init_grid(Cell grid[GRID_SIZE][GRID_SIZE]) {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j].x = i;
      grid[i][j].y = j;
      grid[i][j].is_alive = 0;
    }
  }
}

void print_grid(Cell grid[GRID_SIZE][GRID_SIZE]) {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if (grid[i][j].is_alive) {
        printf("X");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

void update_grid(Cell grid[GRID_SIZE][GRID_SIZE]) {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      int alive_neighbors = 0;
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (k != 0 || l != 0) {
            int x = (i + k + GRID_SIZE) % GRID_SIZE;
            int y = (j + l + GRID_SIZE) % GRID_SIZE;
            if (grid[x][y].is_alive) {
              alive_neighbors++;
            }
          }
        }
      }
      if (grid[i][j].is_alive) {
        if (alive_neighbors < 2) {
          grid[i][j].is_alive = 0;
        } else if (alive_neighbors > 3) {
          grid[i][j].is_alive = 0;
        }
      } else {
        if (alive_neighbors == 3) {
          grid[i][j].is_alive = 1;
        }
      }
    }
  }
}

int main() {
  Cell grid[GRID_SIZE][GRID_SIZE];
  init_grid(grid);

  for (int i = 0; i < NUM_ITERATIONS; i++) {
    print_grid(grid);
    update_grid(grid);
    printf("\n");
  }

  return 0;
}