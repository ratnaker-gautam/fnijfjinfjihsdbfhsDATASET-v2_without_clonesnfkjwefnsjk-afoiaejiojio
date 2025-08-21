//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

// Define the game board size
#define WIDTH 80
#define HEIGHT 24

// Define the game board cell states
#define DEAD 0
#define ALIVE 1

// Define the game board
int board[HEIGHT][WIDTH];

// Initialize the game board
void init_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = DEAD;
    }
  }
}

// Print the game board
void print_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", board[i][j] ? '#' : '.');
    }
    printf("\n");
  }
}

// Get the number of alive neighbors of a cell
int get_neighbors(int x, int y) {
  int count = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0) continue;
      if (x + i >= 0 && x + i < HEIGHT && y + j >= 0 && y + j < WIDTH &&
          board[x + i][y + j] == ALIVE) {
        count++;
      }
    }
  }
  return count;
}

// Update the game board
void update_board() {
  int new_board[HEIGHT][WIDTH];
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int neighbors = get_neighbors(i, j);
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

  // Set the initial pattern
  board[10][10] = ALIVE;
  board[10][11] = ALIVE;
  board[10][12] = ALIVE;
  board[11][10] = ALIVE;
  board[11][12] = ALIVE;
  board[12][10] = ALIVE;
  board[12][11] = ALIVE;
  board[12][12] = ALIVE;

  // Run the game loop
  while (1) {
    // Print the game board
    print_board();

    // Update the game board
    update_board();

    // Sleep for a bit
    usleep(100000);
  }

  return 0;
}