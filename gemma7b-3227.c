//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 10
#define NUM_GENERATIONS 10

#define ALIVE_CELL 1
#define DEAD_CELL 0

// Function to simulate Game of Life
void simulateGameOfLife(int **board, int generations) {
  for (int g = 0; g < generations; g++) {
    int **newBoard = (int **)malloc(BOARD_SIZE * sizeof(int *));
    for (int i = 0; i < BOARD_SIZE; i++) {
      newBoard[i] = (int *)malloc(BOARD_SIZE * sizeof(int));
    }

    for (int r = 0; r < BOARD_SIZE; r++) {
      for (int c = 0; c < BOARD_SIZE; c++) {
        int numNeighbors = 0;
        // Check neighbors in the north direction
        if (r > 0) {
          numNeighbors += board[r - 1][c];
        }
        // Check neighbors in the south direction
        if (r < BOARD_SIZE - 1) {
          numNeighbors += board[r + 1][c];
        }
        // Check neighbors in the east direction
        if (c > 0) {
          numNeighbors += board[r][c - 1];
        }
        // Check neighbors in the west direction
        if (c < BOARD_SIZE - 1) {
          numNeighbors += board[r][c + 1];
        }

        // Update the cell
        newBoard[r][c] = (numNeighbors == 3) ? ALIVE_CELL : DEAD_CELL;
      }
    }

    // Free the old board
    for (int i = 0; i < BOARD_SIZE; i++) {
      free(board[i]);
    }
    free(board);

    // Copy the new board to the old board
    for (int r = 0; r < BOARD_SIZE; r++) {
      for (int c = 0; c < BOARD_SIZE; c++) {
        board[r][c] = newBoard[r][c];
      }
    }

    // Free the new board
    for (int i = 0; i < BOARD_SIZE; i++) {
      free(newBoard[i]);
    }
    free(newBoard);
  }
}

int main() {
  int **board = (int **)malloc(BOARD_SIZE * sizeof(int *));
  for (int i = 0; i < BOARD_SIZE; i++) {
    board[i] = (int *)malloc(BOARD_SIZE * sizeof(int));
  }

  // Initialize the board
  for (int r = 0; r < BOARD_SIZE; r++) {
    for (int c = 0; c < BOARD_SIZE; c++) {
      board[r][c] = DEAD_CELL;
    }
  }

  board[5][5] = ALIVE_CELL;
  board[5][6] = ALIVE_CELL;
  board[6][5] = ALIVE_CELL;

  // Simulate Game of Life
  simulateGameOfLife(board, NUM_GENERATIONS);

  // Print the final board
  for (int r = 0; r < BOARD_SIZE; r++) {
    for (int c = 0; c < BOARD_SIZE; c++) {
      printf("%d ", board[r][c]);
    }
    printf("\n");
  }

  // Free the board
  for (int i = 0; i < BOARD_SIZE; i++) {
    free(board[i]);
  }
  free(board);

  return 0;
}