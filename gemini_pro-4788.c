//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: detailed
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define MAX_GENS 1000

// The game board
int board[WIDTH][HEIGHT];

// The next generation board
int next_board[WIDTH][HEIGHT];

// Function to initialize the game board
void init_board() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      // Randomly assign each cell a value of 0 or 1
      board[i][j] = rand() % 2;
    }
  }
}

// Function to print the game board
void print_board() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }
}

// Function to count the number of alive neighbors of a cell
int count_neighbors(int x, int y) {
  int count = 0;

  // Check all eight neighboring cells
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      // Skip the cell itself
      if (i == 0 && j == 0) {
        continue;
      }

      // Check if the neighbor is alive
      if (x + i >= 0 && x + i < WIDTH && y + j >= 0 && y + j < HEIGHT && board[x + i][y + j] == 1) {
        count++;
      }
    }
  }

  return count;
}

// Function to update the game board to the next generation
void update_board() {
  // Copy the current board to the next generation board
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      next_board[i][j] = board[i][j];
    }
  }

  // Update each cell based on the rules of the Game of Life
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      int neighbors = count_neighbors(i, j);

      // Apply the rules of the Game of Life
      if (board[i][j] == 1) {
        if (neighbors < 2 || neighbors > 3) {
          next_board[i][j] = 0; // Cell dies
        }
      } else {
        if (neighbors == 3) {
          next_board[i][j] = 1; // Cell is born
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

  // Print the initial game board
  printf("Initial game board:\n");
  print_board();

  // Update the game board to the next generation
  for (int i = 0; i < MAX_GENS; i++) {
    update_board();
  }

  // Print the final game board
  printf("Final game board:\n");
  print_board();

  return 0;
}