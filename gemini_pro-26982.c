//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// The game board.
char board[HEIGHT][WIDTH];

// The next generation of the game board.
char nextBoard[HEIGHT][WIDTH];

// Initialize the game board.
void initBoard() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = (rand() % 2 == 0) ? ' ' : '*';
    }
  }
}

// Print the game board.
void printBoard() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", board[i][j]);
    }
    printf("\n");
  }
}

// Update the game board.
void updateBoard() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      // Count the number of living neighbors.
      int count = 0;
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (k == 0 && l == 0) {
            continue;
          }
          int x = (i + k + HEIGHT) % HEIGHT;
          int y = (j + l + WIDTH) % WIDTH;
          if (board[x][y] == '*') {
            count++;
          }
        }
      }

      // Update the cell.
      if (board[i][j] == '*') {
        if (count < 2 || count > 3) {
          nextBoard[i][j] = ' ';
        } else {
          nextBoard[i][j] = '*';
        }
      } else {
        if (count == 3) {
          nextBoard[i][j] = '*';
        } else {
          nextBoard[i][j] = ' ';
        }
      }
    }
  }

  // Swap the game board and the next generation.
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = nextBoard[i][j];
    }
  }
}

// Main function.
int main() {
  // Initialize the random number generator.
  srand(time(NULL));

  // Initialize the game board.
  initBoard();

  // Play the game.
  while (1) {
    // Print the game board.
    printBoard();

    // Update the game board.
    updateBoard();

    // Sleep for 100 milliseconds.
    usleep(100000);
  }

  return 0;
}