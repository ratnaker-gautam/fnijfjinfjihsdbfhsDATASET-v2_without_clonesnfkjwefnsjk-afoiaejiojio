//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3

int main() {
  int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};
  int player = 1;
  int move_made = 0;

  // Seed the random number generator
  srand(time(NULL));

  // Loop until the game is over
  while (!move_made) {
    // Get the move
    int move = rand() % (BOARD_SIZE * BOARD_SIZE);

    // Check if the move is valid
    if (board[move / BOARD_SIZE][move % BOARD_SIZE] == 0) {
      // Make the move
      board[move / BOARD_SIZE][move % BOARD_SIZE] = player;

      // Increment the move count
      move_made = 1;
    }
  }

  // Print the board
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }

  // Print the winner
  if (board[0][0] == player) {
    printf("Player %d won!\n", player);
  } else if (board[0][1] == player) {
    printf("Player %d won!\n", player);
  } else if (board[0][2] == player) {
    printf("Player %d won!\n", player);
  } else if (board[1][0] == player) {
    printf("Player %d won!\n", player);
  } else if (board[1][1] == player) {
    printf("Player %d won!\n", player);
  } else if (board[1][2] == player) {
    printf("Player %d won!\n", player);
  } else if (board[2][0] == player) {
    printf("Player %d won!\n", player);
  } else if (board[2][1] == player) {
    printf("Player %d won!\n", player);
  } else if (board[2][2] == player) {
    printf("Player %d won!\n", player);
  } else {
    printf("It's a draw!\n");
  }

  return 0;
}