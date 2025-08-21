//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: calm
#include <stdio.h>
#include <stdlib.h>

// Function to draw the game board
void draw_board(int rows, int cols) {
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      printf("   %d", i * cols + j);
    }
    printf("\n");
  }
}

// Function to update the game state
void update_state(int rows, int cols, int *state) {
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      int alive_neighbors = 0;
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (i + k >= 0 && i + k < rows && j + l >= 0 && j + l < cols && state[i + k * cols + j + l] == 1) {
            alive_neighbors++;
          }
        }
      }
      state[i * cols + j] = (alive_neighbors == 2 || alive_neighbors == 3) ? 1 : 0;
    }
  }
}

// Function to run the game loop
void run_game(int rows, int cols) {
  int state[rows * cols];
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      state[i * cols + j] = 1;
    }
  }
  for (int generation = 0; generation < 100; generation++) {
    update_state(rows, cols, state);
    draw_board(rows, cols);
    printf("Generation %d\n", generation);
  }
}

int main() {
  int rows = 20;
  int cols = 20;
  run_game(rows, cols);
  return 0;
}