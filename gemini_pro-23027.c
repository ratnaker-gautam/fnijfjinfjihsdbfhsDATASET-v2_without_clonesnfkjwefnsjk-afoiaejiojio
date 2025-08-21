//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board dimensions.
#define WIDTH 80
#define HEIGHT 25

// Define the number of generations to simulate.
#define GENERATIONS 100

// Define the cell states.
#define DEAD 0
#define ALIVE 1

// Create the game board.
int board[WIDTH][HEIGHT];

// Initialize the game board with random cell states.
void initialize_board() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      board[i][j] = rand() % 2;
    }
  }
}

// Print the game board to the console.
void print_board() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      if (board[i][j] == DEAD) {
        printf(".");
      } else {
        printf("*");
      }
    }
    printf("\n");
  }
}

// Update the game board to the next generation.
void update_board() {
  int new_board[WIDTH][HEIGHT];

  // Iterate over each cell on the game board.
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      // Count the number of living neighbors.
      int num_neighbors = 0;
      for (int di = -1; di <= 1; di++) {
        for (int dj = -1; dj <= 1; dj++) {
          if (di == 0 && dj == 0) {
            continue;
          }

          int ni = (i + di + WIDTH) % WIDTH;
          int nj = (j + dj + HEIGHT) % HEIGHT;

          if (board[ni][nj] == ALIVE) {
            num_neighbors++;
          }
        }
      }

      // Update the cell state based on the number of living neighbors.
      if (board[i][j] == ALIVE) {
        if (num_neighbors < 2 || num_neighbors > 3) {
          new_board[i][j] = DEAD;
        } else {
          new_board[i][j] = ALIVE;
        }
      } else {
        if (num_neighbors == 3) {
          new_board[i][j] = ALIVE;
        } else {
          new_board[i][j] = DEAD;
        }
      }
    }
  }

  // Copy the new board over the old board.
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      board[i][j] = new_board[i][j];
    }
  }
}

// Main game loop.
int main() {
  // Initialize the random number generator.
  srand(time(NULL));

  // Initialize the game board.
  initialize_board();

  // Print the initial game board.
  print_board();

  // Simulate the game of life for the specified number of generations.
  for (int i = 0; i < GENERATIONS; i++) {
    update_board();
    print_board();
  }

  return 0;
}