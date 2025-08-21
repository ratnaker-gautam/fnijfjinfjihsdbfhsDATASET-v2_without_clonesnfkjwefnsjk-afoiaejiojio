//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

int grid[HEIGHT][WIDTH];  // 0 = dead, 1 = alive
int nextgrid[HEIGHT][WIDTH];

// Initialize the grid with random values
void initGrid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = rand() % 2;
    }
  }
}

// Print the grid to the console
void printGrid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", grid[i][j] ? '#' : '.');
    }
    printf("\n");
  }
}

// Update the grid to the next generation
void updateGrid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int numNeighbors = 0;

      // Count the number of alive neighbors
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (i + k >= 0 && i + k < HEIGHT && j + l >= 0 && j + l < WIDTH &&
              (k != 0 || l != 0) && grid[i + k][j + l]) {
            numNeighbors++;
          }
        }
      }

      // Apply the rules of the Game of Life
      if (grid[i][j]) {
        nextgrid[i][j] = (numNeighbors == 2 || numNeighbors == 3);
      } else {
        nextgrid[i][j] = (numNeighbors == 3);
      }
    }
  }

  // Copy the next generation grid to the current grid
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = nextgrid[i][j];
    }
  }
}

int main() {
  srand(time(NULL));

  initGrid();
  printGrid();

  while (1) {
    updateGrid();
    printGrid();

    // Sleep for 100 milliseconds
    usleep(100000);
  }

  return 0;
}