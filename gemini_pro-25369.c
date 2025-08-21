//GEMINI-pro DATASET v1.0 Category: Educational ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of rows and columns in the grid
#define ROWS 5
#define COLS 5

// Define the possible states of a cell
#define EMPTY 0
#define OCCUPIED 1

// Define the possible directions of movement
#define UP 0
#define DOWN 1
#define LEFT 2
#define RIGHT 3

// Create a grid of cells
int grid[ROWS][COLS];

// Create a list of available cells
int available_cells[ROWS * COLS];
int num_available_cells = ROWS * COLS;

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
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Get a random available cell
int get_random_available_cell() {
  int index = rand() % num_available_cells;
  int cell = available_cells[index];
  available_cells[index] = available_cells[num_available_cells - 1];
  num_available_cells--;
  return cell;
}

// Place a wall in a cell
void place_wall(int cell) {
  int row = cell / COLS;
  int col = cell % COLS;
  grid[row][col] = OCCUPIED;
}

// Generate a maze using the Wilson's algorithm
void generate_maze() {
  // Initialize the grid
  init_grid();

  // Create a list of available cells
  for (int i = 0; i < ROWS * COLS; i++) {
    available_cells[i] = i;
  }

  // Set the current cell to a random available cell
  int current_cell = get_random_available_cell();

  // While there are still available cells
  while (num_available_cells > 0) {
    // Get a random direction
    int direction = rand() % 4;

    // Get the соседняя ячейка in the chosen direction
    int соседняя_ячейка = -1;
    switch (direction) {
      case UP:
        соседняя_ячейка = current_cell - COLS;
        break;
      case DOWN:
        соседняя_ячейка = current_cell + COLS;
        break;
      case LEFT:
        соседняя_ячейка = current_cell - 1;
        break;
      case RIGHT:
        соседняя_ячейка = current_cell + 1;
        break;
    }

    // If the соседняя ячейка is available and not in the same row or column as the current cell
    if (соседняя_ячейка >= 0 && соседняя_ячейка < ROWS * COLS && grid[соседняя_ячейка / COLS][соседняя_ячейка % COLS] == EMPTY && (соседняя_ячейка / COLS != current_cell / COLS || соседняя_ячейка % COLS != current_cell % COLS)) {
      // Carve a passage between the current cell and the соседняя ячейка
      place_wall(current_cell);
      current_cell = соседняя_ячейка;
    } else {
      // If the соседняя ячейка is not available or is in the same row or column as the current cell, mark the current cell as visited
      place_wall(current_cell);
    }

    // Get a random available cell
    current_cell = get_random_available_cell();
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a maze
  generate_maze();

  // Print the maze
  print_grid();

  return 0;
}