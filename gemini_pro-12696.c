//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the grid size
#define GRID_SIZE 10

// Define the probability of a cell being open
#define OPEN_PROBABILITY 0.5

// Define the number of iterations to run the simulation
#define ITERATIONS 1000

// Create a grid of cells
int grid[GRID_SIZE][GRID_SIZE];

// Initialize the grid
void initGrid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      // Generate a random number between 0 and 1
      double r = (double)rand() / (double)RAND_MAX;

      // If the random number is less than the open probability, then the cell is open
      if (r < OPEN_PROBABILITY) {
        grid[i][j] = 1;
      } else {
        grid[i][j] = 0;
      }
    }
  }
}

// Print the grid
void printGrid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Check if a cell is open
int isOpen(int i, int j) {
  if (i >= 0 && i < GRID_SIZE && j >= 0 && j < GRID_SIZE) {
    return grid[i][j] == 1;
  }
  return 0;
}

// Check if a cell is closed
int isClosed(int i, int j) {
  return !isOpen(i, j);
}

// Check if a cell is at the top of the grid
int isTop(int i) {
  return i == 0;
}

// Check if a cell is at the bottom of the grid
int isBottom(int i) {
  return i == GRID_SIZE - 1;
}

// Check if a cell is at the left of the grid
int isLeft(int j) {
  return j == 0;
}

// Check if a cell is at the right of the grid
int isRight(int j) {
  return j == GRID_SIZE - 1;
}

// Count the number of open cells in a row
int countOpenCellsInRow(int i) {
  int count = 0;
  for (int j = 0; j < GRID_SIZE; j++) {
    if (isOpen(i, j)) {
      count++;
    }
  }
  return count;
}

// Count the number of open cells in a column
int countOpenCellsInColumn(int j) {
  int count = 0;
  for (int i = 0; i < GRID_SIZE; i++) {
    if (isOpen(i, j)) {
      count++;
    }
  }
  return count;
}

// Check if there is a path from the top to the bottom of the grid
int hasPath() {
  // Start at the top of the grid
  int i = 0;
  int j = 0;

  // While we are not at the bottom of the grid
  while (!isBottom(i)) {
    // If the cell is open, then move down
    if (isOpen(i, j)) {
      i++;
    } else {
      // If the cell is closed, then move right or left
      if (isLeft(j)) {
        j++;
      } else if (isRight(j)) {
        j--;
      } else {
        // If we cannot move right or left, then there is no path
        return 0;
      }
    }
  }

  // If we reached the bottom of the grid, then there is a path
  return 1;
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the grid
  initGrid();

  // Print the grid
  printf("Initial grid:\n");
  printGrid();

  // Run the simulation
  for (int i = 0; i < ITERATIONS; i++) {
    // Get a random cell
    int i = rand() % GRID_SIZE;
    int j = rand() % GRID_SIZE;

    // Flip the cell
    grid[i][j] = !grid[i][j];

    // Print the grid
    printf("Grid after iteration %d:\n", i + 1);
    printGrid();

    // Check if there is a path from the top to the bottom of the grid
    if (hasPath()) {
      printf("A path has been found!\n");
      break;
    }
  }

  return 0;
}