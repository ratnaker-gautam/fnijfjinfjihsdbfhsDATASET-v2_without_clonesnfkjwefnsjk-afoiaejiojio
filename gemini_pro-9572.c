//GEMINI-pro DATASET v1.0 Category: Educational ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of rows and columns in the grid
#define ROWS 5
#define COLS 5

// Define the possible states of a cell
#define EMPTY 0
#define WALL  1
#define START 2
#define END   3

// Create a grid of cells
int grid[ROWS][COLS];

// Initialize the grid
void init_grid() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      grid[i][j] = EMPTY;
    }
  }
}

// Print the grid
void print_grid() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      switch (grid[i][j]) {
        case EMPTY: printf(" "); break;
        case WALL:  printf("#"); break;
        case START: printf("S"); break;
        case END:   printf("E"); break;
      }
    }
    printf("\n");
  }
}

// Generate a random maze
void generate_maze() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create a stack to store the cells that have been visited
  int stack[ROWS * COLS];
  int top = 0;

  // Start at the start cell
  int row = 0;
  int col = 0;
  grid[row][col] = START;

  // While the stack is not empty
  while (top > 0) {
    // Pop the top cell from the stack
    row = stack[top--];
    col = stack[top--];

    // If the cell is not a wall
    if (grid[row][col] != WALL) {
      // Mark the cell as visited
      grid[row][col] = WALL;

      // Push the neighboring cells onto the stack
      if (row > 0 && grid[row - 1][col] == EMPTY) {
        stack[++top] = row - 1;
        stack[++top] = col;
      }
      if (row < ROWS - 1 && grid[row + 1][col] == EMPTY) {
        stack[++top] = row + 1;
        stack[++top] = col;
      }
      if (col > 0 && grid[row][col - 1] == EMPTY) {
        stack[++top] = row;
        stack[++top] = col - 1;
      }
      if (col < COLS - 1 && grid[row][col + 1] == EMPTY) {
        stack[++top] = row;
        stack[++top] = col + 1;
      }
    }
  }

  // Set the end cell
  grid[ROWS - 1][COLS - 1] = END;
}

// Find the path from the start cell to the end cell
int find_path(int row, int col) {
  // If the cell is the end cell, return true
  if (grid[row][col] == END) {
    return 1;
  }

  // If the cell is a wall, return false
  if (grid[row][col] == WALL) {
    return 0;
  }

  // Mark the cell as visited
  grid[row][col] = WALL;

  // Recursively search the neighboring cells
  int found = 0;
  if (row > 0 && find_path(row - 1, col)) {
    found = 1;
  }
  if (row < ROWS - 1 && find_path(row + 1, col)) {
    found = 1;
  }
  if (col > 0 && find_path(row, col - 1)) {
    found = 1;
  }
  if (col < COLS - 1 && find_path(row, col + 1)) {
    found = 1;
  }

  // If a path was found, return true
  if (found) {
    return 1;
  }

  // If no path was found, return false
  return 0;
}

// Main function
int main() {
  // Initialize the grid
  init_grid();

  // Generate the maze
  generate_maze();

  // Print the maze
  print_grid();

  // Find the path from the start cell to the end cell
  int found = find_path(0, 0);

  // If a path was found, print it
  if (found) {
    printf("Path found!\n");
  } else {
    printf("No path found.\n");
  }

  return 0;
}