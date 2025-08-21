//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH  80
#define HEIGHT 24

// The game board.
char board[HEIGHT][WIDTH];

// The next generation of the game board.
char next_board[HEIGHT][WIDTH];

// The number of living cells in the game board.
int num_living;

// Initialize the game board.
void init_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = (rand() % 2 == 0) ? ' ' : '*';
    }
  }
}

// Print the game board.
void print_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", board[i][j]);
    }
    printf("\n");
  }
}

// Update the game board.
void update_board() {
  // Count the number of living cells around each cell.
  int num_neighbors[HEIGHT][WIDTH];
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      num_neighbors[i][j] = 0;
      for (int di = -1; di <= 1; di++) {
        for (int dj = -1; dj <= 1; dj++) {
          if (di == 0 && dj == 0) {
            continue;
          }
          int ni = (i + di + HEIGHT) % HEIGHT;
          int nj = (j + dj + WIDTH) % WIDTH;
          if (board[ni][nj] == '*') {
            num_neighbors[i][j]++;
          }
        }
      }
    }
  }

  // Update the next generation of the game board.
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (board[i][j] == ' ') {
        if (num_neighbors[i][j] == 3) {
          next_board[i][j] = '*';
          num_living++;
        } else {
          next_board[i][j] = ' ';
        }
      } else {
        if (num_neighbors[i][j] < 2 || num_neighbors[i][j] > 3) {
          next_board[i][j] = ' ';
          num_living--;
        } else {
          next_board[i][j] = '*';
        }
      }
    }
  }

  // Copy the next generation of the game board to the current generation.
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = next_board[i][j];
    }
  }
}

// Run the game of life.
void run_game() {
  // Initialize the game board.
  init_board();

  // Print the initial game board.
  print_board();

  // Update the game board until the number of living cells stabilizes.
  while (num_living != 0) {
    update_board();

    // Print the updated game board.
    print_board();
  }
}

// Main function.
int main() {
  // Seed the random number generator.
  srand(time(NULL));

  // Run the game of life.
  run_game();

  return 0;
}