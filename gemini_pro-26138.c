//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// The game board
char board[HEIGHT][WIDTH];

// Initialize the game board
void init_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = (rand() % 2) ? '*' : ' ';
    }
  }
}

// Display the game board
void display_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", board[i][j]);
    }
    printf("\n");
  }
}

// Update the game board
void update_board() {
  char new_board[HEIGHT][WIDTH];

  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int num_neighbors = 0;

      // Count the number of neighbors
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (i + k >= 0 && i + k < HEIGHT && j + l >= 0 && j + l < WIDTH &&
              board[i + k][j + l] == '*') {
            num_neighbors++;
          }
        }
      }

      // Update the cell
      if (board[i][j] == '*') {
        if (num_neighbors < 2 || num_neighbors > 3) {
          new_board[i][j] = ' ';
        } else {
          new_board[i][j] = '*';
        }
      } else {
        if (num_neighbors == 3) {
          new_board[i][j] = '*';
        } else {
          new_board[i][j] = ' ';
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

  // Display the game board
  display_board();

  // Update the game board
  while (1) {
    update_board();

    // Display the game board
    display_board();

    // Sleep for 100 milliseconds
    usleep(100000);
  }

  return 0;
}