//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the game board
#define WIDTH 80
#define HEIGHT 25

// Define the number of generations to simulate
#define GENERATIONS 100

// Create a game board
int board[HEIGHT][WIDTH];

// Initialize the game board with random values
void init_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = rand() % 2;
    }
  }
}

// Print the game board to the console
void print_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%d", board[i][j]);
    }
    printf("\n");
  }
}

// Count the number of living neighbors of a cell
int count_neighbors(int x, int y) {
  int count = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0) {
        continue;
      }
      int nx = x + i;
      int ny = y + j;
      if (nx < 0 || nx >= WIDTH || ny < 0 || ny >= HEIGHT) {
        continue;
      }
      count += board[ny][nx];
    }
  }
  return count;
}

// Update the game board based on the rules of the Game of Life
void update_board() {
  int new_board[HEIGHT][WIDTH];
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int neighbors = count_neighbors(i, j);
      if (board[i][j] == 1) {
        if (neighbors == 2 || neighbors == 3) {
          new_board[i][j] = 1;
        } else {
          new_board[i][j] = 0;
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

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the game board
  init_board();

  // Print the initial game board
  printf("Initial board:\n");
  print_board();

  // Simulate the Game of Life for a number of generations
  for (int i = 0; i < GENERATIONS; i++) {
    // Update the game board
    update_board();

    // Print the updated game board
    printf("\nGeneration %d:\n", i + 1);
    print_board();
  }

  return 0;
}