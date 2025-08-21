//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define WIDTH 80
#define HEIGHT 25

// The game board.
bool board[HEIGHT][WIDTH];

// The next generation of the game board.
bool next_board[HEIGHT][WIDTH];

// Initialize the game board.
void init_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = false;
    }
  }
}

// Print the game board.
void print_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", board[i][j] ? 'O' : ' ');
    }
    printf("\n");
  }
}

// Update the game board.
void update_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      // Count the number of living neighbors.
      int neighbors = 0;
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (k == 0 && l == 0) {
            continue;
          }
          int x = (i + k + HEIGHT) % HEIGHT;
          int y = (j + l + WIDTH) % WIDTH;
          neighbors += board[x][y];
        }
      }

      // Update the cell.
      if (board[i][j]) {
        if (neighbors < 2 || neighbors > 3) {
          next_board[i][j] = false;
        } else {
          next_board[i][j] = true;
        }
      } else {
        if (neighbors == 3) {
          next_board[i][j] = true;
        } else {
          next_board[i][j] = false;
        }
      }
    }
  }

  // Copy the next generation into the current generation.
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = next_board[i][j];
    }
  }
}

// Main game loop.
int main() {
  // Initialize the game board.
  init_board();

  // Set up the initial pattern.
  board[10][10] = true;
  board[10][11] = true;
  board[10][12] = true;
  board[11][10] = true;
  board[11][12] = true;
  board[12][10] = true;
  board[12][11] = true;
  board[12][12] = true;

  // Run the game loop.
  while (true) {
    // Print the game board.
    print_board();

    // Update the game board.
    update_board();

    // Sleep for a bit.
    usleep(100000);
  }

  return 0;
}