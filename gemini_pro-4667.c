//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Grid dimensions
#define GRID_WIDTH 10
#define GRID_HEIGHT 10

// Probability of a cell being open
#define OPEN_PROBABILITY 0.5

// Cell states
#define OPEN 1
#define CLOSED 0

// Data structure to represent a grid of cells
struct grid {
  int cells[GRID_WIDTH][GRID_HEIGHT];
};

// Function to initialize the grid with random open/closed cells
void initialize_grid(struct grid *grid) {
  for (int i = 0; i < GRID_WIDTH; i++) {
    for (int j = 0; j < GRID_HEIGHT; j++) {
      grid->cells[i][j] = (rand() < RAND_MAX * OPEN_PROBABILITY) ? OPEN : CLOSED;
    }
  }
}

// Function to print the grid to the console
void print_grid(struct grid *grid) {
  for (int i = 0; i < GRID_WIDTH; i++) {
    for (int j = 0; j < GRID_HEIGHT; j++) {
      printf("%d ", grid->cells[i][j]);
    }
    printf("\n");
  }
}

// Function to check if a cell is open
int is_open(struct grid *grid, int x, int y) {
  if (x < 0 || x >= GRID_WIDTH || y < 0 || y >= GRID_HEIGHT) {
    return 0;  // Out of bounds cells are considered closed
  }
  return grid->cells[x][y] == OPEN;
}

// Function to perform a depth-first search (DFS) starting from a given cell
void dfs(struct grid *grid, int x, int y, int *visited) {
  if (!is_open(grid, x, y) || visited[x * GRID_WIDTH + y]) {
    return;
  }

  visited[x * GRID_WIDTH + y] = 1;

  // Recursively explore adjacent cells
  dfs(grid, x + 1, y, visited);
  dfs(grid, x - 1, y, visited);
  dfs(grid, x, y + 1, visited);
  dfs(grid, x, y - 1, visited);
}

// Function to check if there is a path of open cells from the top to the bottom of the grid
int has_percolation_path(struct grid *grid) {
  // Initialize visited array to keep track of visited cells
  int visited[GRID_WIDTH * GRID_HEIGHT];
  for (int i = 0; i < GRID_WIDTH * GRID_HEIGHT; i++) {
    visited[i] = 0;
  }

  // Perform DFS starting from each cell in the top row
  for (int i = 0; i < GRID_WIDTH; i++) {
    dfs(grid, i, 0, visited);
  }

  // Check if any cell in the bottom row was visited
  for (int i = 0; i < GRID_WIDTH; i++) {
    if (visited[i * GRID_WIDTH + (GRID_HEIGHT - 1)]) {
      return 1;
    }
  }

  return 0;
}

int main() {
  // Initialize the random seed
  srand(time(NULL));

  // Create a grid
  struct grid grid;

  // Initialize the grid with random open/closed cells
  initialize_grid(&grid);

  // Print the initial grid
  printf("Initial grid:\n");
  print_grid(&grid);

  // Check if there is a percolation path
  int has_path = has_percolation_path(&grid);

  // Print the result
  if (has_path) {
    printf("There is a percolation path from top to bottom.\n");
  } else {
    printf("There is no percolation path from top to bottom.\n");
  }

  return 0;
}