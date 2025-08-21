//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

// The game board
int board[HEIGHT][WIDTH];

// The next generation of the game board
int next_board[HEIGHT][WIDTH];

// Initialize the game board
void init_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = rand() % 2;
    }
  }
}

// Print the game board
void print_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", board[i][j] ? '#' : ' ');
    }
    printf("\n");
  }
}

// Update the game board
void update_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      // Count the number of live neighbors
      int neighbors = 0;
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (i + k >= 0 && i + k < HEIGHT && j + l >= 0 && j + l < WIDTH &&
              (k != 0 || l != 0) && board[i + k][j + l]) {
            neighbors++;
          }
        }
      }

      // Update the cell's state
      if (board[i][j]) {
        if (neighbors == 2 || neighbors == 3) {
          next_board[i][j] = 1;
        } else {
          next_board[i][j] = 0;
        }
      } else {
        if (neighbors == 3) {
          next_board[i][j] = 1;
        } else {
          next_board[i][j] = 0;
        }
      }
    }
  }

  // Copy the next generation into the current generation
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = next_board[i][j];
    }
  }
}

// Main game loop
int main() {
  // Initialize the game board
  init_board();

  // Print the game board
  print_board();

  // Update the game board
  update_board();

  // Repeat until the user presses a key
  while (getchar() != '\n') {
    // Print the game board
    print_board();

    // Update the game board
    update_board();
  }

  return 0;
}