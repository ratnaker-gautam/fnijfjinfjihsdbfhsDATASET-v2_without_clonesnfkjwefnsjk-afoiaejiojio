//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CELLS 20

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create a 2D array of cells
  int cells[MAX_CELLS][MAX_CELLS] = {0};

  // Initialize the cells
  for (int r = 0; r < MAX_CELLS; r++) {
    for (int c = 0; c < MAX_CELLS; c++) {
      cells[r][c] = rand() % 2;
    }
  }

  // Print the cells
  for (int r = 0; r < MAX_CELLS; r++) {
    for (int c = 0; c < MAX_CELLS; c++) {
      printf("%d ", cells[r][c]);
    }
    printf("\n");
  }

  // Simulate the game of life
  for (int t = 0; t < 10; t++) {
    // Calculate the number of neighbors for each cell
    for (int r = 0; r < MAX_CELLS; r++) {
      for (int c = 0; c < MAX_CELLS; c++) {
        int neighbors = 0;
        for (int dr = -1; dr <= 1; dr++) {
          for (int dc = -1; dc <= 1; dc++) {
            if (cells[r + dr][c + dc] && cells[r + dr][c + dc] != cells[r][c]) {
              neighbors++;
            }
          }
        }
        cells[r][c] = neighbors == 2 ? 1 : 0;
      }
    }

    // Print the cells
    for (int r = 0; r < MAX_CELLS; r++) {
      for (int c = 0; c < MAX_CELLS; c++) {
        printf("%d ", cells[r][c]);
      }
      printf("\n");
    }
  }

  return 0;
}