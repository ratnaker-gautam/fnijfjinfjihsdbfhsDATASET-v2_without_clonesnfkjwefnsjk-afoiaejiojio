//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the board size
#define BOARD_WIDTH 80
#define BOARD_HEIGHT 25

// Define the number of iterations
#define ITERATIONS 100

// Define the cell states
#define CELL_DEAD 0
#define CELL_ALIVE 1

// Create the game board
int board[BOARD_WIDTH][BOARD_HEIGHT];

// Initialize the game board
void init_board() {
  for (int i = 0; i < BOARD_WIDTH; i++) {
    for (int j = 0; j < BOARD_HEIGHT; j++) {
      board[i][j] = CELL_DEAD;
    }
  }
}

// Print the game board
void print_board() {
  for (int i = 0; i < BOARD_WIDTH; i++) {
    for (int j = 0; j < BOARD_HEIGHT; j++) {
      if (board[i][j] == CELL_DEAD) {
        printf(".");
      } else {
        printf("#");
      }
    }
    printf("\n");
  }
}

// Get the number of living neighbors of a cell
int get_num_living_neighbors(int x, int y) {
  int num_living_neighbors = 0;

  for (int i = x - 1; i <= x + 1; i++) {
    for (int j = y - 1; j <= y + 1; j++) {
      if (i >= 0 && i < BOARD_WIDTH && j >= 0 && j < BOARD_HEIGHT && !(i == x && j == y) && board[i][j] == CELL_ALIVE) {
        num_living_neighbors++;
      }
    }
  }

  return num_living_neighbors;
}

// Update the game board
void update_board() {
  // Create a temporary board to store the new cell states
  int new_board[BOARD_WIDTH][BOARD_HEIGHT];

  for (int i = 0; i < BOARD_WIDTH; i++) {
    for (int j = 0; j < BOARD_HEIGHT; j++) {
      // Get the number of living neighbors of the cell
      int num_living_neighbors = get_num_living_neighbors(i, j);

      // Update the cell state based on the number of living neighbors
      if (board[i][j] == CELL_ALIVE) {
        if (num_living_neighbors < 2 || num_living_neighbors > 3) {
          new_board[i][j] = CELL_DEAD;
        } else {
          new_board[i][j] = CELL_ALIVE;
        }
      } else {
        if (num_living_neighbors == 3) {
          new_board[i][j] = CELL_ALIVE;
        } else {
          new_board[i][j] = CELL_DEAD;
        }
      }
    }
  }

  // Copy the new board to the old board
  for (int i = 0; i < BOARD_WIDTH; i++) {
    for (int j = 0; j < BOARD_HEIGHT; j++) {
      board[i][j] = new_board[i][j];
    }
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the game board
  init_board();

  // Randomly populate the game board with living cells
  for (int i = 0; i < BOARD_WIDTH; i++) {
    for (int j = 0; j < BOARD_HEIGHT; j++) {
      if (rand() % 100 < 20) {
        board[i][j] = CELL_ALIVE;
      }
    }
  }

  // Print the initial game board
  print_board();

  // Update the game board ITERATIONS times
  for (int i = 0; i < ITERATIONS; i++) {
    update_board();
    printf("\n");
    print_board();
  }

  return 0;
}