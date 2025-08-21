//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define WIDTH 80
#define HEIGHT 25

// The game board.
bool board[HEIGHT][WIDTH];

// The next state of the game board.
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
      printf("%c", board[i][j] ? '#' : ' ');
    }
    printf("\n");
  }
}

// Update the game board.
void update_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int neighbors = 0;

      // Count the number of living neighbors.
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

      // Update the next state of the cell.
      if (board[i][j]) {
        next_board[i][j] = (neighbors == 2 || neighbors == 3);
      } else {
        next_board[i][j] = (neighbors == 3);
      }
    }
  }

  // Copy the next state of the board to the current state.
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

  // Print the game board.
  print_board();

  // Update the game board.
  while (true) {
    update_board();

    // Print the game board.
    print_board();

    // Sleep for a bit.
    usleep(100000);
  }

  return 0;
}