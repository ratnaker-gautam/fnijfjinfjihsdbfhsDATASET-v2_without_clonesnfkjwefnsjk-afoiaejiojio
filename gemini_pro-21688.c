//GEMINI-pro DATASET v1.0 Category: Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 6
#define COLS 7

char board[ROWS][COLS];

void printBoard() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

int checkWin() {
  // Check rows
  for (int i = 0; i < ROWS; i++) {
    if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][2] == board[i][3] && board[i][3] == board[i][4] && board[i][4] == board[i][5] && board[i][5] == board[i][6]) {
      return 1;
    }
  }

  // Check columns
  for (int j = 0; j < COLS; j++) {
    if (board[0][j] != ' ' && board[0][j] == board[1][j] && board[1][j] == board[2][j] && board[2][j] == board[3][j] && board[3][j] == board[4][j] && board[4][j] == board[5][j]) {
      return 1;
    }
  }

  // Check diagonals
  if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[2][2] == board[3][3] && board[3][3] == board[4][4] && board[4][4] == board[5][5]) {
    return 1;
  }

  if (board[0][6] != ' ' && board[0][6] == board[1][5] && board[1][5] == board[2][4] && board[2][4] == board[3][3] && board[3][3] == board[4][2] && board[4][2] == board[5][1]) {
    return 1;
  }

  return 0;
}

void playGame() {
  int turn = 0;
  int player = 1;
  int row;
  int col;

  while (1) {
    printBoard();

    if (player == 1) {
      printf("Player 1's turn (X): ");
    } else {
      printf("Player 2's turn (O): ");
    }

    scanf("%d %d", &row, &col);

    if (board[row][col] == ' ') {
      if (player == 1) {
        board[row][col] = 'X';
      } else {
        board[row][col] = 'O';
      }

      if (checkWin()) {
        printBoard();

        if (player == 1) {
          printf("Player 1 wins!\n");
        } else {
          printf("Player 2 wins!\n");
        }

        break;
      } else {
        player = 3 - player;
      }
    } else {
      printf("Invalid move. Try again.\n");
    }
  }
}

int main() {
  // Initialize the board
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      board[i][j] = ' ';
    }
  }

  // Seed the random number generator
  srand(time(NULL));

  // Play the game
  playGame();

  return 0;
}