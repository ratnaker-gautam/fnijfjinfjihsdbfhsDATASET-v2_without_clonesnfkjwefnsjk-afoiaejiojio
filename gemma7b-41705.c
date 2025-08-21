//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

void main() {
  int n, m, i, j, board[10][10], score = 0;
  char move;

  printf("Welcome to the Game of Life!\n");

  // Initialize the game board
  for (i = 0; i < 10; i++) {
    for (j = 0; j < 10; j++) {
      board[i][j] = 0;
    }
  }

  // Place the initial seeds
  board[2][2] = 1;
  board[3][2] = 1;
  board[3][3] = 1;
  board[4][2] = 1;
  board[4][3] = 1;

  // Game loop
  while (1) {
    // Get the player's move
    printf("Enter your move (e.g. N, S, E, W): ");
    scanf("%c", &move);

    // Check if the move is valid
    if (move != 'N' && move != 'S' && move != 'E' && move != 'W') {
      printf("Invalid move.\n");
      continue;
    }

    // Make the move
    switch (move) {
      case 'N':
        for (i = 0; i < 10; i++) {
          for (j = 0; j < 10; j++) {
            if (board[i][j] == 1 && board[i-1][j] == 0) {
              board[i-1][j] = 1;
              score++;
            }
          }
        }
        break;
      case 'S':
        for (i = 0; i < 10; i++) {
          for (j = 0; j < 10; j++) {
            if (board[i][j] == 1 && board[i+1][j] == 0) {
              board[i+1][j] = 1;
              score++;
            }
          }
        }
        break;
      case 'E':
        for (i = 0; i < 10; i++) {
          for (j = 0; j < 10; j++) {
            if (board[i][j] == 1 && board[i][j+1] == 0) {
              board[i][j+1] = 1;
              score++;
            }
          }
        }
        break;
      case 'W':
        for (i = 0; i < 10; i++) {
          for (j = 0; j < 10; j++) {
            if (board[i][j] == 1 && board[i][j-1] == 0) {
              board[i][j-1] = 1;
              score++;
            }
          }
        }
        break;
    }

    // Check if the player has won or if the game is over
    if (score == 5) {
      printf("You have won! Congratulations!\n");
      break;
    } else if (score == 0) {
      printf("Game over. The seeds have died out.\n");
      break;
    }

    // Print the game board
    for (i = 0; i < 10; i++) {
      for (j = 0; j < 10; j++) {
        printf("%d ", board[i][j]);
      }
      printf("\n");
    }
  }

  // Final score
  printf("Your final score is: %d\n", score);

  return 0;
}