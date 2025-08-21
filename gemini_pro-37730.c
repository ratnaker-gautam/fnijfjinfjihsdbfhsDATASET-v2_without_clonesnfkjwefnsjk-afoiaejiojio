//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: Alan Turing
// Alan Turing's Percolation Simulator

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define GRIDSIZE 20   // Size of the grid
#define P_THRESH 0.5  // Percolation threshold

// Grid
char grid[GRIDSIZE][GRIDSIZE];

// Function prototypes
void initGrid();
void printGrid();
int isPercolated();

int main() {
  // Seed random number generator
  srand(time(NULL));

  // Initialize grid
  initGrid();

  // Print grid
  printGrid();

  // Simulate percolation
  int numOpen = 0;
  while (!isPercolated() && numOpen < GRIDSIZE * GRIDSIZE) {
    // Open a random site
    int x = rand() % GRIDSIZE;
    int y = rand() % GRIDSIZE;
    if (grid[x][y] == '0') {
      grid[x][y] = '1';
      numOpen++;
    }

    // Print grid
    printGrid();
  }

  // Check if percolated
  if (isPercolated()) {
    printf("Percolated!\n");
  } else {
    printf("Not percolated.\n");
  }

  return 0;
}

// Initialize grid
void initGrid() {
  for (int i = 0; i < GRIDSIZE; i++) {
    for (int j = 0; j < GRIDSIZE; j++) {
      if ((double)rand() / RAND_MAX < P_THRESH) {
        grid[i][j] = '1';
      } else {
        grid[i][j] = '0';
      }
    }
  }
}

// Print grid
void printGrid() {
  for (int i = 0; i < GRIDSIZE; i++) {
    for (int j = 0; j < GRIDSIZE; j++) {
      printf("%c ", grid[i][j]);
    }
    printf("\n");
  }
  printf("\n");
}

// Check if percolated
int isPercolated() {
  // Check if there is a path from top to bottom
  for (int i = 0; i < GRIDSIZE; i++) {
    if (grid[i][0] == '1') {
      // Try all paths from the top row
      for (int j = 0; j < GRIDSIZE; j++) {
        if (grid[i][j] == '1') {
          // Follow the path down the grid
          for (int k = j + 1; k < GRIDSIZE; k++) {
            if (grid[i][k] == '0') {
              break;
            }
          }

          // If the path reaches the bottom, then the grid is percolated
          if (grid[i][GRIDSIZE - 1] == '1') {
            return 1;
          }
        }
      }
    }
  }

  // No path from top to bottom found
  return 0;
}