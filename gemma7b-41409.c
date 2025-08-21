//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: Alan Turing
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define BOARD_SIZE 3
#define MOVE_NUMBER 9

#define PLAYER_X 1
#define PLAYER_O 2

int main() {
  int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};
  int currentPlayer = PLAYER_X;
  int moveNumber = 0;
  int winner = 0;

  // Seed the random number generator
  srand(time(NULL));

  // Game loop
  while (!winner && moveNumber < MOVE_NUMBER) {
    // Get the move
    int move = rand() % MOVE_NUMBER;

    // Check if the move is valid
    if (board[move / BOARD_SIZE][move % BOARD_SIZE] == 0) {
      // Make the move
      board[move / BOARD_SIZE][move % BOARD_SIZE] = currentPlayer;

      // Increment the move number
      moveNumber++;

      // Check if the player has won
      winner = checkWin(board, currentPlayer);

      // Switch the current player
      currentPlayer = (currentPlayer == PLAYER_X) ? PLAYER_O : PLAYER_X;
    }
  }

  // Print the board
  printBoard(board);

  // Print the winner
  if (winner) {
    printf("Winner: Player %d\n", winner);
  } else {
    printf("It's a draw!\n");
  }

  return 0;
}

int checkWin(int **board, int player) {
  // Check rows
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[0][i] == board[1][i] == board[2][i] == player) {
      return player;
    }
  }

  // Check columns
  for (int j = 0; j < BOARD_SIZE; j++) {
    if (board[j][0] == board[j][1] == board[j][2] == player) {
      return player;
    }
  }

  // Check diagonals
  if (board[0][0] == board[1][1] == board[2][2] == player) {
    return player;
  }

  // Check anti-diagonals
  if (board[0][2] == board[1][1] == board[2][0] == player) {
    return player;
  }

  // No winner
  return 0;
}

void printBoard(int **board) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }
}