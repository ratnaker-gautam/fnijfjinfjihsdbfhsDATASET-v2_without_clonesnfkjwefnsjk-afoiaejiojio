//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DENSITY 0.5
#define DROPS 1000

int main() {
  int grid[ROWS][COLS];
  int i, j, count = 0;
  int topRow = 0;
  int bottomRow = ROWS - 1;

  // Initialize grid with walls
  for (i = 0; i < ROWS; i++) {
    for (j = 0; j < COLS; j++) {
      grid[i][j] = 1;
    }
  }

  // Open walls at top and bottom
  grid[0][0] = 0;
  grid[0][COLS - 1] = 0;
  grid[ROWS - 1][0] = 0;
  grid[ROWS - 1][COLS - 1] = 0;

  // Percolate water through the grid
  for (i = 0; i < DROPS; i++) {
    int x = rand() % COLS;
    int y = rand() % ROWS;

    if (grid[y][x] == 1) {
      count++;
      grid[y][x] = 0;

      if (y > topRow) {
        topRow = y;
      }

      if (y < bottomRow) {
        bottomRow = y;
      }
    }
  }

  // Print the grid
  for (i = topRow; i <= bottomRow; i++) {
    for (j = 0; j < COLS; j++) {
      if (grid[i][j] == 1) {
        printf("#");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }

  printf("Total water drops: %d\n", count);

  return 0;
}