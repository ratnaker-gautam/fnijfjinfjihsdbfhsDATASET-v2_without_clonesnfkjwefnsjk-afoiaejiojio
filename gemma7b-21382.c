//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: careful
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 20

void game_of_life(int **grid, int size) {
  for (int r = 0; r < size; r++) {
    for (int c = 0; c < size; c++) {
      int neighbors = 0;
      // Check the neighbors
      for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {
          if (r + dr >= 0 && r + dr < size && c + dc >= 0 && c + dc < size) {
            if (grid[r + dr][c + dc] == 1) {
              neighbors++;
            }
          }
        }
      }
      // Apply the rules
      if (grid[r][c] == 0 && neighbors == 3) {
        grid[r][c] = 1;
      } else if (grid[r][c] == 1 && (neighbors < 2 || neighbors > 3)) {
        grid[r][c] = 0;
      }
    }
  }
}

int main() {
  int size = MAX_SIZE;
  int **grid = (int **)malloc(size * sizeof(int *));
  for (int r = 0; r < size; r++) {
    grid[r] = (int *)malloc(size * sizeof(int));
  }

  // Initialize the grid
  grid[0][0] = 1;
  grid[0][1] = 1;
  grid[1][0] = 1;
  grid[1][1] = 1;

  // Play the game for 10 generations
  for (int gen = 0; gen < 10; gen++) {
    game_of_life(grid, size);
  }

  // Print the final grid
  for (int r = 0; r < size; r++) {
    for (int c = 0; c < size; c++) {
      printf("%d ", grid[r][c]);
    }
    printf("\n");
  }

  // Free the memory
  for (int r = 0; r < size; r++) {
    free(grid[r]);
  }
  free(grid);

  return 0;
}