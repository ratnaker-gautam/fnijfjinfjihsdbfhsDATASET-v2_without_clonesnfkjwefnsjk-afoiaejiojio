//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// The game board
int board[WIDTH][HEIGHT];

// The next generation of the game board
int next_board[WIDTH][HEIGHT];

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
      printf("%c", board[j][i] ? '*' : ' ');
    }
    printf("\n");
  }
}

// Update the game board
void update_board() {
  // Copy the current board to the next generation board
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      next_board[i][j] = board[i][j];
    }
  }

  // Update each cell in the board
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      // Count the number of living neighbors
      int neighbors = 0;
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (k == 0 && l == 0) continue;
          if (i + k < 0 || i + k >= WIDTH) continue;
          if (j + l < 0 || j + l >= HEIGHT) continue;
          neighbors += board[i + k][j + l];
        }
      }

      // Update the cell based on the number of neighbors
      if (board[i][j] == 1) {
        if (neighbors < 2 || neighbors > 3) {
          next_board[i][j] = 0;
        }
      } else {
        if (neighbors == 3) {
          next_board[i][j] = 1;
        }
      }
    }
  }

  // Copy the next generation board to the current board
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      board[i][j] = next_board[i][j];
    }
  }
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the game board
  init_board();

  // Play the game loop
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