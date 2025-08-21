//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board size
#define WIDTH 80
#define HEIGHT 25

// Define the number of generations to simulate
#define GENERATIONS 100

// Define the cell states
#define DEAD 0
#define ALIVE 1

// Create the game board
int board[HEIGHT][WIDTH];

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
      printf("%c", board[i][j] ? 'O' : ' ');
    }
    printf("\n");
  }
}

// Update the game board
void update_board() {
  int new_board[HEIGHT][WIDTH];

  // Copy the current board to the new board
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      new_board[i][j] = board[i][j];
    }
  }

  // Update the cells
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int num_neighbors = 0;

      // Count the number of living neighbors
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (k == 0 && l == 0) {
            continue;
          }
          int x = (i + k + HEIGHT) % HEIGHT;
          int y = (j + l + WIDTH) % WIDTH;
          num_neighbors += board[x][y];
        }
      }

      // Update the cell based on the number of living neighbors
      if (board[i][j] == ALIVE) {
        if (num_neighbors < 2 || num_neighbors > 3) {
          new_board[i][j] = DEAD;
        }
      } else {
        if (num_neighbors == 3) {
          new_board[i][j] = ALIVE;
        }
      }
    }
  }

  // Copy the new board to the current board
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = new_board[i][j];
    }
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the game board
  init_board();

  // Print the initial game board
  print_board();

  // Update the game board for the specified number of generations
  for (int i = 0; i < GENERATIONS; i++) {
    update_board();

    // Print the updated game board
    print_board();
  }

  return 0;
}