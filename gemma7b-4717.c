//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

void draw_board(int **board) {
  for (int r = 0; r < HEIGHT; r++) {
    for (int c = 0; c < WIDTH; c++) {
      printf("%c ", board[r][c]);
    }
    printf("\n");
  }
}

int main() {
  int **board = NULL;
  board = (int **)malloc(HEIGHT * sizeof(int *));
  for (int r = 0; r < HEIGHT; r++) {
    board[r] = (int *)malloc(WIDTH * sizeof(int));
  }

  // Initialize the game board
  for (int r = 0; r < HEIGHT; r++) {
    for (int c = 0; c < WIDTH; c++) {
      board[r][c] = 0;
    }
  }

  // Seed the random number generator
  srand(time(NULL));

  // Place the initial random living cells
  for (int i = 0; i < 10; i++) {
    board[rand() % HEIGHT][rand() % WIDTH] = 1;
  }

  // Game loop
  int generation = 0;
  while (1) {
    draw_board(board);

    // Calculate the next generation
    int **next_board = (int **)malloc(HEIGHT * sizeof(int *));
    for (int r = 0; r < HEIGHT; r++) {
      next_board[r] = (int *)malloc(WIDTH * sizeof(int));
    }

    for (int r = 0; r < HEIGHT; r++) {
      for (int c = 0; c < WIDTH; c++) {
        int alive_neighbors = 0;
        for (int dr = -1; dr <= 1; dr++) {
          for (int dc = -1; dc <= 1; dc++) {
            if (board[r + dr][c + dc] == 1) {
              alive_neighbors++;
            }
          }
        }

        if (board[r][c] == 1 && alive_neighbors < 2) {
          next_board[r][c] = 0;
        } else if (board[r][c] == 0 && alive_neighbors == 3) {
          next_board[r][c] = 1;
        } else {
          next_board[r][c] = board[r][c];
        }
      }
    }

    // Free the old board and move to the next generation
    for (int r = 0; r < HEIGHT; r++) {
      free(board[r]);
    }
    free(board);

    board = next_board;
    generation++;

    // Check if the game is over
    if (generation >= 100) {
      draw_board(board);
      printf("Game over!\n");
      break;
    }
  }

  return 0;
}