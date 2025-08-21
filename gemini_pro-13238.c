//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the grid size
#define GRID_SIZE 10

// Define the probability of a cell being open
#define OPEN_PROBABILITY 0.5

// Define the types of cells
typedef enum {
  OPEN,
  CLOSED
} cell_type;

// Define the grid
cell_type grid[GRID_SIZE][GRID_SIZE];

// Define the stack
int stack[GRID_SIZE * GRID_SIZE];
int stack_top = 0;

// Define the directions
int dx[] = {0, 1, 0, -1};
int dy[] = {1, 0, -1, 0};

// Function to initialize the grid
void initialize_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = (rand() < RAND_MAX * OPEN_PROBABILITY) ? OPEN : CLOSED;
    }
  }
}

// Function to print the grid
void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%c", grid[i][j] == OPEN ? 'O' : 'X');
    }
    printf("\n");
  }
}

// Function to check if a cell is open
bool is_open(int x, int y) {
  return grid[x][y] == OPEN;
}

// Function to push a cell onto the stack
void push(int x, int y) {
  stack[stack_top++] = x * GRID_SIZE + y;
}

// Function to pop a cell from the stack
void pop(int *x, int *y) {
  int index = --stack_top;
  *x = index / GRID_SIZE;
  *y = index % GRID_SIZE;
}

// Function to perform depth-first search
void dfs(int x, int y) {
  push(x, y);
  while (stack_top > 0) {
    pop(&x, &y);
    for (int i = 0; i < 4; i++) {
      int nx = x + dx[i];
      int ny = y + dy[i];
      if (nx >= 0 && nx < GRID_SIZE && ny >= 0 && ny < GRID_SIZE && is_open(nx, ny)) {
        push(nx, ny);
      }
    }
  }
}

// Function to check if the grid percolates
bool does_percolate() {
  for (int i = 0; i < GRID_SIZE; i++) {
    if (is_open(i, 0)) {
      dfs(i, 0);
      if (is_open(i, GRID_SIZE - 1)) {
        return true;
      }
    }
  }
  return false;
}

int main() {
  // Initialize the grid
  initialize_grid();

  // Print the grid
  printf("Initial grid:\n");
  print_grid();

  // Perform depth-first search
  dfs(0, 0);

  // Print the grid
  printf("Grid after depth-first search:\n");
  print_grid();

  // Check if the grid percolates
  bool percolates = does_percolate();

  // Print the result
  printf("Does the grid percolate? %s\n", percolates ? "Yes" : "No");

  return 0;
}