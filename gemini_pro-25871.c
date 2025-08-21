//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 24
#define GENERATIONS 100

// The game board
char board[HEIGHT][WIDTH];

// The next generation of the game board
char next_board[HEIGHT][WIDTH];

// Initialize the game board with a random pattern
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
  for (int i = x - 1; i <= x + 1; i++) {
    for (int j = y - 1; j <= y + 1; j++) {
      if (i >= 0 && i < HEIGHT && j >= 0 && j < WIDTH && (i != x || j != y) &&
          board[i][j]) {
        count++;
      }
    }
  }
  return count;
}

// Update the game board to the next generation
void update_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int neighbors = count_neighbors(i, j);
      if (board[i][j]) {
        if (neighbors == 2 || neighbors == 3) {
          next_board[i][j] = 1;
        } else {
          next_board[i][j] = 0;
        }
      } else {
        if (neighbors == 3) {
          next_board[i][j] = 1;
        } else {
          next_board[i][j] = 0;
        }
      }
    }
  }
  memcpy(board, next_board, sizeof(board));
}

// Main function
int main() {
  // Initialize the game board
  init_board();

  // Print the initial game board
  printf("Initial board:\n");
  print_board();

  // Update the game board for a number of generations
  for (int i = 0; i < GENERATIONS; i++) {
    update_board();
  }

  // Print the final game board
  printf("\nFinal board:\n");
  print_board();

  return 0;
}