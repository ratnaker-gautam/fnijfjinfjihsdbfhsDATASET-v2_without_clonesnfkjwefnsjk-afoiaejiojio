//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>

void drawBoard(int **board) {
  for (int r = 0; r < 20; r++) {
    for (int c = 0; c < 20; c++) {
      printf("%c ", board[r][c] ? 'O' : '.');
    }
    printf("\n");
  }
}

int main() {
  int **board = (int **)malloc(20 * sizeof(int *));
  for (int r = 0; r < 20; r++) {
    board[r] = (int *)malloc(20 * sizeof(int));
  }

  // Initialize the board
  for (int r = 0; r < 20; r++) {
    for (int c = 0; c < 20; c++) {
      board[r][c] = 0;
    }
  }

  // Seed the random number generator
  srand(time(NULL));

  // Generate the initial pattern
  for (int r = 0; r < 20; r++) {
    for (int c = 0; c < 20; c++) {
      if (rand() % 2 == 0) {
        board[r][c] = 1;
      }
    }
  }

  // Simulate life
  int generation = 0;
  while (generation < 10) {
    drawBoard(board);

    // Calculate the next generation
    for (int r = 0; r < 20; r++) {
      for (int c = 0; c < 20; c++) {
        int neighbors = 0;
        for (int dr = -1; dr <= 1; dr++) {
          for (int dc = -1; dc <= 1; dc++) {
            if (board[r + dr][c + dc] == 1) {
              neighbors++;
            }
          }
        }

        if (board[r][c] == 1 && neighbors < 2) {
          board[r][c] = 0;
        } else if (board[r][c] == 0 && neighbors == 3) {
          board[r][c] = 1;
        }
      }
    }

    generation++;
  }

  drawBoard(board);

  free(board);

  return 0;
}