//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: beginner-friendly
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define BOARD_SIZE 3
#define EMPTY_SPACE -1
#define PLAYER_X 1
#define PLAYER_O 2

// Define the game board
int board[BOARD_SIZE][BOARD_SIZE] = {{EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE},
                              {EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE},
                              {EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE}};

// Function to place a piece on the board
void placePiece(int player, int x, int y) {
  if (board[x][y] != EMPTY_SPACE) {
    return;
  }

  board[x][y] = player;
}

// Function to check if the player has won
int hasWon(int player) {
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

  // If all else fails, it's a draw
  return 0;
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play the game until someone wins or it's a draw
  while (1) {
    // Get the player's move
    int x = rand() % BOARD_SIZE;
    int y = rand() % BOARD_SIZE;

    // Place the piece on the board
    placePiece(PLAYER_X, x, y);

    // Check if the player has won
    if (hasWon(PLAYER_X) || hasWon(PLAYER_O)) {
      // The player has won
      break;
    }

    // Place the piece on the board
    placePiece(PLAYER_O, x, y);

    // Check if the player has won
    if (hasWon(PLAYER_X) || hasWon(PLAYER_O)) {
      // The player has won
      break;
    }

    // It's a draw
    else {
      break;
    }
  }

  // Print the winner or draw
  if (hasWon(PLAYER_X)) {
    printf("Player X has won!");
  } else if (hasWon(PLAYER_O)) {
    printf("Player O has won!");
  } else {
    printf("It's a draw!");
  }

  return 0;
}