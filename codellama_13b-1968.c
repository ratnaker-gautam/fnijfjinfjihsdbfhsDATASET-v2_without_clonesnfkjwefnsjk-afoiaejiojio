//Code Llama-13B DATASET v1.0 Category: Sudoku solver ; Style: realistic
// SudokuSolver.c

#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 9
#define EMPTY_CELL 0
#define MIN_VALUE 1
#define MAX_VALUE 9

// Function prototypes
void printBoard(int board[][BOARD_SIZE]);
int isValid(int board[][BOARD_SIZE]);
int isSolved(int board[][BOARD_SIZE]);
void solve(int board[][BOARD_SIZE]);

int main() {
  int board[BOARD_SIZE][BOARD_SIZE] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0}
  };

  // Initialize the board
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = EMPTY_CELL;
    }
  }

  // Solve the board
  solve(board);

  // Print the solved board
  printBoard(board);

  return 0;
}

void printBoard(int board[][BOARD_SIZE]) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }
}

int isValid(int board[][BOARD_SIZE]) {
  // Check rows
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      for (int k = 0; k < BOARD_SIZE; k++) {
        if (board[i][j] == board[i][k] && j != k) {
          return 0;
        }
      }
    }
  }

  // Check columns
  for (int j = 0; j < BOARD_SIZE; j++) {
    for (int i = 0; i < BOARD_SIZE; i++) {
      for (int k = 0; k < BOARD_SIZE; k++) {
        if (board[i][j] == board[k][j] && i != k) {
          return 0;
        }
      }
    }
  }

  // Check 3x3 blocks
  for (int i = 0; i < BOARD_SIZE; i += 3) {
    for (int j = 0; j < BOARD_SIZE; j += 3) {
      for (int m = i; m < i + 3; m++) {
        for (int n = j; n < j + 3; n++) {
          for (int k = i; k < i + 3; k++) {
            for (int l = j; l < j + 3; l++) {
              if (board[m][n] == board[k][l] && m != k && n != l) {
                return 0;
              }
            }
          }
        }
      }
    }
  }

  return 1;
}

int isSolved(int board[][BOARD_SIZE]) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == EMPTY_CELL) {
        return 0;
      }
    }
  }
  return 1;
}

void solve(int board[][BOARD_SIZE]) {
  while (!isSolved(board)) {
    for (int i = 0; i < BOARD_SIZE; i++) {
      for (int j = 0; j < BOARD_SIZE; j++) {
        if (board[i][j] == EMPTY_CELL) {
          for (int k = MIN_VALUE; k <= MAX_VALUE; k++) {
            board[i][j] = k;
            if (isValid(board)) {
              solve(board);
              if (isSolved(board)) {
                return;
              }
            }
          }
          board[i][j] = EMPTY_CELL;
        }
      }
    }
  }
}