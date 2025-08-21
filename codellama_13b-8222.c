//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: scientific
// Game of Life in C

#include <stdio.h>

#define GRID_SIZE 100

typedef struct {
  int x;
  int y;
  int alive;
} cell_t;

void print_grid(cell_t grid[GRID_SIZE][GRID_SIZE]) {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%d ", grid[i][j].alive);
    }
    printf("\n");
  }
}

void update_grid(cell_t grid[GRID_SIZE][GRID_SIZE]) {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      int alive_neighbors = 0;
      for (int x = -1; x <= 1; x++) {
        for (int y = -1; y <= 1; y++) {
          if (i + x >= 0 && i + x < GRID_SIZE && j + y >= 0 && j + y < GRID_SIZE) {
            alive_neighbors += grid[i + x][j + y].alive;
          }
        }
      }
      if (alive_neighbors == 3 || (alive_neighbors == 2 && grid[i][j].alive)) {
        grid[i][j].alive = 1;
      } else {
        grid[i][j].alive = 0;
      }
    }
  }
}

int main() {
  cell_t grid[GRID_SIZE][GRID_SIZE];
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j].alive = 0;
    }
  }

  // Initialize grid with random values
  srand(time(NULL));
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j].alive = rand() % 2;
    }
  }

  // Print initial grid
  print_grid(grid);

  // Update grid for 100 generations
  for (int i = 0; i < 100; i++) {
    update_grid(grid);
    printf("Generation %d\n", i);
    print_grid(grid);
  }

  return 0;
}