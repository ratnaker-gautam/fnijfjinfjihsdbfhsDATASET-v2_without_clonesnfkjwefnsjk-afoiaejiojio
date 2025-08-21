//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
  // Define the game board.
  int board[20][20];

  // Initialize the game board.
  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 20; j++) {
      board[i][j] = 0;
    }
  }

  // Set the initial conditions.
  board[10][10] = 1;
  board[11][10] = 1;
  board[12][10] = 1;

  // Run the game of life for 100 generations.
  for (int t = 0; t < 100; t++) {
    // Calculate the number of neighbors for each cell.
    int neighbors[20][20];
    for (int i = 0; i < 20; i++) {
      for (int j = 0; j < 20; j++) {
        neighbors[i][j] = 0;
        for (int k = -1; k <= 1; k++) {
          for (int l = -1; l <= 1; l++) {
            if (i + k >= 0 && i + k < 20 && j + l >= 0 && j + l < 20 && !(k == 0 && l == 0)) {
              neighbors[i][j] += board[i + k][j + l];
            }
          }
        }
      }
    }

    // Update the game board.
    for (int i = 0; i < 20; i++) {
      for (int j = 0; j < 20; j++) {
        if (board[i][j] == 1) {
          if (neighbors[i][j] < 2 || neighbors[i][j] > 3) {
            board[i][j] = 0;
          }
        } else {
          if (neighbors[i][j] == 3) {
            board[i][j] = 1;
          }
        }
      }
    }

    // Print the game board.
    for (int i = 0; i < 20; i++) {
      for (int j = 0; j < 20; j++) {
        printf("%d", board[i][j]);
      }
      printf("\n");
    }
  }

  return 0;
}