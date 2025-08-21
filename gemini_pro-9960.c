//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// The game board
int board[100][100];

// The number of rows and columns in the game board
int rows = 100;
int cols = 100;

// The number of generations to run the game for
int generations = 100;

// Function to print the game board
void print_board() {
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }
}

// Function to update the game board
void update_board() {
  int new_board[rows][cols];

  // Loop through each cell in the game board
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      // Count the number of living neighbors
      int neighbors = 0;
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          // Ignore the cell itself
          if (k == 0 && l == 0) {
            continue;
          }
          // Check if the neighbor is within the bounds of the game board
          int x = i + k;
          int y = j + l;
          if (x < 0 || x >= rows || y < 0 || y >= cols) {
            continue;
          }
          // Count the neighbor if it is alive
          if (board[x][y] == 1) {
            neighbors++;
          }
        }
      }

      // Update the cell based on the number of living neighbors
      if (board[i][j] == 1) {
        // A living cell with 2 or 3 living neighbors survives
        if (neighbors == 2 || neighbors == 3) {
          new_board[i][j] = 1;
        }
        // Otherwise, the cell dies
        else {
          new_board[i][j] = 0;
        }
      } else {
        // A dead cell with exactly 3 living neighbors is born
        if (neighbors == 3) {
          new_board[i][j] = 1;
        }
        // Otherwise, the cell remains dead
        else {
          new_board[i][j] = 0;
        }
      }
    }
  }

  // Copy the new board to the old board
  memcpy(board, new_board, sizeof(board));
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the game board with random values
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      board[i][j] = rand() % 2;
    }
  }

  // Print the game board
  print_board();

  // Update the game board for a number of generations
  for (int i = 0; i < generations; i++) {
    update_board();
  }

  // Print the game board
  print_board();

  return 0;
}