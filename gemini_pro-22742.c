//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>

#define GRID_SIZE 9

// Cyberpunk-style colors and effects
#define RED "\033[0;31m"
#define GREEN "\033[0;32m"
#define YELLOW "\033[0;33m"
#define BLUE "\033[0;34m"
#define MAGENTA "\033[0;35m"
#define CYAN "\033[0;36m"
#define RESET "\033[0m"

// Forward declarations
int is_valid_move(int grid[GRID_SIZE][GRID_SIZE], int row, int col, int num);
void print_grid(int grid[GRID_SIZE][GRID_SIZE]);
int solve_sudoku(int grid[GRID_SIZE][GRID_SIZE]);

int main() {
  // Initialize the Sudoku grid
  int grid[GRID_SIZE][GRID_SIZE] = {
    {5, 3, 0, 0, 7, 0, 0, 0, 0},
    {6, 0, 0, 1, 9, 5, 0, 0, 0},
    {0, 9, 8, 0, 0, 0, 0, 6, 0},
    {8, 0, 0, 0, 6, 0, 0, 0, 3},
    {4, 0, 0, 8, 0, 3, 0, 0, 1},
    {7, 0, 0, 0, 2, 0, 0, 0, 6},
    {0, 6, 0, 0, 0, 0, 2, 8, 0},
    {0, 0, 0, 4, 1, 9, 0, 0, 5},
    {0, 0, 0, 0, 8, 0, 0, 7, 9}
  };

  // Print the initial grid
  printf("Initial grid:\n");
  print_grid(grid);

  // Solve the Sudoku puzzle
  int solved = solve_sudoku(grid);

  // Print the solved grid
  if (solved) {
    printf("\nSolved grid:\n");
    print_grid(grid);
  } else {
    printf("\nPuzzle could not be solved.\n");
  }

  return 0;
}

// Checks if a move is valid for a given cell in the Sudoku grid
int is_valid_move(int grid[GRID_SIZE][GRID_SIZE], int row, int col, int num) {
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

  // Check 3x3 subgrid
  int subgrid_row = row / 3;
  int subgrid_col = col / 3;

  for (int i = 3 * subgrid_row; i < 3 * subgrid_row + 3; i++) {
    for (int j = 3 * subgrid_col; j < 3 * subgrid_col + 3; j++) {
      if (grid[i][j] == num) {
        return 0;
      }
    }
  }

  return 1;
}

// Prints the Sudoku grid to the console
void print_grid(int grid[GRID_SIZE][GRID_SIZE]) {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if (grid[i][j] == 0) {
        printf(GREEN "  " RESET);
      } else {
        printf(RED "%2d" RESET, grid[i][j]);
      }

      if ((j + 1) % 3 == 0) {
        printf(" | ");
      }
    }

    printf("\n");

    if ((i + 1) % 3 == 0) {
      printf("---+---+---\n");
    }
  }
}

// Solves the Sudoku puzzle using a backtracking algorithm
int solve_sudoku(int grid[GRID_SIZE][GRID_SIZE]) {
  int row, col;

  // Find an empty cell
  for (row = 0; row < GRID_SIZE; row++) {
    for (col = 0; col < GRID_SIZE; col++) {
      if (grid[row][col] == 0) {
        goto found_empty_cell;
      }
    }
  }
  return 1; // No empty cells found, puzzle is solved

found_empty_cell:

  // Try all possible numbers for the empty cell
  for (int num = 1; num <= GRID_SIZE; num++) {
    // Check if the move is valid
    if (is_valid_move(grid, row, col, num)) {
      // Make the move
      grid[row][col] = num;

      // Recursively solve the puzzle
      if (solve_sudoku(grid)) {
        return 1; // Puzzle solved successfully
      }

      // Backtrack if the puzzle could not be solved with this move
      grid[row][col] = 0;
    }
  }

  return 0; // No solution found
}