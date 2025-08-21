//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 20

void draw_grid(int **grid, int size) {
  for (int r = 0; r < size; r++) {
    for (int c = 0; c < size; c++) {
      printf("%c ", grid[r][c] ? '#' : '.');
    }
    printf("\n");
  }
}

int main() {
  int size = MAX_SIZE;
  int **grid = (int**)malloc(size * sizeof(int*));
  for (int i = 0; i < size; i++) {
    grid[i] = (int*)malloc(size * sizeof(int));
  }

  // Initialize the grid
  for (int r = 0; r < size; r++) {
    for (int c = 0; c < size; c++) {
      grid[r][c] = 0;
    }
  }

  // Seed the grid with life
  grid[5][5] = 1;
  grid[5][6] = 1;
  grid[6][5] = 1;
  grid[6][6] = 1;

  // Simulate the game of life
  int generations = 0;
  while ( generations++ < 20) {
    draw_grid(grid, size);

    // Calculate the next generation
    int **next_grid = (int**)malloc(size * sizeof(int*));
    for (int i = 0; i < size; i++) {
      next_grid[i] = (int*)malloc(size * sizeof(int));
    }

    for (int r = 0; r < size; r++) {
      for (int c = 0; c < size; c++) {
        int neighbors = 0;
        for (int dr = -1; dr <= 1; dr++) {
          for (int dc = -1; dc <= 1; dc++) {
            if (r + dr >= 0 && r + dr < size && c + dc >= 0 && c + dc < size && grid[r + dr][c + dc] == 1) {
              neighbors++;
            }
          }
        }

        next_grid[r][c] = neighbors > 1 && neighbors < 4 ? 1 : 0;
      }
    }

    free(grid);
    grid = next_grid;
  }

  draw_grid(grid, size);

  free(grid);

  return 0;
}