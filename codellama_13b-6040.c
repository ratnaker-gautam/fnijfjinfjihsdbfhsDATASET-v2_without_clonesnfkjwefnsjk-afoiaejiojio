//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: single-threaded
// A single-threaded implementation of the Game of Life in C
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

// Define a 2D array to represent the game board
int board[ROWS][COLS];

// Define a function to initialize the game board
void init_board() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      board[i][j] = 0;
    }
  }
}

// Define a function to print the game board
void print_board() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }
}

// Define a function to update the game board based on the Game of Life rules
void update_board() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      // Get the number of alive neighbors
      int alive_neighbors = 0;
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (k == 0 && l == 0) continue;
          int row = (i + k + ROWS) % ROWS;
          int col = (j + l + COLS) % COLS;
          alive_neighbors += board[row][col];
        }
      }

      // Apply the Game of Life rules
      if (board[i][j] == 1) {
        if (alive_neighbors < 2 || alive_neighbors > 3) {
          board[i][j] = 0;
        }
      } else {
        if (alive_neighbors == 3) {
          board[i][j] = 1;
        }
      }
    }
  }
}

int main() {
  // Initialize the game board
  init_board();

  // Print the initial game board
  print_board();

  // Simulate the game of life for 100 steps
  for (int i = 0; i < 100; i++) {
    update_board();
    print_board();
  }

  return 0;
}