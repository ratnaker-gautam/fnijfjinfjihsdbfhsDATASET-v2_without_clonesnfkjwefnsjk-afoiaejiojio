//GEMINI-pro DATASET v1.0 Category: Pattern printing ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

// Define the number of rows and columns in the grid
#define NUM_ROWS 10
#define NUM_COLS 10

// Define the characters used to represent the different states of a cell
#define CELL_EMPTY ' '
#define CELL_FILLED 'X'

// Define the directions in which a cell can spread
#define DIR_UP    0
#define DIR_DOWN  1
#define DIR_LEFT  2
#define DIR_RIGHT 3

// Define the probability of a cell spreading in a given direction
#define PROB_SPREAD 0.5

// Create a grid of cells
char grid[NUM_ROWS][NUM_COLS];

// Initialize the grid to be empty
void init_grid() {
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      grid[i][j] = CELL_EMPTY;
    }
  }
}

// Set a cell to be filled
void set_cell(int row, int col) {
  if (row >= 0 && row < NUM_ROWS && col >= 0 && col < NUM_COLS) {
    grid[row][col] = CELL_FILLED;
  }
}

// Get the state of a cell
char get_cell(int row, int col) {
  if (row >= 0 && row < NUM_ROWS && col >= 0 && col < NUM_COLS) {
    return grid[row][col];
  } else {
    return CELL_EMPTY;
  }
}

// Spread a cell in a given direction
void spread_cell(int row, int col, int dir) {
  if (row >= 0 && row < NUM_ROWS && col >= 0 && col < NUM_COLS) {
    if (grid[row][col] == CELL_EMPTY) {
      if (drand48() < PROB_SPREAD) {
        grid[row][col] = CELL_FILLED;
        spread_cell(row, col, dir);
      }
    }
  }
}

// Update the grid based on the current state of the cells
void update_grid() {
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      if (grid[i][j] == CELL_FILLED) {
        spread_cell(i, j, DIR_UP);
        spread_cell(i, j, DIR_DOWN);
        spread_cell(i, j, DIR_LEFT);
        spread_cell(i, j, DIR_RIGHT);
      }
    }
  }
}

// Print the grid to the console
void print_grid() {
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      printf("%c", grid[i][j]);
    }
    printf("\n");
  }
}

// Main function
int main() {
  // Initialize the grid
  init_grid();

  // Set some cells to be filled
  set_cell(0, 0);
  set_cell(0, 9);
  set_cell(9, 0);
  set_cell(9, 9);

  // Update the grid
  update_grid();

  // Print the grid
  print_grid();

  return 0;
}