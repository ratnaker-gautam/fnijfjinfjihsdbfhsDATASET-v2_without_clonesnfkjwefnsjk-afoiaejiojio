//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: protected
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 25

// Define the game board
int board[HEIGHT][WIDTH];

// Initialize the game board
void init_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = 0;
    }
  }
}

// Print the game board
void print_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", board[i][j] ? '*' : ' ');
    }
    printf("\n");
  }
}

// Update the game board
void update_board() {
  int new_board[HEIGHT][WIDTH];

  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int neighbors = 0;

      // Count the number of neighbors
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (k == 0 && l == 0) {
            continue;
          }

          int x = i + k;
          int y = j + l;

          if (x < 0 || x >= HEIGHT || y < 0 || y >= WIDTH) {
            continue;
          }

          neighbors += board[x][y];
        }
      }

      // Update the cell
      if (board[i][j]) {
        if (neighbors == 2 || neighbors == 3) {
          new_board[i][j] = 1;
        } else {
          new_board[i][j] = 0;
        }
      } else {
        if (neighbors == 3) {
          new_board[i][j] = 1;
        } else {
          new_board[i][j] = 0;
        }
      }
    }
  }

  // Copy the new board to the old board
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = new_board[i][j];
    }
  }
}

// Main game loop
int main() {
  // Initialize the game board
  init_board();

  // Set some initial cells to be alive
  board[10][10] = 1;
  board[10][11] = 1;
  board[10][12] = 1;

  // Play the game
  while (1) {
    // Print the game board
    print_board();

    // Update the game board
    update_board();

    // Sleep for a while
    sleep(1);
  }

  return 0;
}