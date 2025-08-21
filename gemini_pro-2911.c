//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define NUMS 25

int main() {
  int board[SIZE][SIZE];
  int drawn[NUMS];
  int i, j, k, n, matches;

  // Seed the random number generator
  srand(time(NULL));

  // Initialize the board and drawn array
  for (i = 0; i < SIZE; i++) {
    for (j = 0; j < SIZE; j++) {
      board[i][j] = 0;
    }
  }
  for (i = 0; i < NUMS; i++) {
    drawn[i] = 0;
  }

  // Generate a random board
  for (i = 0; i < SIZE; i++) {
    for (j = 0; j < SIZE; j++) {
      do {
        n = rand() % NUMS + 1;
      } while (board[i][j] == n);
      board[i][j] = n;
    }
  }

  // Print the board
  printf("Bingo Board:\n");
  for (i = 0; i < SIZE; i++) {
    for (j = 0; j < SIZE; j++) {
      printf("%2d ", board[i][j]);
    }
    printf("\n");
  }

  // Draw numbers until someone wins
  while (1) {
    // Generate a random number
    n = rand() % NUMS + 1;

    // Mark the number as drawn
    drawn[n - 1] = 1;

    // Check if anyone has won
    for (i = 0; i < SIZE; i++) {
      // Check rows
      matches = 0;
      for (j = 0; j < SIZE; j++) {
        if (drawn[board[i][j] - 1]) {
          matches++;
        }
      }
      if (matches == SIZE) {
        goto win;
      }

      // Check columns
      matches = 0;
      for (j = 0; j < SIZE; j++) {
        if (drawn[board[j][i] - 1]) {
          matches++;
        }
      }
      if (matches == SIZE) {
        goto win;
      }

      // Check diagonals
      matches = 0;
      for (j = 0; j < SIZE; j++) {
        if (drawn[board[j][j] - 1]) {
          matches++;
        }
      }
      if (matches == SIZE) {
        goto win;
      }
      matches = 0;
      for (j = 0; j < SIZE; j++) {
        if (drawn[board[j][SIZE - j - 1] - 1]) {
          matches++;
        }
      }
      if (matches == SIZE) {
        goto win;
      }
    }

    // Print the drawn number
    printf("Drawn number: %d\n", n);
  }

win:
  // Print the winning board
  printf("Winning Board:\n");
  for (i = 0; i < SIZE; i++) {
    for (j = 0; j < SIZE; j++) {
      printf("%2d ", board[i][j]);
    }
    printf("\n");
  }

  return 0;
}