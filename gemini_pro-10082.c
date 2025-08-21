//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: ultraprecise
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// Define the dimensions of the game board.
#define WIDTH 80
#define HEIGHT 25

// Define the number of generations to simulate.
#define GENERATIONS 100

// Create the game board.
bool board[HEIGHT][WIDTH];

// Initialize the game board with a random pattern of cells.
void initialize_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = rand() % 2;
    }
  }
}

// Count the number of living neighbors of a given cell.
int count_neighbors(int x, int y) {
  int count = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0) {
        continue;
      }
      int nx = (x + i + WIDTH) % WIDTH;
      int ny = (y + j + HEIGHT) % HEIGHT;
      count += board[ny][nx];
    }
  }
  return count;
}

// Update the game board to the next generation.
void update_board() {
  bool new_board[HEIGHT][WIDTH];
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int neighbors = count_neighbors(i, j);
      if (board[i][j]) {
        new_board[i][j] = (neighbors == 2 || neighbors == 3);
      } else {
        new_board[i][j] = (neighbors == 3);
      }
    }
  }
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = new_board[i][j];
    }
  }
}

// Print the game board to the console.
void print_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf(board[i][j] ? "o" : ".");
    }
    printf("\n");
  }
}

// Main function.
int main() {
  // Initialize the game board.
  initialize_board();

  // Run the simulation for the specified number of generations.
  for (int i = 0; i < GENERATIONS; i++) {
    // Update the game board to the next generation.
    update_board();

    // Print the game board to the console.
    printf("Generation %d:\n", i + 1);
    print_board();
    printf("\n");
  }

  return 0;
}