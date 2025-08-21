//GEMINI-pro DATASET v1.0 Category: Game ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int main() {
  int board[SIZE][SIZE];
  int i, j, k, l;
  int count;
  int moves;
  int x, y;

  // Initialize the board.
  for (i = 0; i < SIZE; i++) {
    for (j = 0; j < SIZE; j++) {
      board[i][j] = 0;
    }
  }

  // Place the initial pieces.
  board[4][4] = 1;
  board[4][5] = 2;
  board[5][4] = 2;
  board[5][5] = 1;

  // Get the number of moves.
  printf("How many moves do you want to play? ");
  scanf("%d", &moves);

  // Play the game.
  for (k = 0; k < moves; k++) {
    // Get the player's move.
    printf("Player %d, it is your turn. Enter your move (row, column): ", k % 2 + 1);
    scanf("%d %d", &x, &y);

    // Check if the move is valid.
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE || board[x][y] != 0) {
      printf("Invalid move. Try again.\n");
      continue;
    }

    // Place the piece.
    board[x][y] = k % 2 + 1;

    // Check if the game is over.
    count = 0;
    for (i = 0; i < SIZE; i++) {
      for (j = 0; j < SIZE; j++) {
        if (board[i][j] == 0) {
          count++;
        }
      }
    }

    if (count == 0) {
      printf("The game is over. Player %d wins.\n", k % 2 + 1);
      break;
    }
  }

  // Print the board.
  for (i = 0; i < SIZE; i++) {
    for (j = 0; j < SIZE; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }

  return 0;
}