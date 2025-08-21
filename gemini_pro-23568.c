//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Dimensions of the game board
#define WIDTH 80
#define HEIGHT 24

// Number of generations to simulate
#define GENERATIONS 100

// Define the cell states
#define DEAD 0
#define ALIVE 1

// Create the game board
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
      printf("%c", board[i][j] ? '#' : '.');
    }
    printf("\n");
  }
}

// Count the number of living neighbors of a cell
int count_neighbors(int x, int y) {
  int count = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0) continue;
      int nx = x + i;
      int ny = y + j;
      if (nx >= 0 && nx < HEIGHT && ny >= 0 && ny < WIDTH) {
        count += board[nx][ny];
      }
    }
  }
  return count;
}

// Update the game board according to the rules of the Game of Life
void update_board() {
  int new_board[HEIGHT][WIDTH];

  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int neighbors = count_neighbors(i, j);

      // Apply the rules of the Game of Life
      if (board[i][j] == ALIVE) {
        if (neighbors < 2 || neighbors > 3) {
          new_board[i][j] = DEAD;
        } else {
          new_board[i][j] = ALIVE;
        }
      } else {
        if (neighbors == 3) {
          new_board[i][j] = ALIVE;
        } else {
          new_board[i][j] = DEAD;
        }
      }
    }
  }

  // Copy the new board to the old board
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = new_board[i][j];
    }
  }
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the game board
  init_board();

  // Print the initial game board
  print_board();

  // Simulate the game of life for a number of generations
  for (int i = 0; i < GENERATIONS; i++) {
    // Update the game board
    update_board();

    // Print the updated game board
    print_board();
  }

  return 0;
}