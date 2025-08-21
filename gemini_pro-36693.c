//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: careful
#include <stdio.h>
#include <stdlib.h>

// Define the game board size
#define BOARD_SIZE 20

// Define the number of generations to simulate
#define NUM_GENERATIONS 100

// Create a 2D array to represent the game board
int board[BOARD_SIZE][BOARD_SIZE];

// Function to initialize the game board with random values
void initialize_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = rand() % 2;
    }
  }
}

// Function to print the game board to the console
void print_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }
}

// Function to count the number of living neighbors for a given cell
int count_neighbors(int x, int y) {
  int count = 0;

  // Check all 8 surrounding cells
  for (int i = x - 1; i <= x + 1; i++) {
    for (int j = y - 1; j <= y + 1; j++) {
      // Make sure we don't go out of bounds
      if (i < 0 || i >= BOARD_SIZE || j < 0 || j >= BOARD_SIZE) {
        continue;
      }

      // Skip the cell itself
      if (i == x && j == y) {
        continue;
      }

      // Increment the count if the neighbor is alive
      if (board[i][j] == 1) {
        count++;
      }
    }
  }

  return count;
}

// Function to update the game board to the next generation
void update_board() {
  // Create a temporary board to store the new values
  int new_board[BOARD_SIZE][BOARD_SIZE];

  // Iterate over each cell on the game board
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      // Count the number of living neighbors for the current cell
      int neighbors = count_neighbors(i, j);

      // Apply the rules of the Game of Life
      if (board[i][j] == 1) {
        // If the cell is alive, it will survive if it has 2 or 3 living neighbors
        if (neighbors == 2 || neighbors == 3) {
          new_board[i][j] = 1;
        } else {
          // Otherwise, it will die
          new_board[i][j] = 0;
        }
      } else {
        // If the cell is dead, it will come to life if it has exactly 3 living neighbors
        if (neighbors == 3) {
          new_board[i][j] = 1;
        } else {
          // Otherwise, it will remain dead
          new_board[i][j] = 0;
        }
      }
    }
  }

  // Copy the new board values to the original board
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = new_board[i][j];
    }
  }
}

// Main function
int main() {
  // Initialize the game board with random values
  initialize_board();

  // Print the initial game board
  printf("Initial game board:\n");
  print_board();

  // Simulate the Game of Life for a number of generations
  for (int i = 0; i < NUM_GENERATIONS; i++) {
    // Update the game board to the next generation
    update_board();

    // Print the game board after each generation
    printf("\nGeneration %d:\n", i + 1);
    print_board();
  }

  return 0;
}