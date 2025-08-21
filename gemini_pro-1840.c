//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define NUMS 75

int main() {
  // Seed the random number generator.
  srand(time(NULL));

  // Create the bingo board.
  int board[SIZE][SIZE];
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      board[i][j] = -1;
    }
  }

  // Fill the bingo board with random numbers.
  for (int i = 0; i < NUMS; i++) {
    int num = rand() % NUMS;
    int found = 0;
    while (!found) {
      int x = rand() % SIZE;
      int y = rand() % SIZE;
      if (board[x][y] == -1) {
        board[x][y] = num;
        found = 1;
      }
    }
  }

  // Print the bingo board.
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      printf("%2d ", board[i][j]);
    }
    printf("\n");
  }

  // Play the game.
  int called[NUMS];
  for (int i = 0; i < NUMS; i++) {
    called[i] = 0;
  }
  while (1) {
    // Call a random number.
    int num = rand() % NUMS;
    called[num] = 1;

    // Check if the number is on the bingo board.
    int found = 0;
    for (int i = 0; i < SIZE; i++) {
      for (int j = 0; j < SIZE; j++) {
        if (board[i][j] == num) {
          found = 1;
          break;
        }
      }
    }

    // If the number is on the bingo board, mark it off.
    if (found) {
      for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
          if (board[i][j] == num) {
            board[i][j] = -1;
          }
        }
      }
    }

    // Check if the player has won.
    int won = 1;
    for (int i = 0; i < SIZE; i++) {
      for (int j = 0; j < SIZE; j++) {
        if (board[i][j] != -1) {
          won = 0;
          break;
        }
      }
    }

    // If the player has won, print the winning message.
    if (won) {
      printf("You win!\n");
      break;
    }
  }

  return 0;
}