//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: Alan Turing
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define SIZE 5
#define NUMS 75

int main() {
  int board[SIZE][SIZE];
  int nums[NUMS];
  int i, j, k, l, m, n;

  // Seed the random number generator
  srand(time(NULL));

  // Initialize the board
  for (i = 0; i < SIZE; i++) {
    for (j = 0; j < SIZE; j++) {
      board[i][j] = 0;
    }
  }

  // Initialize the numbers
  for (i = 0; i < NUMS; i++) {
    nums[i] = i + 1;
  }

  // Shuffle the numbers
  for (i = 0; i < NUMS; i++) {
    j = rand() % NUMS;
    k = nums[i];
    nums[i] = nums[j];
    nums[j] = k;
  }

  // Draw the numbers
  for (i = 0; i < NUMS; i++) {
    // Print the number
    printf("%d ", nums[i]);

    // Check for a winner
    for (j = 0; j < SIZE; j++) {
      for (k = 0; k < SIZE; k++) {
        if (board[j][k] == nums[i]) {
          board[j][k] = -1;

          // Check for a horizontal win
          for (l = 0; l < SIZE; l++) {
            if (board[j][l] != -1) {
              break;
            }
          }
          if (l == SIZE) {
            printf("Horizontal win!\n");
            return 0;
          }

          // Check for a vertical win
          for (l = 0; l < SIZE; l++) {
            if (board[l][k] != -1) {
              break;
            }
          }
          if (l == SIZE) {
            printf("Vertical win!\n");
            return 0;
          }

          // Check for a diagonal win
          if (j == k) {
            for (l = 0; l < SIZE; l++) {
              if (board[l][l] != -1) {
                break;
              }
            }
            if (l == SIZE) {
              printf("Diagonal win!\n");
              return 0;
            }
          }

          // Check for a reverse diagonal win
          if (j + k == SIZE - 1) {
            for (l = 0, m = SIZE - 1; l < SIZE; l++, m--) {
              if (board[l][m] != -1) {
                break;
              }
            }
            if (l == SIZE) {
              printf("Reverse diagonal win!\n");
              return 0;
            }
          }
        }
      }
    }
  }

  // No winner
  printf("No winner.\n");
  return 0;
}