//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: surprised
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

int main() {
  int board[9] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
  int player = 1;
  int move = 0;
  int game_over = 0;

  // Seed the random number generator
  srand(time(NULL));

  // Loop until the game is over
  while (!game_over) {
    // Get the player's move
    move = rand() % 9;

    // If the move is valid, make it
    if (board[move] == 0) {
      board[move] = player;
      player *= -1;
    }

    // Check if the game is over
    game_over = check_win(board, player);
  }

  // Print the winner or draw
  if (game_over) {
    printf("Winner: %d", board[0] * -1);
  } else {
    printf("Draw");
  }

  return 0;
}

int check_win(int board[], int player) {
  // Check rows
  for (int i = 0; i < 3; i++) {
    if (board[i] == board[i + 1] && board[i] == board[i + 2] && board[i] == player) {
      return 1;
    }
  }

  // Check columns
  for (int i = 0; i < 3; i++) {
    if (board[i] == board[i + 3] && board[i] == board[i + 6] && board[i] == player) {
      return 1;
    }
  }

  // Check diagonals
  if (board[0] == board[4] && board[0] == board[8] && board[0] == player) {
    return 1;
  }

  // If all rows, columns, and diagonals have been checked and there is no winner, it's a draw
  return 0;
}