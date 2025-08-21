//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

#define ROWS 20
#define COLUMNS 20

int main() {
  // Create the game board
  int board[ROWS][COLUMNS];

  // Seed the game board with random values
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLUMNS; j++) {
      board[i][j] = rand() % 2;
    }
  }

  // Print the game board
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLUMNS; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }

  // Iterate through the game board and apply the rules of the Game of Life
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLUMNS; j++) {
      // Count the number of living neighbors
      int neighbors = 0;
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (i + k >= 0 && i + k < ROWS && j + l >= 0 && j + l < COLUMNS && !(k == 0 && l == 0) && board[i + k][j + l] == 1) {
            neighbors++;
          }
        }
      }

      // Apply the rules of the Game of Life
      if (board[i][j] == 1) {
        if (neighbors < 2 || neighbors > 3) {
          board[i][j] = 0;
        }
      } else {
        if (neighbors == 3) {
          board[i][j] = 1;
        }
      }
    }
  }

  // Print the updated game board
  printf("\n");
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLUMNS; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }

  return 0;
}