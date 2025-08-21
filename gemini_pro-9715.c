//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: random
#include <stdio.h>
#include <stdlib.h>

// The game board
int board[20][20];

// The number of rows and columns in the game board
int rows = 20;
int cols = 20;

// The number of generations to run the game for
int generations = 100;

// Initialize the game board with random values
void init_board() {
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      board[i][j] = rand() % 2;
    }
  }
}

// Print the current state of the game board
void print_board() {
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }
  printf("\n");
}

// Count the number of alive neighbors of a cell
int count_neighbors(int x, int y) {
  int neighbors = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0) {
        continue;
      }
      int nx = x + i;
      int ny = y + j;
      if (nx < 0 || nx >= rows || ny < 0 || ny >= cols) {
        continue;
      }
      neighbors += board[nx][ny];
    }
  }
  return neighbors;
}

// Update the state of a cell based on the number of alive neighbors
void update_cell(int x, int y) {
  int neighbors = count_neighbors(x, y);
  if (board[x][y] == 0) {
    if (neighbors == 3) {
      board[x][y] = 1;
    }
  } else {
    if (neighbors < 2 || neighbors > 3) {
      board[x][y] = 0;
    }
  }
}

// Run the game for a number of generations
void run_game() {
  for (int g = 0; g < generations; g++) {
    printf("Generation %d\n", g);
    print_board();

    // Update the state of each cell
    for (int i = 0; i < rows; i++) {
      for (int j = 0; j < cols; j++) {
        update_cell(i, j);
      }
    }
  }
}

int main() {
  init_board();
  run_game();
  return 0;
}