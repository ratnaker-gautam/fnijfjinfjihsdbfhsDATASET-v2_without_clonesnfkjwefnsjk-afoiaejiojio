//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_GENS 100

// The game board
char board[HEIGHT][WIDTH];

// The next generation board
char next_board[HEIGHT][WIDTH];

// The number of generations
int generation = 0;

// Function to print the game board
void print_board() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      printf("%c", board[y][x]);
    }
    printf("\n");
  }
}

// Function to update the game board
void update_board() {
  // Copy the current board to the next generation board
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      next_board[y][x] = board[y][x];
    }
  }

  // Iterate over each cell in the board
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      // Count the number of living neighbors
      int neighbors = 0;
      for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
          if (dy == 0 && dx == 0) {
            continue;
          }
          int nx = x + dx;
          int ny = y + dy;
          if (nx < 0 || nx >= WIDTH || ny < 0 || ny >= HEIGHT) {
            continue;
          }
          if (board[ny][nx] == 'X') {
            neighbors++;
          }
        }
      }

      // Update the cell based on the number of living neighbors
      if (board[y][x] == 'X') {
        if (neighbors < 2 || neighbors > 3) {
          next_board[y][x] = ' ';
        }
      } else {
        if (neighbors == 3) {
          next_board[y][x] = 'X';
        }
      }
    }
  }

  // Copy the next generation board to the current board
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      board[y][x] = next_board[y][x];
    }
  }

  // Increment the generation count
  generation++;
}

// Main function
int main() {
  // Initialize the game board
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      board[y][x] = ' ';
    }
  }

  // Add some random cells to the board
  for (int i = 0; i < 100; i++) {
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    board[y][x] = 'X';
  }

  // Print the initial game board
  print_board();

  // Update the game board until the maximum number of generations is reached
  while (generation < MAX_GENS) {
    update_board();
    print_board();
  }

  return 0;
}