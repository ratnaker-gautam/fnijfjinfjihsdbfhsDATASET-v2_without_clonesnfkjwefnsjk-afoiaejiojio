//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: systematic
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define BOARD_SIZE 3
#define EMPTY_SPACE 0
#define PLAYER_X 1
#define PLAYER_O 2

int board[BOARD_SIZE][BOARD_SIZE] = { EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE,
                              EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE,
                              EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE };

int isBoardFull() {
  for (int r = 0; r < BOARD_SIZE; r++) {
    for (int c = 0; c < BOARD_SIZE; c++) {
      if (board[r][c] == EMPTY_SPACE) {
        return 0;
      }
    }
  }

  return 1;
}

int checkWin(int player) {
  // Check rows
  for (int r = 0; r < BOARD_SIZE; r++) {
    if (board[r][0] == player && board[r][1] == player && board[r][2] == player) {
      return 1;
    }
  }

  // Check columns
  for (int c = 0; c < BOARD_SIZE; c++) {
    if (board[0][c] == player && board[1][c] == player && board[2][c] == player) {
      return 1;
    }
  }

  // Check diagonals
  if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
    return 1;
  }

  if (board[0][2] == player && board[1][1] == player && board[2][0] == player) {
    return 1;
  }

  return 0;
}

int main() {
  int player = PLAYER_X;
  int gameWon = 0;

  // Seed the random number generator
  srand(time(NULL));

  // Play until someone wins or the board is full
  while (!gameWon && !isBoardFull()) {
    // Get the move
    int move = rand() % 9;

    // If the move is valid, make it
    if (board[move / BOARD_SIZE][move % BOARD_SIZE] == EMPTY_SPACE) {
      board[move / BOARD_SIZE][move % BOARD_SIZE] = player;

      // Check if the player has won
      gameWon = checkWin(player);

      // If the player has won, they get a message
      if (gameWon) {
        printf("Congratulations! You have won!");
      }

      // If the board is full, there is a draw
      else if (isBoardFull()) {
        printf("It's a draw!");
      }

      // Switch to the next player
      player = (player == PLAYER_X) ? PLAYER_O : PLAYER_X;
    }
  }

  return 0;
}