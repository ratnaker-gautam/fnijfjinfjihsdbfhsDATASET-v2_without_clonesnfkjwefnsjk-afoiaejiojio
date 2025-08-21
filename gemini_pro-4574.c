//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Game of Life constants
#define WIDTH 80
#define HEIGHT 24
#define GENERATIONS 1000

// Create a 2D array to represent the game board
int board[HEIGHT][WIDTH];

// Initialize the game board with random values
void initBoard() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      board[y][x] = rand() % 2;
    }
  }
}

// Print the game board to the console
void printBoard() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      printf("%d", board[y][x]);
    }
    printf("\n");
  }
}

// Update the game board based on the rules of the Game of Life
void updateBoard() {
  int newBoard[HEIGHT][WIDTH];

  // Iterate over each cell in the game board
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      // Count the number of living neighbors
      int neighbors = 0;
      for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
          if (i == 0 && j == 0) {
            continue;
          }

          int neighborX = x + i;
          int neighborY = y + j;

          // Wrap around the edges of the game board
          if (neighborX < 0) {
            neighborX = WIDTH - 1;
          } else if (neighborX >= WIDTH) {
            neighborX = 0;
          }

          if (neighborY < 0) {
            neighborY = HEIGHT - 1;
          } else if (neighborY >= HEIGHT) {
            neighborY = 0;
          }

          neighbors += board[neighborY][neighborX];
        }
      }

      // Apply the rules of the Game of Life
      if (board[y][x] == 1) {
        if (neighbors < 2 || neighbors > 3) {
          newBoard[y][x] = 0;
        } else {
          newBoard[y][x] = 1;
        }
      } else {
        if (neighbors == 3) {
          newBoard[y][x] = 1;
        } else {
          newBoard[y][x] = 0;
        }
      }
    }
  }

  // Copy the new board into the original board
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      board[y][x] = newBoard[y][x];
    }
  }
}

// Run the Game of Life for a specified number of generations
void runGame() {
  // Initialize the game board
  initBoard();

  // Print the initial game board
  printf("Initial Game Board:\n");
  printBoard();

  // Update the game board for a specified number of generations
  for (int i = 0; i < GENERATIONS; i++) {
    updateBoard();
  }

  // Print the final game board
  printf("Final Game Board:\n");
  printBoard();
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Run the Game of Life
  runGame();

  return 0;
}