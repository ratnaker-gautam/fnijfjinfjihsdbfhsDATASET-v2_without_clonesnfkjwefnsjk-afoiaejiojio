//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the grid size
#define GRID_SIZE 10

// Define the number of iterations
#define ITERATIONS 1000

// Create a 2D array to represent the grid
int grid[GRID_SIZE][GRID_SIZE];

// Function to initialize the grid
void initialize_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      // Set each cell to be closed initially
      grid[i][j] = 0;
    }
  }
}

// Function to open a cell
void open_cell(int x, int y) {
  // Check if the cell is already open
  if (grid[x][y] == 1) {
    return;
  }

  // Open the cell
  grid[x][y] = 1;

  // Check if the cell is adjacent to any other open cells
  if (x > 0 && grid[x - 1][y] == 1) {
    // Connect the cell to the open cell above it
    grid[x - 1][y] = 2;
  }
  if (x < GRID_SIZE - 1 && grid[x + 1][y] == 1) {
    // Connect the cell to the open cell below it
    grid[x + 1][y] = 2;
  }
  if (y > 0 && grid[x][y - 1] == 1) {
    // Connect the cell to the open cell to the left of it
    grid[x][y - 1] = 2;
  }
  if (y < GRID_SIZE - 1 && grid[x][y + 1] == 1) {
    // Connect the cell to the open cell to the right of it
    grid[x][y + 1] = 2;
  }
}

// Function to check if the grid percolates
int check_percolation() {
  // Check if there is a path of open cells from the top to the bottom of the grid
  for (int i = 0; i < GRID_SIZE; i++) {
    if (grid[i][0] == 2) {
      return 1;
    }
  }

  return 0;
}

// Function to print the grid
void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      // Print the state of each cell
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the grid
  initialize_grid();

  // Open a random number of cells
  for (int i = 0; i < ITERATIONS; i++) {
    // Get a random cell
    int x = rand() % GRID_SIZE;
    int y = rand() % GRID_SIZE;

    // Open the cell
    open_cell(x, y);
  }

  // Check if the grid percolates
  int percolates = check_percolation();

  // Print the grid
  print_grid();

  // Print whether or not the grid percolates
  if (percolates) {
    printf("The grid percolates.\n");
  } else {
    printf("The grid does not percolate.\n");
  }

  return 0;
}