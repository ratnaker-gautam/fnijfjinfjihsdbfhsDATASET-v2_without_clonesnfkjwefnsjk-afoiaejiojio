//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the dimensions of the game board.
#define WIDTH 50
#define HEIGHT 50

// Define the number of generations to simulate.
#define GENERATIONS 100

// Create a random initial state for the game board.
void init_board(int board[][WIDTH]) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = rand() % 2;
    }
  }
}

// Print the game board to the console.
void print_board(int board[][WIDTH]) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%d", board[i][j]);
    }
    printf("\n");
  }
}

// Count the number of living neighbors of a cell.
int count_neighbors(int board[][WIDTH], int x, int y) {
  int count = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0) {
        continue;
      }
      int neighbor_x = x + i;
      int neighbor_y = y + j;
      if (neighbor_x < 0 || neighbor_x >= WIDTH) {
        continue;
      }
      if (neighbor_y < 0 || neighbor_y >= HEIGHT) {
        continue;
      }
      count += board[neighbor_x][neighbor_y];
    }
  }
  return count;
}

// Update the game board to the next generation.
void update_board(int board[][WIDTH]) {
  int new_board[HEIGHT][WIDTH];
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int neighbors = count_neighbors(board, i, j);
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
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = new_board[i][j];
    }
  }
}

int main() {
  // Initialize the random number generator.
  srand(time(NULL));

  // Create the game board.
  int board[HEIGHT][WIDTH];

  // Initialize the game board to a random initial state.
  init_board(board);

  // Print the initial state of the game board.
  print_board(board);

  // Update the game board to the next generation.
  for (int i = 0; i < GENERATIONS; i++) {
    update_board(board);
  }

  // Print the final state of the game board.
  print_board(board);

  return 0;
}