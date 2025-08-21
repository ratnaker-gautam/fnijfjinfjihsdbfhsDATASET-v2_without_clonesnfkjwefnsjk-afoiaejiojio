//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Grid dimensions
#define WIDTH 20
#define HEIGHT 20

// Probability of a cell being open
#define P 0.5

// Data structure to represent the grid
typedef struct {
  int open; // Is the cell open?
  int visited; // Has the cell been visited?
} Cell;

// Function to initialize the grid
void init_grid(Cell grid[HEIGHT][WIDTH]) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j].open = (rand() < (RAND_MAX * P));
      grid[i][j].visited = 0;
    }
  }
}

// Function to print the grid
void print_grid(Cell grid[HEIGHT][WIDTH]) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", grid[i][j].open ? 'O' : 'X');
    }
    printf("\n");
  }
}

// Function to check if a cell is open
int is_open(Cell grid[HEIGHT][WIDTH], int i, int j) {
  return grid[i][j].open;
}

// Function to mark a cell as visited
void visit(Cell grid[HEIGHT][WIDTH], int i, int j) {
  grid[i][j].visited = 1;
}

// Function to check if a cell has been visited
int has_been_visited(Cell grid[HEIGHT][WIDTH], int i, int j) {
  return grid[i][j].visited;
}

// Function to check if a cell is part of the percolating cluster
int is_percolating(Cell grid[HEIGHT][WIDTH], int i, int j) {
  return grid[i][j].visited && (i == 0 || j == 0 || i == HEIGHT - 1 || j == WIDTH - 1);
}

// Function to perform a depth-first search starting from a given cell
void dfs(Cell grid[HEIGHT][WIDTH], int i, int j) {
  if (i < 0 || i >= HEIGHT || j < 0 || j >= WIDTH || has_been_visited(grid, i, j) || !is_open(grid, i, j)) {
    return;
  }

  visit(grid, i, j);

  // Recursively visit the neighboring cells
  dfs(grid, i - 1, j);
  dfs(grid, i + 1, j);
  dfs(grid, i, j - 1);
  dfs(grid, i, j + 1);
}

// Function to check if the grid percolates
int percolates(Cell grid[HEIGHT][WIDTH]) {
  // Initialize the visited array
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j].visited = 0;
    }
  }

  // Perform a depth-first search starting from the top row
  for (int j = 0; j < WIDTH; j++) {
    if (is_open(grid, 0, j)) {
      dfs(grid, 0, j);
    }
  }

  // Check if any of the cells in the bottom row have been visited
  for (int j = 0; j < WIDTH; j++) {
    if (is_percolating(grid, HEIGHT - 1, j)) {
      return 1;
    }
  }

  // The grid does not percolate
  return 0;
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the grid
  Cell grid[HEIGHT][WIDTH];
  init_grid(grid);

  // Print the grid
  printf("Initial grid:\n");
  print_grid(grid);

  // Check if the grid percolates
  int does_percolate = percolates(grid);

  // Print the result
  printf("Does the grid percolate? %s\n", does_percolate ? "Yes" : "No");

  return 0;
}