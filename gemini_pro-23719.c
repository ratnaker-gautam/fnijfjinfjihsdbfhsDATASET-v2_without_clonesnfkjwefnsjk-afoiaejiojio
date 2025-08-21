//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board size
#define BOARD_SIZE 20

// Define the number of generations
#define GENERATIONS 100

// Create the game board
int board[BOARD_SIZE][BOARD_SIZE];

// Initialize the game board with random values
void init_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = rand() % 2;
    }
  }
}

// Print the game board to the console
void print_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }
}

// Count the number of live neighbors for a given cell
int count_neighbors(int x, int y) {
  int count = 0;
  for (int i = x - 1; i <= x + 1; i++) {
    for (int j = y - 1; j <= y + 1; j++) {
      if (i >= 0 && i < BOARD_SIZE && j >= 0 && j < BOARD_SIZE && !(i == x && j == y) && board[i][j] == 1) {
        count++;
      }
    }
  }
  return count;
}

// Update the game board based on the rules of Conway's Game of Life
void update_board() {
  int new_board[BOARD_SIZE][BOARD_SIZE];
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      int neighbors = count_neighbors(i, j);
      if (board[i][j] == 1) {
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

  // Copy the new board over the old board
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = new_board[i][j];
    }
  }
}

// Run the Game of Life for a specified number of generations
void run_game(int generations) {
  for (int i = 0; i < generations; i++) {
    printf("Generation %d:\n", i + 1);
    print_board();
    printf("\n");
    update_board();
  }
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the game board
  init_board();

  // Run the Game of Life for 100 generations
  run_game(GENERATIONS);

  return 0;
}