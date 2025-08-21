//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the size of the game board
#define BOARD_SIZE 20

// Define the number of generations to simulate
#define NUM_GENERATIONS 10

typedef bool cell_t;

void draw_board(cell_t board[BOARD_SIZE][BOARD_SIZE]) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c", board[i][j] ? 'O' : ' ');
    }
    printf("\n");
  }
  printf("\n");
}

bool is_alive(cell_t board[BOARD_SIZE][BOARD_SIZE], int i, int j) {
  return (i >= 0 && i < BOARD_SIZE && j >= 0 && j < BOARD_SIZE && board[i][j]);
}

int count_neighbors(cell_t board[BOARD_SIZE][BOARD_SIZE], int i, int j) {
  int count = 0;
  for (int di = -1; di <= 1; di++) {
    for (int dj = -1; dj <= 1; dj++) {
      if (di == 0 && dj == 0) {
        continue;
      }
      if (is_alive(board, i + di, j + dj)) {
        count++;
      }
    }
  }
  return count;
}

void update_board(cell_t board[BOARD_SIZE][BOARD_SIZE]) {
  cell_t new_board[BOARD_SIZE][BOARD_SIZE];
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      int neighbors = count_neighbors(board, i, j);
      if (is_alive(board, i, j)) {
        new_board[i][j] = (neighbors == 2 || neighbors == 3);
      } else {
        new_board[i][j] = (neighbors == 3);
      }
    }
  }
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = new_board[i][j];
    }
  }
}

int main() {
  // Initialize the game board with a random pattern
  cell_t board[BOARD_SIZE][BOARD_SIZE];
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = (rand() % 2);
    }
  }

  // Simulate the game of life for NUM_GENERATIONS generations
  for (int generation = 0; generation < NUM_GENERATIONS; generation++) {
    printf("Generation %d:\n", generation);
    draw_board(board);
    update_board(board);
  }

  return 0;
}