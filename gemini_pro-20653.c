//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 6
#define COLS 7

int board[ROWS][COLS];

void initBoard() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      board[i][j] = 0;
    }
  }
}

void printBoard() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }
}

int checkWin() {
  // Check rows
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS - 3; j++) {
      if (board[i][j] != 0 && board[i][j] == board[i][j + 1] && board[i][j] == board[i][j + 2] && board[i][j] == board[i][j + 3]) {
        return board[i][j];
      }
    }
  }

  // Check columns
  for (int i = 0; i < ROWS - 3; i++) {
    for (int j = 0; j < COLS; j++) {
      if (board[i][j] != 0 && board[i][j] == board[i + 1][j] && board[i][j] == board[i + 2][j] && board[i][j] == board[i + 3][j]) {
        return board[i][j];
      }
    }
  }

  // Check diagonals
  for (int i = 0; i < ROWS - 3; i++) {
    for (int j = 0; j < COLS - 3; j++) {
      if (board[i][j] != 0 && board[i][j] == board[i + 1][j + 1] && board[i][j] == board[i + 2][j + 2] && board[i][j] == board[i + 3][j + 3]) {
        return board[i][j];
      }
    }
  }

  for (int i = 0; i < ROWS - 3; i++) {
    for (int j = 3; j < COLS; j++) {
      if (board[i][j] != 0 && board[i][j] == board[i + 1][j - 1] && board[i][j] == board[i + 2][j - 2] && board[i][j] == board[i + 3][j - 3]) {
        return board[i][j];
      }
    }
  }

  return 0;
}

int main() {
  initBoard();

  int player = 1;
  int winner = 0;

  while (winner == 0) {
    printBoard();

    int col;
    printf("Player %d, choose a column (0-6): ", player);
    scanf("%d", &col);

    // Check if the column is full
    if (board[0][col] != 0) {
      printf("Column is full. Try again.\n");
      continue;
    }

    // Drop the piece into the column
    int row = ROWS - 1;
    while (board[row][col] != 0) {
      row--;
    }
    board[row][col] = player;

    // Check if the player has won
    winner = checkWin();

    // Switch players
    player = 3 - player;
  }

  printBoard();

  if (winner == 1) {
    printf("Player 1 wins!\n");
  } else if (winner == 2) {
    printf("Player 2 wins!\n");
  } else {
    printf("Draw!\n");
  }

  return 0;
}