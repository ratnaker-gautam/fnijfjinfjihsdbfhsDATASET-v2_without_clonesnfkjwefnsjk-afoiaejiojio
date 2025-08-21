//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the game board
#define WIDTH  80
#define HEIGHT 24

// Define the number of generations to simulate
#define GENERATIONS 100

// Define the characters to use for representing cells
#define DEAD_CELL  '.'
#define LIVE_CELL  '*'
#define ROOK      '@'

// Define the rules of the game
#define BIRTH_LIMIT 3
#define SURVIVAL_LIMIT 2

// Create the game board
char board[HEIGHT][WIDTH];

// Initialize the game board
void init_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = DEAD_CELL;
    }
  }
}

// Get the number of live neighbors of a cell
int get_num_live_neighbors(int x, int y) {
  int num_live_neighbors = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0) {
        continue;
      }
      int neighbor_x = x + i;
      int neighbor_y = y + j;
      if (neighbor_x < 0 || neighbor_x >= HEIGHT || neighbor_y < 0 || neighbor_y >= WIDTH) {
        continue;
      }
      if (board[neighbor_x][neighbor_y] == LIVE_CELL) {
        num_live_neighbors++;
      }
    }
  }
  return num_live_neighbors;
}

// Update the game board to the next generation
void update_board() {
  char new_board[HEIGHT][WIDTH];
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int num_live_neighbors = get_num_live_neighbors(i, j);
      if (board[i][j] == LIVE_CELL) {
        if (num_live_neighbors < SURVIVAL_LIMIT || num_live_neighbors > BIRTH_LIMIT) {
          new_board[i][j] = DEAD_CELL;
        } else {
          new_board[i][j] = LIVE_CELL;
        }
      } else {
        if (num_live_neighbors == BIRTH_LIMIT) {
          new_board[i][j] = LIVE_CELL;
        } else {
          new_board[i][j] = DEAD_CELL;
        }
      }
    }
  }
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = new_board[i][j];
    }
  }
}

// Print the game board to the console
void print_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", board[i][j]);
    }
    printf("\n");
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the game board
  init_board();

  // Place a random number of live cells on the board
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (rand() % 100 < 50) {
        board[i][j] = LIVE_CELL;
      }
    }
  }

  // Simulate the game of life for the specified number of generations
  for (int i = 0; i < GENERATIONS; i++) {
    update_board();
    print_board();
    printf("\n");
  }

  return 0;
}