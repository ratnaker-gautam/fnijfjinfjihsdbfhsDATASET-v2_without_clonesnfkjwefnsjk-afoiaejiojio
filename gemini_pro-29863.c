//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20
#define MAX_NEIGHBORS 8

// The game board
int board[SIZE][SIZE];

// Initialize the game board
void init_board() {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      board[i][j] = 0;
    }
  }
}

// Print the game board
void print_board() {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }
}

// Get the number of living neighbors for a cell
int get_num_neighbors(int x, int y) {
  int num_neighbors = 0;

  // Check all the cells around the given cell
  for (int i = x - 1; i <= x + 1; i++) {
    for (int j = y - 1; j <= y + 1; j++) {
      // Make sure we don't go out of bounds
      if (i < 0 || i >= SIZE || j < 0 || j >= SIZE) {
        continue;
      }

      // Don't count the cell itself
      if (i == x && j == y) {
        continue;
      }

      // Increment the number of neighbors if the cell is alive
      if (board[i][j] == 1) {
        num_neighbors++;
      }
    }
  }

  return num_neighbors;
}

// Update the game board based on the rules of the Game of Life
void update_board() {
  // Create a temporary board to store the new values
  int new_board[SIZE][SIZE];

  // Loop through each cell on the game board
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      // Get the number of living neighbors for the cell
      int num_neighbors = get_num_neighbors(i, j);

      // Apply the rules of the Game of Life
      if (board[i][j] == 1) {
        // A living cell with 2 or 3 neighbors survives
        if (num_neighbors == 2 || num_neighbors == 3) {
          new_board[i][j] = 1;
        } else {
          // A living cell with less than 2 or more than 3 neighbors dies
          new_board[i][j] = 0;
        }
      } else {
        // A dead cell with exactly 3 neighbors comes to life
        if (num_neighbors == 3) {
          new_board[i][j] = 1;
        } else {
          // A dead cell with less than 3 neighbors remains dead
          new_board[i][j] = 0;
        }
      }
    }
  }

  // Copy the new board to the original board
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      board[i][j] = new_board[i][j];
    }
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the game board with a random pattern
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      board[i][j] = rand() % 2;
    }
  }

  // Print the initial game board
  printf("Initial game board:\n");
  print_board();

  // Run the Game of Life for 10 generations
  for (int i = 0; i < 10; i++) {
    // Update the game board
    update_board();

    // Print the game board
    printf("\nGeneration %d:\n", i + 1);
    print_board();
  }

  return 0;
}