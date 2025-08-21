//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ROWS 20
#define COLS 30

// The game board
bool board[ROWS][COLS];

// Initialize the game board
void init_board() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      // Initialize each cell to dead
      board[i][j] = false;
    }
  }
}

// Print the game board
void print_board() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      // Print the cell as a character
      printf("%c", board[i][j] ? 'O' : ' ');
    }
    printf("\n");
  }
}

// Update the game board
void update_board() {
  // Create a temporary board to store the new values
  bool temp_board[ROWS][COLS];

  // Iterate over each cell
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      // Count the number of live neighbors
      int neighbors = 0;
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          // Skip the cell itself
          if (k == 0 && l == 0) {
            continue;
          }
          // Check if the neighbor is within the bounds of the board
          int row = i + k;
          int col = j + l;
          if (row >= 0 && row < ROWS && col >= 0 && col < COLS) {
            // Increment the neighbor count if the neighbor is alive
            if (board[row][col]) {
              neighbors++;
            }
          }
        }
      }

      // Apply the game of life rules
      if (board[i][j]) {
        // A live cell with 2 or 3 neighbors survives
        if (neighbors == 2 || neighbors == 3) {
          temp_board[i][j] = true;
        } else {
          // Otherwise, it dies
          temp_board[i][j] = false;
        }
      } else {
        // A dead cell with exactly 3 neighbors comes to life
        if (neighbors == 3) {
          temp_board[i][j] = true;
        } else {
          // Otherwise, it remains dead
          temp_board[i][j] = false;
        }
      }
    }
  }

  // Copy the temporary board to the game board
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      board[i][j] = temp_board[i][j];
    }
  }
}

// Main game loop
int main() {
  // Initialize the game board
  init_board();

  // Set the initial pattern
  // Blinker
  board[10][10] = true;
  board[10][11] = true;
  board[10][12] = true;

  // Run the game loop
  for (int i = 0; i < 100; i++) {
    // Print the game board
    print_board();

    // Update the game board
    update_board();

    // Pause the game for 1 second
    // (For a smoother animation, adjust the sleep time)
    sleep(1);
  }

  return 0;
}