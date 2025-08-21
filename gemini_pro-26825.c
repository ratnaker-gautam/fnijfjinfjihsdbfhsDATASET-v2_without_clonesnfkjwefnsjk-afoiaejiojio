//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Function to generate a random number between 0 and 1
double rand01() {
  return (double)rand() / RAND_MAX;
}

// Function to initialize the grid with random values
void init_grid(int grid[MAX_SIZE][MAX_SIZE], int size) {
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      grid[i][j] = rand01() < 0.5 ? 0 : 1;
    }
  }
}

// Function to print the grid
void print_grid(int grid[MAX_SIZE][MAX_SIZE], int size) {
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Function to check if a cell is open
int is_open(int grid[MAX_SIZE][MAX_SIZE], int x, int y, int size) {
  return x >= 0 && x < size && y >= 0 && y < size && grid[x][y] == 1;
}

// Function to perform a depth-first search to find a path from the top to the bottom of the grid
int dfs(int grid[MAX_SIZE][MAX_SIZE], int x, int y, int size) {
  // Check if the cell is open
  if (!is_open(grid, x, y, size)) {
    return 0;
  }

  // Mark the cell as visited
  grid[x][y] = 2;

  // Check if we have reached the bottom of the grid
  if (y == size - 1) {
    return 1;
  }

  // Recursively check the cells above, below, left, and right of the current cell
  return dfs(grid, x, y + 1, size) || dfs(grid, x, y - 1, size) || dfs(grid, x + 1, y, size) ||
         dfs(grid, x - 1, y, size);
}

// Function to run the percolation simulation
int main() {
  srand(time(NULL));

  // Create a grid of size MAX_SIZE
  int grid[MAX_SIZE][MAX_SIZE];

  // Initialize the grid with random values
  init_grid(grid, MAX_SIZE);

  // Print the grid
  printf("Initial grid:\n");
  print_grid(grid, MAX_SIZE);

  // Perform a depth-first search to find a path from the top to the bottom of the grid
  int path_found = dfs(grid, 0, 0, MAX_SIZE);

  // Print the result
  printf("Path found? %s\n", path_found ? "Yes" : "No");

  return 0;
}