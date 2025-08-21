//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>

// The 9x9 Sudoku puzzle
int puzzle[9][9] = {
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

// The 9x9 Sudoku puzzle solution
int solution[9][9] = {
  {5, 3, 4, 6, 7, 8, 9, 1, 2},
  {6, 7, 2, 1, 9, 5, 3, 4, 8},
  {1, 9, 8, 3, 4, 2, 5, 6, 7},
  {8, 5, 9, 7, 6, 1, 4, 2, 3},
  {4, 2, 6, 8, 5, 3, 7, 9, 1},
  {7, 1, 3, 9, 2, 4, 8, 5, 6},
  {9, 6, 1, 5, 3, 7, 2, 8, 4},
  {2, 8, 7, 4, 1, 9, 6, 3, 5},
  {3, 4, 5, 2, 8, 6, 1, 7, 9}
};

// Prints the Sudoku puzzle
void print_puzzle(int puzzle[9][9]) {
  for (int i = 0; i < 9; i++) {
    for (int j = 0; j < 9; j++) {
      printf("%d ", puzzle[i][j]);
    }
    printf("\n");
  }
}

// Checks if the Sudoku puzzle is solved
int is_solved(int puzzle[9][9]) {
  for (int i = 0; i < 9; i++) {
    for (int j = 0; j < 9; j++) {
      if (puzzle[i][j] != solution[i][j]) {
        return 0;
      }
    }
  }
  return 1;
}

// Solves the Sudoku puzzle using a recursive backtracking algorithm
int solve_sudoku(int puzzle[9][9]) {
  // Find an empty cell
  int row, col;
  for (row = 0; row < 9; row++) {
    for (col = 0; col < 9; col++) {
      if (puzzle[row][col] == 0) {
        goto found;
      }
    }
  }
  return 1; // No empty cells, puzzle is solved

found:
  // Try all possible values for the empty cell
  for (int value = 1; value <= 9; value++) {
    // Check if the value is valid
    if (is_valid(puzzle, row, col, value)) {
      // Set the value and recursively solve the puzzle
      puzzle[row][col] = value;
      if (solve_sudoku(puzzle)) {
        return 1; // Puzzle solved
      }
      // If the puzzle is not solved, reset the value
      puzzle[row][col] = 0;
    }
  }
  return 0; // No valid values for the empty cell
}

// Checks if a value is valid for a given cell
int is_valid(int puzzle[9][9], int row, int col, int value) {
  // Check if the value is already present in the row
  for (int i = 0; i < 9; i++) {
    if (puzzle[row][i] == value) {
      return 0;
    }
  }

  // Check if the value is already present in the column
  for (int i = 0; i < 9; i++) {
    if (puzzle[i][col] == value) {
      return 0;
    }
  }

  // Check if the value is already present in the 3x3 box
  int box_row = row / 3;
  int box_col = col / 3;
  for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
    for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
      if (puzzle[i][j] == value) {
        return 0;
      }
    }
  }

  return 1; // Value is valid
}

int main() {
  // Print the original puzzle
  printf("Original puzzle:\n");
  print_puzzle(puzzle);

  // Solve the puzzle
  if (solve_sudoku(puzzle)) {
    // Print the solved puzzle
    printf("\nSolved puzzle:\n");
    print_puzzle(puzzle);
  } else {
    // Puzzle could not be solved
    printf("\nPuzzle could not be solved.\n");
  }

  return 0;
}