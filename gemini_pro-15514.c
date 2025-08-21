//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board size
#define BOARD_WIDTH 80
#define BOARD_HEIGHT 25

// Define the number of generations to simulate
#define NUM_GENERATIONS 100

// Define the probability of a cell being alive at the start of the simulation
#define INITIAL_ALIVE_PROBABILITY 0.5

// Initialize the game board with a random distribution of alive and dead cells
void initialize_board(int board[][BOARD_HEIGHT]) {
  for (int i = 0; i < BOARD_WIDTH; i++) {
    for (int j = 0; j < BOARD_HEIGHT; j++) {
      board[i][j] = (rand() / (RAND_MAX + 1.0)) < INITIAL_ALIVE_PROBABILITY ? 1 : 0;
    }
  }
}

// Count the number of living neighbors of a cell
int count_living_neighbors(int board[][BOARD_HEIGHT], int x, int y) {
  int count = 0;

  // Iterate over the 8 neighboring cells
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      // Check if the neighbor is within the bounds of the board
      if (x + i >= 0 && x + i < BOARD_WIDTH && y + j >= 0 && y + j < BOARD_HEIGHT) {
        // Count the neighbor if it is alive
        if (board[x + i][y + j]) {
          count++;
        }
      }
    }
  }

  // Subtract 1 from the count to account for the cell itself
  count--;

  return count;
}

// Update the state of a cell based on the rules of the Game of Life
int update_cell(int board[][BOARD_HEIGHT], int x, int y) {
  int living_neighbors = count_living_neighbors(board, x, y);

  // Apply the rules of the Game of Life
  if (board[x][y]) {
    // If the cell is alive, it will die if it has less than 2 or more than 3 living neighbors
    return living_neighbors < 2 || living_neighbors > 3 ? 0 : 1;
  } else {
    // If the cell is dead, it will come to life if it has exactly 3 living neighbors
    return living_neighbors == 3 ? 1 : 0;
  }
}

// Simulate the Game of Life for a given number of generations
void simulate_life(int board[][BOARD_HEIGHT]) {
  // Create a temporary board to store the next generation
  int next_board[BOARD_WIDTH][BOARD_HEIGHT];

  // Iterate over each cell in the board
  for (int i = 0; i < BOARD_WIDTH; i++) {
    for (int j = 0; j < BOARD_HEIGHT; j++) {
      // Update the cell's state based on the rules of the Game of Life
      next_board[i][j] = update_cell(board, i, j);
    }
  }

  // Copy the temporary board to the original board
  for (int i = 0; i < BOARD_WIDTH; i++) {
    for (int j = 0; j < BOARD_HEIGHT; j++) {
      board[i][j] = next_board[i][j];
    }
  }
}

// Print the game board to the console
void print_board(int board[][BOARD_HEIGHT]) {
  for (int i = 0; i < BOARD_WIDTH; i++) {
    for (int j = 0; j < BOARD_HEIGHT; j++) {
      printf("%c", board[i][j] ? '#' : ' ');
    }
    printf("\n");
  }
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create a game board
  int board[BOARD_WIDTH][BOARD_HEIGHT];

  // Initialize the game board
  initialize_board(board);

  // Simulate the Game of Life for a given number of generations
  for (int i = 0; i < NUM_GENERATIONS; i++) {
    simulate_life(board);
  }

  // Print the final state of the board to the console
  print_board(board);

  return 0;
}