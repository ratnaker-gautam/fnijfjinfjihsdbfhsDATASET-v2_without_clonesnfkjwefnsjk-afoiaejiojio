//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: automated
#include <stdio.h>
#include <stdlib.h>

#define MAX 20

void generate_board(int **board) {
  for (int i = 0; i < MAX; i++) {
    board[i] = (int *)malloc(MAX * sizeof(int));
    for (int j = 0; j < MAX; j++) {
      board[i][j] = 0;
    }
  }
}

void print_board(int **board) {
  for (int i = 0; i < MAX; i++) {
    for (int j = 0; j < MAX; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }
}

int main() {
  int **board;
  generate_board(&board);

  // Seed the random number generator
  srand(time(NULL));

  // Create a random board
  for (int i = 0; i < MAX; i++) {
    for (int j = 0; j < MAX; j++) {
      board[i][j] = rand() % 2;
    }
  }

  // Print the initial board
  print_board(board);

  // Simulate 20 generations
  for (int gen = 0; gen < 20; gen++) {
    // Calculate the number of neighbors for each cell
    for (int i = 0; i < MAX; i++) {
      for (int j = 0; j < MAX; j++) {
        int neighbors = 0;
        if (board[i - 1][j] == 1) neighbors++;
        if (board[i + 1][j] == 1) neighbors++;
        if (board[i][j - 1] == 1) neighbors++;
        if (board[i][j + 1] == 1) neighbors++;

        // Apply the Game of Life rules
        if (board[i][j] == 1 && neighbors < 2) board[i][j] = 0;
        if (board[i][j] == 0 && neighbors == 3) board[i][j] = 1;
      }
    }

    // Print the board after each generation
    print_board(board);
  }

  return 0;
}