//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 20
#define GENERATIONS 100

// Create the game board
int board[BOARD_SIZE][BOARD_SIZE];

// Initialize the game board
void init_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = 0;
    }
  }
}

// Print the game board
void print_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c", board[i][j] ? 'X' : ' ');
    }
    printf("\n");
  }
}

// Get the number of neighbors of a cell
int get_neighbors(int i, int j) {
  int neighbors = 0;

  for (int k = -1; k <= 1; k++) {
    for (int l = -1; l <= 1; l++) {
      if (k == 0 && l == 0) {
        continue;
      }

      int x = i + k;
      int y = j + l;

      if (x < 0 || x >= BOARD_SIZE || y < 0 || y >= BOARD_SIZE) {
        continue;
      }

      neighbors += board[x][y];
    }
  }

  return neighbors;
}

// Update the game board
void update_board() {
  int new_board[BOARD_SIZE][BOARD_SIZE];

  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      int neighbors = get_neighbors(i, j);

      // Apply the rules of the Game of Life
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

  // Copy the new board to the old board
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = new_board[i][j];
    }
  }
}

// Run the Game of Life
void run_game_of_life() {
  init_board();

  // Place some initial cells on the board
  board[10][10] = 1;
  board[10][11] = 1;
  board[10][12] = 1;

  // Run the game for a number of generations
  for (int i = 0; i < GENERATIONS; i++) {
    print_board();
    printf("\n");
    update_board();
  }
}

int main() {
  run_game_of_life();

  return 0;
}