//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board dimensions
#define ROWS 10
#define COLS 10

// Define the number of generations to simulate
#define GENERATIONS 10

// Define the game board
int board[ROWS][COLS];

// Function to initialize the game board
void initBoard() {
  int i, j;
  // Initialize the game board with random values
  srand(time(NULL));
  for (i = 0; i < ROWS; i++) {
    for (j = 0; j < COLS; j++) {
      board[i][j] = rand() % 2;
    }
  }
}

// Function to print the game board
void printBoard() {
  int i, j;
  for (i = 0; i < ROWS; i++) {
    for (j = 0; j < COLS; j++) {
      printf("%d", board[i][j]);
    }
    printf("\n");
  }
}

// Function to update the game board
void updateBoard() {
  int i, j;
  // Calculate the number of living neighbors for each cell
  int neighbors[ROWS][COLS];
  for (i = 0; i < ROWS; i++) {
    for (j = 0; j < COLS; j++) {
      int count = 0;
      // Check the neighbors of the current cell
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if ((i + k >= 0 && i + k < ROWS) && (j + l >= 0 && j + l < COLS) && !(k == 0 && l == 0)) {
            count += board[i + k][j + l];
          }
        }
      }
      neighbors[i][j] = count;
    }
  }

  // Update the game board based on the number of living neighbors
  for (i = 0; i < ROWS; i++) {
    for (j = 0; j < COLS; j++) {
      if (neighbors[i][j] == 3) {
        board[i][j] = 1;
      } else if (neighbors[i][j] == 2) {
        // Do nothing
      } else {
        board[i][j] = 0;
      }
    }
  }
}

int main() {
  // Initialize the game board
  initBoard();

  // Print the initial game board
  printBoard();

  // Update the game board for a number of generations
  for (int i = 0; i < GENERATIONS; i++) {
    updateBoard();
    printf("\n");
    printBoard();
  }

  return 0;
}