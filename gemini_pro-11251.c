//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Size of the game board
#define SIZE 20

// Number of generations to simulate
#define GENERATIONS 100

// Probability of a cell being alive at the start of the simulation
#define PROBABILITY 0.5

// Create the game board
int board[SIZE][SIZE];

// Initialize the game board with random values
void init_board() {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      board[i][j] = (rand() < RAND_MAX * PROBABILITY) ? 1 : 0;
    }
  }
}

// Print the game board
void print_board() {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }
}

// Count the number of living neighbors of a cell
int count_neighbors(int x, int y) {
  int count = 0;
  for (int i = x - 1; i <= x + 1; i++) {
    for (int j = y - 1; j <= y + 1; j++) {
      if (i >= 0 && i < SIZE && j >= 0 && j < SIZE && !(i == x && j == y) && board[i][j]) {
        count++;
      }
    }
  }
  return count;
}

// Update the game board based on the rules of the Game of Life
void update_board() {
  int new_board[SIZE][SIZE];
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      int neighbors = count_neighbors(i, j);
      if (board[i][j]) {
        new_board[i][j] = (neighbors == 2 || neighbors == 3) ? 1 : 0;
      } else {
        new_board[i][j] = (neighbors == 3) ? 1 : 0;
      }
    }
  }
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      board[i][j] = new_board[i][j];
    }
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the game board
  init_board();

  // Print the initial game board
  printf("Initial game board:\n");
  print_board();

  // Simulate the game of life for a number of generations
  for (int i = 0; i < GENERATIONS; i++) {
    // Update the game board
    update_board();

    // Print the updated game board
    printf("\nGeneration %d:\n", i + 1);
    print_board();
  }

  return 0;
}