//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITERATIONS 500
#define SQUARE_SIZE 25

int main() {
  int board[SQUARE_SIZE][SQUARE_SIZE];
  int i, j, k, iteration = 0;
  srand(time(NULL));

  // Initialize the board
  for (i = 0; i < SQUARE_SIZE; i++) {
    for (j = 0; j < SQUARE_SIZE; j++) {
      board[i][j] = 0;
    }
  }

  // Randomly activate some sites
  for (k = 0; k < SQUARE_SIZE * SQUARE_SIZE / 10; k++) {
    board[rand() % SQUARE_SIZE][rand() % SQUARE_SIZE] = 1;
  }

  // Percolation simulation
  while (iteration < MAX_ITERATIONS) {
    for (i = 0; i < SQUARE_SIZE; i++) {
      for (j = 0; j < SQUARE_SIZE; j++) {
        if (board[i][j] == 1) {
          // Check the neighbors
          if (board[i - 1][j] == 1) {
            board[i][j] = 1;
          }
          if (board[i + 1][j] == 1) {
            board[i][j] = 1;
          }
          if (board[i][j - 1] == 1) {
            board[i][j] = 1;
          }
          if (board[i][j + 1] == 1) {
            board[i][j] = 1;
          }
        }
      }
    }
    iteration++;
  }

  // Print the final board
  for (i = 0; i < SQUARE_SIZE; i++) {
    for (j = 0; j < SQUARE_SIZE; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }

  return 0;
}