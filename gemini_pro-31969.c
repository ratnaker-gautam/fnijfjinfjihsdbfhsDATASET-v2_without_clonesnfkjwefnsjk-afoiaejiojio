//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// The game board
char board[HEIGHT][WIDTH];

// The next generation of the board
char nextBoard[HEIGHT][WIDTH];

// Initialize the game board
void initBoard() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = (rand() % 2 == 0) ? ' ' : '*';
    }
  }
}

// Print the game board
void printBoard() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", board[i][j]);
    }
    printf("\n");
  }
}

// Update the game board
void updateBoard() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      // Count the number of living neighbors
      int neighbors = 0;
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (i + k >= 0 && i + k < HEIGHT && j + l >= 0 && j + l < WIDTH &&
              !(k == 0 && l == 0) && board[i + k][j + l] == '*') {
            neighbors++;
          }
        }
      }

      // Update the cell based on the number of living neighbors
      if (board[i][j] == '*') {
        if (neighbors < 2 || neighbors > 3) {
          nextBoard[i][j] = ' ';
        } else {
          nextBoard[i][j] = '*';
        }
      } else {
        if (neighbors == 3) {
          nextBoard[i][j] = '*';
        } else {
          nextBoard[i][j] = ' ';
        }
      }
    }
  }

  // Copy the next generation of the board to the current board
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = nextBoard[i][j];
    }
  }
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the game board
  initBoard();

  // Print the game board
  printBoard();

  // Update the game board
  for (int i = 0; i < 100; i++) {
    updateBoard();

    // Print the game board
    printBoard();
  }

  return 0;
}