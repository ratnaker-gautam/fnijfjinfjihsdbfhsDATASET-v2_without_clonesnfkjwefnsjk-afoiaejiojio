//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: surprised
#include <stdio.h>

#define WIDTH 50
#define HEIGHT 50

int main() {
  int i, j, alive = 0;
  char grid[WIDTH][HEIGHT] = {{0}};

  // Initialize the grid with random alive cells
  for (i = 0; i < WIDTH; i++) {
    for (j = 0; j < HEIGHT; j++) {
      if (rand() % 2) {
        grid[i][j] = 1;
        alive++;
      }
    }
  }

  // Print the initial grid
  for (i = 0; i < WIDTH; i++) {
    for (j = 0; j < HEIGHT; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }

  // Game loop
  for (int generation = 0; generation < 100; generation++) {
    // Update alive cells
    for (i = 0; i < WIDTH; i++) {
      for (j = 0; j < HEIGHT; j++) {
        if (grid[i][j] == 1) {
          // Check if the cell is alive and has 2 or three alive neighbors
          int alive_neighbors = 0;
          for (int k = -1; k <= 1; k++) {
            for (int l = -1; l <= 1; l++) {
              if (k == 0 || l == 0) continue;
              if (grid[i + k][j + l] == 1) alive_neighbors++;
            }
          }

          // If the cell is alive and has 2 or three alive neighbors, keep it alive
          if (alive_neighbors >= 2 && alive_neighbors <= 3) grid[i][j] = 1;
          // If the cell is alive and has less than 2 alive neighbors, die
          else if (alive_neighbors < 2) grid[i][j] = 0;
          // If the cell is dead and has 3 alive neighbors, come to life
          else if (alive_neighbors == 3) grid[i][j] = 1;
          // Otherwise, stay dead
        }
      }
    }

    // Print the current grid
    for (i = 0; i < WIDTH; i++) {
      for (j = 0; j < HEIGHT; j++) {
        printf("%d ", grid[i][j]);
      }
      printf("\n");
    }
  }

  return 0;
}