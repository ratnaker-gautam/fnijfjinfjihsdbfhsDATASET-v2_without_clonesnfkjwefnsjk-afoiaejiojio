//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// Define the board dimensions
#define WIDTH 80
#define HEIGHT 25

// Define the number of generations
#define GENERATIONS 1000

// Define the cell states
#define DEAD 0
#define ALIVE 1

// Create the board
int board[HEIGHT][WIDTH];

// Initialize the board
void init_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = DEAD;
    }
  }
}

// Print the board
void print_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", board[i][j] == DEAD ? '.' : 'X');
    }
    printf("\n");
  }
}

// Count the number of living neighbors of a cell
int count_neighbors(int x, int y) {
  int count = 0;
  for (int i = x - 1; i <= x + 1; i++) {
    for (int j = y - 1; j <= y + 1; j++) {
      if (i >= 0 && i < HEIGHT && j >= 0 && j < WIDTH && board[i][j] == ALIVE) {
        count++;
      }
    }
  }
  return count;
}

// Update the board according to the rules of the Game of Life
void update_board() {
  int new_board[HEIGHT][WIDTH];

  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int neighbors = count_neighbors(i, j);
      if (board[i][j] == ALIVE) {
        if (neighbors < 2 || neighbors > 3) {
          new_board[i][j] = DEAD;
        } else {
          new_board[i][j] = ALIVE;
        }
      } else {
        if (neighbors == 3) {
          new_board[i][j] = ALIVE;
        } else {
          new_board[i][j] = DEAD;
        }
      }
    }
  }

  memcpy(board, new_board, sizeof(board));
}

// Run the Game of Life for a number of generations
void run_game(int generations) {
  for (int i = 0; i < generations; i++) {
    update_board();
    print_board();
    printf("\n");
  }
}

// Main function
int main(int argc, char** argv) {
  // Initialize the board
  init_board();

  // Set up the initial pattern
  board[10][10] = ALIVE;
  board[10][11] = ALIVE;
  board[10][12] = ALIVE;
  board[11][10] = ALIVE;
  board[11][12] = ALIVE;
  board[12][10] = ALIVE;
  board[12][11] = ALIVE;
  board[12][12] = ALIVE;

  // Run the game
  run_game(GENERATIONS);

  return 0;
}