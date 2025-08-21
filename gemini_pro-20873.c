//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 100
#define MAX_GENS 1000

int board[BOARD_SIZE][BOARD_SIZE];
int next_board[BOARD_SIZE][BOARD_SIZE];

int main() {
  // Initialize the board with random values
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = rand() % 2;
    }
  }

  // Run the Game of Life for MAX_GENS generations
  for (int gen = 0; gen < MAX_GENS; gen++) {
    // Calculate the next generation
    for (int i = 0; i < BOARD_SIZE; i++) {
      for (int j = 0; j < BOARD_SIZE; j++) {
        int neighbors = 0;
        for (int k = -1; k <= 1; k++) {
          for (int l = -1; l <= 1; l++) {
            if (i + k >= 0 && i + k < BOARD_SIZE && j + l >= 0 && j + l < BOARD_SIZE &&
                (k != 0 || l != 0) && board[i + k][j + l]) {
              neighbors++;
            }
          }
        }
        if (board[i][j]) {
          if (neighbors == 2 || neighbors == 3) {
            next_board[i][j] = 1;
          } else {
            next_board[i][j] = 0;
          }
        } else {
          if (neighbors == 3) {
            next_board[i][j] = 1;
          } else {
            next_board[i][j] = 0;
          }
        }
      }
    }

    // Copy the next generation to the board
    for (int i = 0; i < BOARD_SIZE; i++) {
      for (int j = 0; j < BOARD_SIZE; j++) {
        board[i][j] = next_board[i][j];
      }
    }

    // Print the board
    for (int i = 0; i < BOARD_SIZE; i++) {
      for (int j = 0; j < BOARD_SIZE; j++) {
        printf("%c", board[i][j] ? '*' : ' ');
      }
      printf("\n");
    }
    printf("\n");
  }

  return 0;
}