//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define PLAYER_X 'X'
#define PLAYER_O 'O'

int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0},
                              {0, 0, 0},
                              {0, 0, 0}};

int isBoardFull() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == 0) {
        return 0;
      }
    }
  }

  return 1;
}

int hasPlayerWon(char player) {
  // Check rows
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[0][i] == player && board[1][i] == player && board[2][i] == player) {
      return 1;
    }
  }

  // Check columns
  for (int j = 0; j < BOARD_SIZE; j++) {
    if (board[j][0] == player && board[j][1] == player && board[j][2] == player) {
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

void placePiece(int x, int y, char player) {
  board[x][y] = player;
}

int main() {
  srand(time(NULL));

  char currentPlayer = PLAYER_X;
  int gameWon = 0;

  // Initialize the board
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = 0;
    }
  }

  // Game loop
  while (!gameWon && !isBoardFull()) {
    // Get the player's move
    int moveX = rand() % BOARD_SIZE;
    int moveY = rand() % BOARD_SIZE;

    // Place the piece
    placePiece(moveX, moveY, currentPlayer);

    // Check if the player has won
    if (hasPlayerWon(currentPlayer)) {
      gameWon = 1;
    }

    // Switch to the next player
    currentPlayer = (currentPlayer == PLAYER_X) ? PLAYER_O : PLAYER_X;
  }

  // Game over
  if (gameWon) {
    printf("Congratulations! The winner is: %c\n", currentPlayer);
  } else {
    printf("It's a draw!\n");
  }

  return 0;
}