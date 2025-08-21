//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Grid dimensions
#define WIDTH 20
#define HEIGHT 20

// Probability of a cell being open
#define P 0.5

// Types of cells
typedef enum {
  CLOSED,
  OPEN
} cell_t;

// Grid of cells
cell_t grid[WIDTH][HEIGHT];

// Array of visited cells
int visited[WIDTH][HEIGHT];

// Function to initialize the grid
void init_grid() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      grid[i][j] = (rand() < (RAND_MAX * P)) ? OPEN : CLOSED;
      visited[i][j] = 0;
    }
  }
}

// Function to print the grid
void print_grid() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      printf("%c", grid[i][j] == OPEN ? 'O' : 'X');
    }
    printf("\n");
  }
}

// Function to check if a cell is open
int is_open(int x, int y) {
  return grid[x][y] == OPEN;
}

// Function to check if a cell has been visited
int is_visited(int x, int y) {
  return visited[x][y] == 1;
}

// Function to mark a cell as visited
void mark_visited(int x, int y) {
  visited[x][y] = 1;
}

// Function to perform a depth-first search from a given cell
int dfs(int x, int y) {
  if (!is_open(x, y) || is_visited(x, y)) {
    return 0;
  }

  mark_visited(x, y);

  // Check if we have reached the bottom of the grid
  if (y == HEIGHT - 1) {
    return 1;
  }

  // Recursively explore соседние cells
  int result = dfs(x, y + 1);
  if (result) {
    return 1;
  }

  result = dfs(x - 1, y);
  if (result) {
    return 1;
  }

  result = dfs(x + 1, y);
  if (result) {
    return 1;
  }

  return 0;
}

// Function to check if there is a path from the top to the bottom of the grid
int has_path() {
  for (int i = 0; i < WIDTH; i++) {
    if (dfs(i, 0)) {
      return 1;
    }
  }

  return 0;
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the grid
  init_grid();

  // Print the grid
  print_grid();

  // Check if there is a path from the top to the bottom of the grid
  if (has_path()) {
    printf("There is a path from the top to the bottom of the grid.\n");
  } else {
    printf("There is no path from the top to the bottom of the grid.\n");
  }

  return 0;
}