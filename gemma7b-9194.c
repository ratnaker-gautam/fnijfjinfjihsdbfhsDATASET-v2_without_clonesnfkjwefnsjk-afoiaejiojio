//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: protected
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define BOARD_SIZE 5
#define NUM_SIMS 1000

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Allocate memory for the board
  int **board = (int *)malloc(BOARD_SIZE * sizeof(int *));
  for (int i = 0; i < BOARD_SIZE; i++) {
    board[i] = (int *)malloc(BOARD_SIZE * sizeof(int));
  }

  // Initialize the board
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = 0;
    }
  }

  // Simulate the percolations
  for (int sim = 0; sim < NUM_SIMS; sim++) {
    // Randomly choose a row and column
    int row = rand() % BOARD_SIZE;
    int col = rand() % BOARD_SIZE;

    // If the cell is not already wet and there is a chance of it becoming wet
    if (board[row][col] == 0 && rand() % 2 == 0) {
      // Make the cell wet
      board[row][col] = 1;

      // Spread the wetness to the neighboring cells
      spreadWetness(board, row, col);
    }
  }

  // Print the board
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }

  // Free the memory
  for (int i = 0; i < BOARD_SIZE; i++) {
    free(board[i]);
  }
  free(board);

  return 0;
}

void spreadWetness(int **board, int row, int col) {
  // Spread wetness to the north
  if (board[row - 1][col] == 0) {
    board[row - 1][col] = 1;
    spreadWetness(board, row - 1, col);
  }

  // Spread wetness to the south
  if (board[row + 1][col] == 0) {
    board[row + 1][col] = 1;
    spreadWetness(board, row + 1, col);
  }

  // Spread wetness to the east
  if (board[row][col + 1] == 0) {
    board[row][col + 1] = 1;
    spreadWetness(board, row, col + 1);
  }

  // Spread wetness to the west
  if (board[row][col - 1] == 0) {
    board[row][col - 1] = 1;
    spreadWetness(board, row, col - 1);
  }
}