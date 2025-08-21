//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

// Define the size of the Sudoku board
#define N 9

// Define the number of possible values for each cell
#define M N

// Define the data type for the Sudoku board
typedef int Sudoku[N][N];

// Define the data type for the list of possible values for each cell
typedef int Candidates[M];

// Print the Sudoku board
void print_sudoku(Sudoku board) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }
}

// Check if a value is valid for a given cell
int is_valid(Sudoku board, int row, int col, int value) {
  // Check if the value is already present in the row
  for (int i = 0; i < N; i++) {
    if (board[row][i] == value) {
      return 0;
    }
  }

  // Check if the value is already present in the column
  for (int j = 0; j < N; j++) {
    if (board[j][col] == value) {
      return 0;
    }
  }

  // Check if the value is already present in the 3x3 box
  int box_row = row / 3;
  int box_col = col / 3;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (board[box_row * 3 + i][box_col * 3 + j] == value) {
        return 0;
      }
    }
  }

  // The value is valid
  return 1;
}

// Find all possible values for a given cell
void find_candidates(Sudoku board, int row, int col, Candidates candidates) {
  // Initialize the list of candidates to the empty set
  for (int i = 0; i < M; i++) {
    candidates[i] = 0;
  }

  // Add all possible values to the list of candidates
  for (int value = 1; value <= M; value++) {
    if (is_valid(board, row, col, value)) {
      candidates[value - 1] = value;
    }
  }
}

// Solve the Sudoku puzzle using a backtracking algorithm
int solve_sudoku(Sudoku board) {
  // Find the first unassigned cell
  int row = -1;
  int col = -1;
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (board[i][j] == 0) {
        row = i;
        col = j;
        break;
      }
    }
    if (row != -1) {
      break;
    }
  }

  // If there are no unassigned cells, the puzzle is solved
  if (row == -1) {
    return 1;
  }

  // Find all possible values for the unassigned cell
  Candidates candidates;
  find_candidates(board, row, col, candidates);

  // Try all possible values for the unassigned cell
  for (int i = 0; i < M; i++) {
    if (candidates[i] != 0) {
      // Set the unassigned cell to the current value
      board[row][col] = candidates[i];

      // Recursively solve the Sudoku puzzle
      if (solve_sudoku(board)) {
        return 1;
      }

      // If the Sudoku puzzle cannot be solved with the current value, reset the unassigned cell to 0
      board[row][col] = 0;
    }
  }

  // The Sudoku puzzle cannot be solved
  return 0;
}

// Main function
int main() {
  // Define the Sudoku board
  Sudoku board = {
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

  // Solve the Sudoku puzzle
  if (solve_sudoku(board)) {
    // Print the solved Sudoku puzzle
    print_sudoku(board);
  } else {
    // The Sudoku puzzle cannot be solved
    printf("The Sudoku puzzle cannot be solved.\n");
  }

  return 0;
}