//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Board size
#define WIDTH 80
#define HEIGHT 24

// Number of generations to simulate
#define GENERATIONS 100

// Cell states
#define DEAD 0
#define ALIVE 1

// Board
int board[HEIGHT][WIDTH];

// Function to print the board
void print_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", board[i][j] ? '#' : '.');
    }
    printf("\n");
  }
}

// Function to update the board
void update_board() {
  int new_board[HEIGHT][WIDTH];

  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int neighbors = 0;

      // Count the number of living neighbors
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (k == 0 && l == 0) continue;
          if (i + k >= 0 && i + k < HEIGHT && j + l >= 0 && j + l < WIDTH) {
            neighbors += board[i + k][j + l];
          }
        }
      }

      // Update the cell state
      switch (board[i][j]) {
        case DEAD:
          if (neighbors == 3) new_board[i][j] = ALIVE;
          else new_board[i][j] = DEAD;
          break;
        case ALIVE:
          if (neighbors < 2 || neighbors > 3) new_board[i][j] = DEAD;
          else new_board[i][j] = ALIVE;
          break;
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
  // Initialize the board with random cells
  srand(time(NULL));
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = rand() % 2;
    }
  }

  // Print the board
  print_board();

  // Update the board
  for (int i = 0; i < GENERATIONS; i++) {
    update_board();
    print_board();
  }

  return 0;
}