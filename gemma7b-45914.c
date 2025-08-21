//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

void draw_board(int **board, int size) {
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      printf("%c ", board[i][j] ? '#' : '.');
    }
    printf("\n");
  }
}

int main() {
  int size = 5;
  int **board = malloc(size * sizeof(int *));
  for (int i = 0; i < size; i++) {
    board[i] = malloc(size * sizeof(int));
  }

  // Initialize the board
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      board[i][j] = 0;
    }
  }

  // Place some initial cells
  board[2][2] = 1;
  board[3][2] = 1;
  board[3][3] = 1;

  // Run the game for 20 generations
  for (int gen = 0; gen < 20; gen++) {
    draw_board(board, size);

    // Calculate the next generation
    for (int i = 0; i < size; i++) {
      for (int j = 0; j < size; j++) {
        int neighbours = 0;
        for (int r = -1; r <= 1; r++) {
          for (int c = -1; c <= 1; c++) {
            if (board[i + r][j + c] && board[i + r][j + c] != 0) {
              neighbours++;
            }
          }
        }

        // Apply the rules of survival and reproduction
        if (board[i][j] == 0 && neighbours == 3) {
          board[i][j] = 1;
        } else if (board[i][j] == 1 && (neighbours < 2 || neighbours > 3)) {
          board[i][j] = 0;
        }
      }
    }
  }

  draw_board(board, size);

  // Free the memory
  for (int i = 0; i < size; i++) {
    free(board[i]);
  }
  free(board);

  return 0;
}