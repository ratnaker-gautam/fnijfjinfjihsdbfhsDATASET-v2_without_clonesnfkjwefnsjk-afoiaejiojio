//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20
#define PERCOLATION_THRESHOLD 0.592746

// Board state
typedef enum { EMPTY, FILLED, BLOCKED } cell_state;
cell_state grid[GRID_SIZE][GRID_SIZE];

// Function to initialize the grid with random values
void initialize_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = (rand() % 100 < PERCOLATION_THRESHOLD * 100) ? FILLED : EMPTY;
    }
  }
}

// Function to print the grid
void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      switch (grid[i][j]) {
        case EMPTY:
          printf(" ");
          break;
        case FILLED:
          printf(".");
          break;
        case BLOCKED:
          printf("#");
          break;
      }
    }
    printf("\n");
  }
}

// Function to check if the system percolates
int check_percolation() {
  // Initialize a visited array to keep track of visited cells
  int visited[GRID_SIZE][GRID_SIZE];
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      visited[i][j] = 0;
    }
  }

  // Start from the top row and perform a depth-first search to check for a path to the bottom row
  for (int i = 0; i < GRID_SIZE; i++) {
    if (grid[0][i] == FILLED) {
      if (dfs(i, 0, visited)) {
        return 1;
      }
    }
  }

  return 0;
}

// Depth-first search function to check for a path to the bottom row
int dfs(int x, int y, int visited[GRID_SIZE][GRID_SIZE]) {
  // Mark the current cell as visited
  visited[y][x] = 1;

  // Check if the current cell is at the bottom row
  if (y == GRID_SIZE - 1) {
    return 1;
  }

  // Check if there is a path to the bottom row through adjacent cells
  if (x > 0 && grid[y][x - 1] == FILLED && !visited[y][x - 1]) {
    if (dfs(x - 1, y, visited)) {
      return 1;
    }
  }
  if (x < GRID_SIZE - 1 && grid[y][x + 1] == FILLED && !visited[y][x + 1]) {
    if (dfs(x + 1, y, visited)) {
      return 1;
    }
  }
  if (y > 0 && grid[y - 1][x] == FILLED && !visited[y - 1][x]) {
    if (dfs(x, y - 1, visited)) {
      return 1;
    }
  }
  if (y < GRID_SIZE - 1 && grid[y + 1][x] == FILLED && !visited[y + 1][x]) {
    if (dfs(x, y + 1, visited)) {
      return 1;
    }
  }

  return 0;
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the grid with random values
  initialize_grid();

  // Print the initial grid
  printf("Initial grid:\n");
  print_grid();

  // Check if the system percolates
  int percolates = check_percolation();

  // Print the final grid
  printf("\nFinal grid:\n");
  print_grid();

  // Print the result
  printf("\nThe system %s percolate.\n", percolates ? "does" : "does not");

  return 0;
}