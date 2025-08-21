//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define WIDTH 80
#define HEIGHT 25

// The game board
bool board[HEIGHT][WIDTH];

// The next generation of the game board
bool nextBoard[HEIGHT][WIDTH];

// Initialize the game board
void initBoard() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = false;
    }
  }
}

// Print the game board
void printBoard() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", board[i][j] ? '*' : ' ');
    }
    printf("\n");
  }
}

// Get the number of live neighbors for a given cell
int getLiveNeighbors(int x, int y) {
  int count = 0;
  for (int i = x - 1; i <= x + 1; i++) {
    for (int j = y - 1; j <= y + 1; j++) {
      if (i >= 0 && i < HEIGHT && j >= 0 && j < WIDTH && !(i == x && j == y) && board[i][j]) {
        count++;
      }
    }
  }
  return count;
}

// Update the game board to the next generation
void updateBoard() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int liveNeighbors = getLiveNeighbors(i, j);

      // Apply the rules of the Game of Life
      if (board[i][j]) {
        if (liveNeighbors < 2 || liveNeighbors > 3) {
          nextBoard[i][j] = false;
        } else {
          nextBoard[i][j] = true;
        }
      } else {
        if (liveNeighbors == 3) {
          nextBoard[i][j] = true;
        } else {
          nextBoard[i][j] = false;
        }
      }
    }
  }

  // Copy the next generation to the current generation
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = nextBoard[i][j];
    }
  }
}

// Main game loop
int main() {
  // Initialize the game board
  initBoard();

  // Set up the initial pattern
  board[10][10] = true;
  board[10][11] = true;
  board[10][12] = true;
  board[11][10] = true;
  board[12][10] = true;
  board[12][11] = true;

  // Run the game loop
  while (true) {
    // Print the game board
    printBoard();

    // Update the game board to the next generation
    updateBoard();

    // Sleep for a bit
    usleep(100000);
  }

  return 0;
}