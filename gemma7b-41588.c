//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 10

// Define the Percolation Board
int board[BOARD_SIZE][BOARD_SIZE];

// Define the Percolation Function
void percolate(int x, int y) {
  // If the cell is not occupied or it has already percolated, return
  if (board[x][y] != 0 || board[x][y] == 2) {
    return;
  }

  // Mark the cell as occupied
  board[x][y] = 1;

  // Percolate horizontally
  percolate(x - 1, y);
  percolate(x + 1, y);

  // Percolate vertically
  percolate(x, y - 1);
  percolate(x, y + 1);
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create the percolation board
  for (int x = 0; x < BOARD_SIZE; x++) {
    for (int y = 0; y < BOARD_SIZE; y++) {
      board[x][y] = 0;
    }
  }

  // Occupy a random number of cells
  int num_cells = rand() % (BOARD_SIZE * BOARD_SIZE);
  for (int i = 0; i < num_cells; i++) {
    board[rand() % BOARD_SIZE][rand() % BOARD_SIZE] = 1;
  }

  // Percolate the cells
  for (int x = 0; x < BOARD_SIZE; x++) {
    for (int y = 0; y < BOARD_SIZE; y++) {
      if (board[x][y] == 1) {
        percolate(x, y);
      }
    }
  }

  // Print the percolated board
  for (int x = 0; x < BOARD_SIZE; x++) {
    for (int y = 0; y < BOARD_SIZE; y++) {
      printf("%d ", board[x][y]);
    }
    printf("\n");
  }

  return 0;
}