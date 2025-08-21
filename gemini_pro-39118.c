//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 9
#define BOX_SIZE 3

// Sudoku grid
int grid[GRID_SIZE][GRID_SIZE];

// Function to print the Sudoku grid
void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%2d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Function to check if a number can be placed in a cell
int is_safe(int row, int col, int num) {
  // Check row
  for (int i = 0; i < GRID_SIZE; i++) {
    if (grid[row][i] == num) {
      return 0;
    }
  }

  // Check column
  for (int i = 0; i < GRID_SIZE; i++) {
    if (grid[i][col] == num) {
      return 0;
    }
  }

  // Check box
  int box_row = row / BOX_SIZE;
  int box_col = col / BOX_SIZE;
  for (int i = box_row * BOX_SIZE; i < box_row * BOX_SIZE + BOX_SIZE; i++) {
    for (int j = box_col * BOX_SIZE; j < box_col * BOX_SIZE + BOX_SIZE; j++) {
      if (grid[i][j] == num) {
        return 0;
      }
    }
  }

  return 1;
}

// Function to solve the Sudoku puzzle
int solve_sudoku() {
  // Start from the top-left cell
  int row = 0;
  int col = 0;

  // Keep track of whether the puzzle has been solved
  int solved = 0;

  while (!solved) {
    // If the current cell is already filled, move to the next cell
    if (grid[row][col] != 0) {
      if (col < GRID_SIZE - 1) {
        col++;
      } else {
        row++;
        col = 0;
      }
    }

    // If the current cell is empty, try to fill it with a valid number
    else {
      for (int num = 1; num <= GRID_SIZE; num++) {
        if (is_safe(row, col, num)) {
          grid[row][col] = num;

          // If the puzzle has been solved, stop searching
          if (row == GRID_SIZE - 1 && col == GRID_SIZE - 1) {
            solved = 1;
            break;
          }

          // If the puzzle has not been solved, move to the next cell
          else {
            if (col < GRID_SIZE - 1) {
              col++;
            } else {
              row++;
              col = 0;
            }
          }
        }
      }

      // If no valid number can be found for the current cell, backtrack
      if (!solved) {
        grid[row][col] = 0;
        if (col > 0) {
          col--;
        } else {
          row--;
          if (row >= 0) {
            col = GRID_SIZE - 1;
          }
        }
      }
    }
  }

  return solved;
}

// Function to generate a random Sudoku puzzle
void generate_sudoku() {
  // Initialize the grid with zeros
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = 0;
    }
  }

  // Randomly fill some cells with numbers
  srand(time(NULL));
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if (rand() % 2 == 0) {
        int num = rand() % GRID_SIZE + 1;
        if (is_safe(i, j, num)) {
          grid[i][j] = num;
        }
      }
    }
  }
}

int main() {
  // Generate a random Sudoku puzzle
  generate_sudoku();

  // Print the original puzzle
  printf("Original puzzle:\n");
  print_grid();

  // Solve the puzzle
  if (solve_sudoku()) {
    printf("Solved puzzle:\n");
    print_grid();
  } else {
    printf("Puzzle could not be solved.\n");
  }

  return 0;
}