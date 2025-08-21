//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: mind-bending
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

int main() {
  int board[9] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
  int player = 1;
  int game_on = 1;
  int move_made = 0;
  int i, j, k, l, m, n, o = 0;

  while (game_on) {
    // Randomly select an empty slot
    move_made = 0;
    while (!move_made) {
      i = rand() % 9;
      if (board[i] == 0) {
        move_made = 1;
        board[i] = player;
      }
    }

    // Check if the player has won
    for (k = 0; k < 3; k++) {
      for (l = 0; l < 3; l++) {
        if (board[k] == board[l] && board[k] != 0) {
          game_on = 0;
          o = board[k];
          break;
        }
      }
    }

    // If no winner, check if the board is full
    if (game_on) {
      for (m = 0; m < 9; m++) {
        if (board[m] == 0) {
          game_on = 0;
          o = -1;
          break;
        }
      }
    }

    // Next player turn
    player *= -1;
  }

  // Print the winner or draw
  if (o == -1) {
    printf("It's a draw!");
  } else {
    printf("The winner is player %d!", o);
  }

  return 0;
}