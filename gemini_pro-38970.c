//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define BOARD_SIZE 9

// Function to print the Sudoku board
void print_board(int board[BOARD_SIZE][BOARD_SIZE]) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }
}

// Function to check if a number is valid in a given cell
bool is_valid(int board[BOARD_SIZE][BOARD_SIZE], int row, int col, int num) {
  // Check row
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[row][i] == num) {
      return false;
    }
  }

  // Check column
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][col] == num) {
      return false;
    }
  }

  // Check 3x3 box
  int box_row = row / 3;
  int box_col = col / 3;
  for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
    for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
      if (board[i][j] == num) {
        return false;
      }
    }
  }

  return true;
}

// Function to solve the Sudoku board
bool solve_sudoku(int board[BOARD_SIZE][BOARD_SIZE]) {
  // Find an empty cell
  int row, col;
  for (row = 0; row < BOARD_SIZE; row++) {
    for (col = 0; col < BOARD_SIZE; col++) {
      if (board[row][col] == 0) {
        goto found;
      }
    }
  }
  return true;  // All cells are filled

found:
  // Try all possible numbers
  for (int num = 1; num <= BOARD_SIZE; num++) {
    if (is_valid(board, row, col, num)) {
      board[row][col] = num;

      // Recursively solve the rest of the board
      if (solve_sudoku(board)) {
        return true;
      } else {
        // If the recursive call failed, reset the cell to 0
        board[row][col] = 0;
      }
    }
  }

  return false;  // No valid number found for this cell
}

// Function to generate a random Sudoku puzzle
void generate_puzzle(int board[BOARD_SIZE][BOARD_SIZE]) {
  // Set all cells to 0
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = 0;
    }
  }

  // Randomly fill some cells
  srand(time(NULL));
  for (int i = 0; i < BOARD_SIZE * BOARD_SIZE / 2;) {
    int row = rand() % BOARD_SIZE;
    int col = rand() % BOARD_SIZE;
    int num = rand() % BOARD_SIZE + 1;

    if (is_valid(board, row, col, num)) {
      board[row][col] = num;
      i++;
    }
  }
}

int main() {
  // Declare the Sudoku board
  int board[BOARD_SIZE][BOARD_SIZE];

  // Generate a random Sudoku puzzle
  generate_puzzle(board);

  // Print the original puzzle
  printf("Original puzzle:\n");
  print_board(board);

  // Solve the puzzle
  if (solve_sudoku(board)) {
    // Print the solved puzzle
    printf("\nSolved puzzle:\n");
    print_board(board);
  } else {
    printf("No solution found!\n");
    return 1;
  }
  return 0;
}