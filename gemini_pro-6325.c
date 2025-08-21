//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// The game board
int board[HEIGHT][WIDTH];

// Function to initialize the game board
void init_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = 0;
    }
  }
}

// Function to display the game board
void display_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", board[i][j] ? '#' : ' ');
    }
    printf("\n");
  }
}

// Function to update the game board
void update_board() {
  int new_board[HEIGHT][WIDTH];

  // Loop through each cell
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      // Count the number of living neighbors
      int neighbors = 0;
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (k == 0 && l == 0) continue;
          if (i + k >= 0 && i + k < HEIGHT && j + l >= 0 && j + l < WIDTH) {
            neighbors += board[i + k][j + l];
          }
        }
      }

      // Apply the rules of the game
      if (board[i][j]) {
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

  // Copy the new board to the old board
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

  // Randomly populate the game board
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = rand() % 2;
    }
  }

  // Display the initial game board
  display_board();

  // Run the game loop
  while (1) {
    // Update the game board
    update_board();

    // Display the updated game board
    display_board();

    // Sleep for 100 milliseconds
    usleep(100000);
  }

  return 0;
}