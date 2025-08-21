//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

// The game board
char board[HEIGHT][WIDTH];

// The next generation of the game board
char next_board[HEIGHT][WIDTH];

// The number of living cells in the game board
int num_living_cells;

// The number of generations the game has run
int generation;

// Initialize the game board
void init_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = ' ';
    }
  }

  // Set the initial number of living cells
  num_living_cells = 0;
}

// Print the game board
void print_board() {
  printf("Generation %d\n", generation);

  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", board[i][j]);
    }
    printf("\n");
  }

  printf("\n");
}

// Get the number of living neighbors of a cell
int get_num_living_neighbors(int i, int j) {
  int num_living_neighbors = 0;

  for (int k = -1; k <= 1; k++) {
    for (int l = -1; l <= 1; l++) {
      if (i + k >= 0 && i + k < HEIGHT && j + l >= 0 && j + l < WIDTH &&
          (k != 0 || l != 0) && board[i + k][j + l] == '*') {
        num_living_neighbors++;
      }
    }
  }

  return num_living_neighbors;
}

// Update the game board to the next generation
void update_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int num_living_neighbors = get_num_living_neighbors(i, j);

      if (board[i][j] == '*') {
        // A living cell with 2 or 3 living neighbors survives
        if (num_living_neighbors == 2 || num_living_neighbors == 3) {
          next_board[i][j] = '*';
        } else {
          // A living cell with fewer than 2 or more than 3 living neighbors dies
          next_board[i][j] = ' ';
        }
      } else {
        // A dead cell with exactly 3 living neighbors becomes alive
        if (num_living_neighbors == 3) {
          next_board[i][j] = '*';
        } else {
          // A dead cell with fewer than 3 living neighbors remains dead
          next_board[i][j] = ' ';
        }
      }
    }
  }

  // Copy the next generation of the game board to the current game board
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = next_board[i][j];
    }
  }

  // Increment the generation counter
  generation++;
}

// Main game loop
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the game board
  init_board();

  // Initialize the next generation of the game board
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      next_board[i][j] = ' ';
    }
  }

  // Set the initial number of living cells
  num_living_cells = 0;

  // Run the game loop
  while (1) {
    // Print the game board
    print_board();

    // Update the game board to the next generation
    update_board();

    // Check if the game is over
    if (num_living_cells == 0) {
      printf("Game over!\n");
      break;
    }
  }

  return 0;
}