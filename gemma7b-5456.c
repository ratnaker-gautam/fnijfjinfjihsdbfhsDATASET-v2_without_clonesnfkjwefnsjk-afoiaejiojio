//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: surprised
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_BOARD_SIZE 3
#define EMPTY_SPOT -1

int main() {
  int board[MAX_BOARD_SIZE][MAX_BOARD_SIZE] = {{EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT},
                                 {EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT},
                                 {EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT}};

  int player_turn = 0;
  char player_symbol = 'X';

  // Seed the random number generator
  srand(time(NULL));

  // Play the game until one player wins or it's a draw
  while (!board[1][1] && !board[0][2] && !board[2][0]) {
    // Get the player's move
    int move_row = rand() % MAX_BOARD_SIZE;
    int move_col = rand() % MAX_BOARD_SIZE;

    // Check if the move is valid
    if (board[move_row][move_col] == EMPTY_SPOT) {
      // Make the move
      board[move_row][move_col] = player_symbol;

      // Switch turns
      player_turn = (player_turn == 0) ? 1 : 0;

      // Print the board
      for (int r = 0; r < MAX_BOARD_SIZE; r++) {
        for (int c = 0; c < MAX_BOARD_SIZE; c++) {
          printf("%c ", board[r][c]);
        }
        printf("\n");
      }
    }
  }

  // Print the winner or draw message
  if (board[1][1] == player_symbol) {
    printf("You win!");
  } else if (board[0][2] == player_symbol) {
    printf("You win!");
  } else if (board[2][0] == player_symbol) {
    printf("You win!");
  } else {
    printf("It's a draw!");
  }

  return 0;
}