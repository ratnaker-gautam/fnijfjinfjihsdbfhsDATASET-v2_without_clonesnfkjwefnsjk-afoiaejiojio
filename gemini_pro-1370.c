//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: creative
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

// Define the size of the board
#define WIDTH 100
#define HEIGHT 100

// Define the number of generations to simulate
#define GENERATIONS 100

// Create the game board
int board[WIDTH][HEIGHT];

// Initialize the game board with random values
void init_board() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      board[i][j] = rand() % 2;
    }
  }
}

// Count the number of living neighbors of a cell
int count_neighbors(int x, int y) {
  int count = 0;

  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0) continue;
      if (x + i < 0 || x + i >= WIDTH) continue;
      if (y + j < 0 || y + j >= HEIGHT) continue;
      count += board[x + i][y + j];
    }
  }

  return count;
}

// Update the game board based on the rules of Conway's Game of Life
void update_board() {
  int new_board[WIDTH][HEIGHT];

  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      int neighbors = count_neighbors(i, j);

      if (board[i][j] == 1) {
        if (neighbors < 2 || neighbors > 3) {
          new_board[i][j] = 0;
        } else {
          new_board[i][j] = 1;
        }
      } else {
        if (neighbors == 3) {
          new_board[i][j] = 1;
        } else {
          new_board[i][j] = 0;
        }
      }
    }
  }

  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      board[i][j] = new_board[i][j];
    }
  }
}

// Print the game board to the console
void print_board() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      printf("%d", board[i][j]);
    }
    printf("\n");
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the game board
  init_board();

  // Update the game board GENERATIONS times
  for (int i = 0; i < GENERATIONS; i++) {
    update_board();
  }

  // Print the final game board to the console
  print_board();

  return 0;
}