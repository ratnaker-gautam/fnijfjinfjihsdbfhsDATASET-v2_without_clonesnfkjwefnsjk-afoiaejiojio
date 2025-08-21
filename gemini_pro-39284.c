//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// The game board
int board[HEIGHT][WIDTH];

// The next generation of the game board
int next_board[HEIGHT][WIDTH];

// Initialize the game board with random values
void init_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = rand() % 2;
    }
  }
}

// Print the game board to the console
void print_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", board[i][j] ? '#' : '.');
    }
    printf("\n");
  }
}

// Update the game board to the next generation
void update_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      // Count the number of live neighbors
      int live_neighbors = 0;
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (k == 0 && l == 0) {
            continue;
          }
          int x = (i + k + HEIGHT) % HEIGHT;
          int y = (j + l + WIDTH) % WIDTH;
          live_neighbors += board[x][y];
        }
      }

      // Apply the rules of the game of life
      if (board[i][j] && live_neighbors < 2) {
        next_board[i][j] = 0;  // Die of isolation
      } else if (board[i][j] && live_neighbors > 3) {
        next_board[i][j] = 0;  // Die of overcrowding
      } else if (!board[i][j] && live_neighbors == 3) {
        next_board[i][j] = 1;  // Be born
      } else {
        next_board[i][j] = board[i][j];  // Stay the same
      }
    }
  }

  // Copy the next generation board to the current board
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = next_board[i][j];
    }
  }
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the game board
  init_board();

  // Print the game board to the console
  print_board();

  // Update the game board to the next generation
  update_board();

  // Print the next generation board to the console
  print_board();

  return 0;
}