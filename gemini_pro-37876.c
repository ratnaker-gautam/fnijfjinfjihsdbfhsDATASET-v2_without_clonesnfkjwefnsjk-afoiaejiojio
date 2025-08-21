//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

#define HEIGHT 30
#define WIDTH 60
#define MAX_ITER 1000

// Create a 2D array to represent the game board
char board[HEIGHT][WIDTH];

// Initialize the game board with random values
void init_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = rand() % 2;
    }
  }
}

// Display the game board
void display_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", board[i][j] ? 'O' : ' ');
    }
    printf("\n");
  }
}

// Update the game board according to the rules of the Game of Life
void update_board() {
  char new_board[HEIGHT][WIDTH];

  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int neighbors = 0;
      // Count the number of neighbors that are alive
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (k == 0 && l == 0) {
            continue;
          }
          if (i + k >= 0 && i + k < HEIGHT && j + l >= 0 && j + l < WIDTH && board[i + k][j + l]) {
            neighbors++;
          }
        }
      }

      // Update the cell according to the rules of the Game of Life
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

int main() {
  // Initialize the game board
  init_board();

  // Display the initial game board
  display_board();

  // Update the game board MAX_ITER times
  for (int i = 0; i < MAX_ITER; i++) {
    update_board();

    // Display the updated game board
    display_board();
  }

  return 0;
}