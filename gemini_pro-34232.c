//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Grid dimensions
#define GRID_WIDTH 20
#define GRID_HEIGHT 20

// Probability of a cell being open
#define OPEN_PROBABILITY 0.5

// Types of cells
typedef enum {
  CLOSED,
  OPEN,
  VISITED
} cell_type;

// Grid of cells
cell_type grid[GRID_WIDTH][GRID_HEIGHT];

// Stack of cells to visit
cell_type stack[GRID_WIDTH * GRID_HEIGHT];
int stack_top = -1;

// Function to initialize the grid
void init_grid() {
  for (int i = 0; i < GRID_WIDTH; i++) {
    for (int j = 0; j < GRID_HEIGHT; j++) {
      grid[i][j] = CLOSED;
    }
  }
}

// Function to generate a random grid
void generate_grid() {
  for (int i = 0; i < GRID_WIDTH; i++) {
    for (int j = 0; j < GRID_HEIGHT; j++) {
      if (rand() % 100 < OPEN_PROBABILITY * 100) {
        grid[i][j] = OPEN;
      }
    }
  }
}

// Function to print the grid
void print_grid() {
  for (int i = 0; i < GRID_WIDTH; i++) {
    for (int j = 0; j < GRID_HEIGHT; j++) {
      switch (grid[i][j]) {
        case OPEN:
          printf("O");
          break;
        case CLOSED:
          printf("X");
          break;
        case VISITED:
          printf(".");
          break;
      }
    }
    printf("\n");
  }
}

// Function to push a cell onto the stack
void push(cell_type cell) {
  stack_top++;
  stack[stack_top] = cell;
}

// Function to pop a cell from the stack
cell_type pop() {
  if (stack_top == -1) {
    return CLOSED;
  }
  return stack[stack_top--];
}

// Function to check if a cell is valid
int is_valid(int x, int y) {
  return x >= 0 && x < GRID_WIDTH && y >= 0 && y < GRID_HEIGHT;
}

// Function to check if a cell is open
int is_open(int x, int y) {
  return is_valid(x, y) && grid[x][y] == OPEN;
}

// Function to perform a depth-first search on the grid
int dfs(int x, int y) {
  int count = 1;
  grid[x][y] = VISITED;
  push(grid[x][y]);

  while (stack_top != -1) {
    cell_type cell = pop();

    if (is_open(x, y - 1) && grid[x][y - 1] != VISITED) {
      count += dfs(x, y - 1);
    }
    if (is_open(x + 1, y) && grid[x + 1][y] != VISITED) {
      count += dfs(x + 1, y);
    }
    if (is_open(x, y + 1) && grid[x][y + 1] != VISITED) {
      count += dfs(x, y + 1);
    }
    if (is_open(x - 1, y) && grid[x - 1][y] != VISITED) {
      count += dfs(x - 1, y);
    }
  }

  return count;
}

// Function to find the largest cluster in the grid
int find_largest_cluster() {
  int max_cluster_size = 0;

  for (int i = 0; i < GRID_WIDTH; i++) {
    for (int j = 0; j < GRID_HEIGHT; j++) {
      if (grid[i][j] == OPEN) {
        int cluster_size = dfs(i, j);
        if (cluster_size > max_cluster_size) {
          max_cluster_size = cluster_size;
        }
      }
    }
  }

  return max_cluster_size;
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the grid
  init_grid();

  // Generate a random grid
  generate_grid();

  // Print the grid
  printf("Initial grid:\n");
  print_grid();

  // Find the largest cluster in the grid
  int largest_cluster_size = find_largest_cluster();

  // Print the largest cluster size
  printf("\nLargest cluster size: %d\n", largest_cluster_size);

  return 0;
}