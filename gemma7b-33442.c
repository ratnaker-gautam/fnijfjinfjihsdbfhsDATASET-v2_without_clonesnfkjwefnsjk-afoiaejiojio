//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>

void print_board(int **board, int n) {
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }
}

int main() {
  int n = 5;
  int **board = (int **)malloc(n * sizeof(int *));
  for (int i = 0; i < n; i++) {
    board[i] = (int *)malloc(n * sizeof(int));
  }

  // Initialize the board
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      board[i][j] = 0;
    }
  }

  // Seed the random number generator
  srand(time(NULL));

  // Place some random cells
  for (int i = 0; i < 10; i++) {
    board[rand() % n][rand() % n] = 1;
  }

  // Run the game of life
  int generation = 0;
  while (1) {
    print_board(board, n);
    printf("Generation: %d\n", generation++);

    // Calculate the next generation
    int **next_board = (int **)malloc(n * sizeof(int *));
    for (int i = 0; i < n; i++) {
      next_board[i] = (int *)malloc(n * sizeof(int));
    }

    for (int i = 0; i < n; i++) {
      for (int j = 0; j < n; j++) {
        int num_neighbors = 0;
        for (int r = -1; r <= 1; r++) {
          for (int c = -1; c <= 1; c++) {
            if (board[i + r][j + c] == 1) {
              num_neighbors++;
            }
          }
        }

        next_board[i][j] = (num_neighbors == 3) || (num_neighbors == 2 && board[i][j] == 1);
      }
    }

    // Free the previous generation
    for (int i = 0; i < n; i++) {
      free(board[i]);
    }
    free(board);

    // Copy the next generation to the current generation
    board = next_board;

    // Check if the game is over
    if (board[0][0] == 0 && board[n - 1][n - 1] == 0) {
      break;
    }
  }

  // Print the final board
  print_board(board, n);

  // Free the memory
  for (int i = 0; i < n; i++) {
    free(board[i]);
  }
  free(board);

  return 0;
}