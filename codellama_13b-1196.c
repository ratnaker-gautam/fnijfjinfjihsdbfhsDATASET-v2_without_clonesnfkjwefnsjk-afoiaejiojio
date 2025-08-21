//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100
#define RAND_MIN 0
#define RAND_MAX 100

int main() {
  int i, j, k;
  int grid[MAX_SIZE][MAX_SIZE];

  srand(time(NULL));

  // Initialize the grid with random values
  for (i = 0; i < MAX_SIZE; i++) {
    for (j = 0; j < MAX_SIZE; j++) {
      grid[i][j] = rand() % RAND_MAX + RAND_MIN;
    }
  }

  // Print the initial grid
  for (i = 0; i < MAX_SIZE; i++) {
    for (j = 0; j < MAX_SIZE; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }

  // Perform percolation
  while (1) {
    // Select a random cell
    i = rand() % MAX_SIZE;
    j = rand() % MAX_SIZE;

    // Check if the cell is already open
    if (grid[i][j] == 0) {
      continue;
    }

    // Open the cell
    grid[i][j] = 0;

    // Check if the grid is now percolated
    if (is_percolated(grid)) {
      printf("Percolation detected at (%d, %d)\n", i, j);
      break;
    }
  }

  return 0;
}

int is_percolated(int grid[MAX_SIZE][MAX_SIZE]) {
  int i, j;

  // Check if the top row is percolated
  for (j = 0; j < MAX_SIZE; j++) {
    if (grid[0][j] == 0) {
      return 1;
    }
  }

  // Check if the bottom row is percolated
  for (j = 0; j < MAX_SIZE; j++) {
    if (grid[MAX_SIZE - 1][j] == 0) {
      return 1;
    }
  }

  // Check if the left column is percolated
  for (i = 0; i < MAX_SIZE; i++) {
    if (grid[i][0] == 0) {
      return 1;
    }
  }

  // Check if the right column is percolated
  for (i = 0; i < MAX_SIZE; i++) {
    if (grid[i][MAX_SIZE - 1] == 0) {
      return 1;
    }
  }

  // Check if any of the 4 corners are percolated
  if (grid[0][0] == 0 || grid[MAX_SIZE - 1][0] == 0 || grid[0][MAX_SIZE - 1] == 0 || grid[MAX_SIZE - 1][MAX_SIZE - 1] == 0) {
    return 1;
  }

  return 0;
}