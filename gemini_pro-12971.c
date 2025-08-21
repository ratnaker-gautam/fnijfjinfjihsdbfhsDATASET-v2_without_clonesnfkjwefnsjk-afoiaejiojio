//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

// Screen dimensions
#define WIDTH 80
#define HEIGHT 25

// Cell states
#define DEAD 0
#define ALIVE 1

// Game board
int board[WIDTH][HEIGHT];

// Initialize the game board
void init_board() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      board[i][j] = rand() % 2;
    }
  }
}

// Print the game board
void print_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", board[j][i] ? '#' : ' ');
    }
    printf("\n");
  }
}

// Update the game board
void update_board() {
  int new_board[WIDTH][HEIGHT];

  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      int neighbors = 0;

      // Count the number of alive neighbors
      for (int k = i - 1; k <= i + 1; k++) {
        for (int l = j - 1; l <= j + 1; l++) {
          if (k >= 0 && k < WIDTH && l >= 0 && l < HEIGHT && board[k][l] == ALIVE) {
            neighbors++;
          }
        }
      }

      // Apply the rules of the game
      if (board[i][j] == ALIVE) {
        if (neighbors < 2 || neighbors > 3) {
          new_board[i][j] = DEAD;
        } else {
          new_board[i][j] = ALIVE;
        }
      } else {
        if (neighbors == 3) {
          new_board[i][j] = ALIVE;
        } else {
          new_board[i][j] = DEAD;
        }
      }
    }
  }

  // Copy the new board to the old board
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      board[i][j] = new_board[i][j];
    }
  }
}

// Main game loop
int main() {
  // Initialize the game board
  init_board();

  // Main game loop
  while (1) {
    // Print the game board
    print_board();

    // Update the game board
    update_board();

    // Sleep for 100 milliseconds
    usleep(100000);
  }

  return 0;
}