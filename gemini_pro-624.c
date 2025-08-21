//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define WIDTH 80
#define HEIGHT 25

// The game board
bool board[WIDTH][HEIGHT];

// The next generation of the game board
bool nextBoard[WIDTH][HEIGHT];

// Initialize the game board
void initBoard() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      board[i][j] = rand() % 2;
    }
  }
}

// Print the game board
void printBoard() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", board[j][i] ? '*' : ' ');
    }
    printf("\n");
  }
}

// Update the game board
void updateBoard() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      // Count the number of neighbors
      int neighbors = 0;
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (k == 0 && l == 0) {
            continue;
          }
          if (i + k >= 0 && i + k < WIDTH && j + l >= 0 && j + l < HEIGHT && board[i + k][j + l]) {
            neighbors++;
          }
        }
      }

      // Apply the rules of the Game of Life
      if (board[i][j]) {
        if (neighbors < 2 || neighbors > 3) {
          nextBoard[i][j] = false;
        } else {
          nextBoard[i][j] = true;
        }
      } else {
        if (neighbors == 3) {
          nextBoard[i][j] = true;
        } else {
          nextBoard[i][j] = false;
        }
      }
    }
  }

  // Swap the game board and the next generation of the game board
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      board[i][j] = nextBoard[i][j];
    }
  }
}

int main() {
  // Initialize the game board
  initBoard();

  // Print the game board
  printBoard();

  // Update the game board 100 times
  for (int i = 0; i < 100; i++) {
    updateBoard();
    printBoard();
  }

  return 0;
}