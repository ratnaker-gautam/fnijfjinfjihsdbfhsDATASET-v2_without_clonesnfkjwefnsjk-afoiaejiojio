//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 9

int board[BOARD_SIZE][BOARD_SIZE];

int main() {
  // Initialize the board with zeros.
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = 0;
    }
  }

  // Read the puzzle from the input file.
  FILE *puzzle = fopen("puzzle.txt", "r");
  if (puzzle == NULL) {
    printf("Error opening puzzle file.\n");
    return 1;
  }

  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      fscanf(puzzle, "%d", &board[i][j]);
    }
  }

  fclose(puzzle);

  // Print the initial board.
  printf("Initial board:\n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }

  // Solve the puzzle.
  if (solve_sudoku(board)) {
    // Print the solved board.
    printf("Solved board:\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
      for (int j = 0; j < BOARD_SIZE; j++) {
        printf("%d ", board[i][j]);
      }
      printf("\n");
    }
  } else {
    printf("No solution found.\n");
  }

  return 0;
}

int solve_sudoku(int board[][BOARD_SIZE]) {
  // Find an empty cell.
  int row, col;
  if (!find_empty_cell(board, &row, &col)) {
    // No empty cells left, puzzle is solved.
    return 1;
  }

  // Try all possible values for the empty cell.
  for (int value = 1; value <= BOARD_SIZE; value++) {
    // Check if the value is valid.
    if (is_valid(board, row, col, value)) {
      // Set the value in the cell.
      board[row][col] = value;

      // Recursively solve the rest of the puzzle.
      if (solve_sudoku(board)) {
        return 1;
      }

      // If the recursive call fails, reset the cell to zero.
      board[row][col] = 0;
    }
  }

  // No valid values found for the empty cell, puzzle is unsolvable.
  return 0;
}

int find_empty_cell(int board[][BOARD_SIZE], int *row, int *col) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == 0) {
        *row = i;
        *col = j;
        return 1;
      }
    }
  }

  return 0;
}

int is_valid(int board[][BOARD_SIZE], int row, int col, int value) {
  // Check if the value is already present in the row.
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[row][i] == value) {
      return 0;
    }
  }

  // Check if the value is already present in the column.
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][col] == value) {
      return 0;
    }
  }

  // Check if the value is already present in the 3x3 box.
  int box_row = row / 3;
  int box_col = col / 3;
  for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
    for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
      if (board[i][j] == value) {
        return 0;
      }
    }
  }

  // The value is valid.
  return 1;
}