//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define GENERATIONS 500

// The game board
char board[HEIGHT][WIDTH];

// Initialize the game board with random values
void init_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = (rand() % 2) ? 'X' : ' ';
    }
  }
}

// Print the game board to the console
void print_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", board[i][j]);
    }
    printf("\n");
  }
}

// Count the number of living neighbors for a given cell
int count_neighbors(int x, int y) {
  int count = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0) continue;
      if (x + i >= 0 && x + i < HEIGHT && y + j >= 0 && y + j < WIDTH && board[x + i][y + j] == 'X') {
        count++;
      }
    }
  }
  return count;
}

// Update the game board based on the rules of Conway's Game of Life
void update_board() {
  char new_board[HEIGHT][WIDTH];
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int neighbors = count_neighbors(i, j);
      if (board[i][j] == 'X') {
        new_board[i][j] = (neighbors == 2 || neighbors == 3) ? 'X' : ' ';
      } else {
        new_board[i][j] = (neighbors == 3) ? 'X' : ' ';
      }
    }
  }
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = new_board[i][j];
    }
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the game board
  init_board();

  // Print the initial game board
  print_board();

  // Update the game board for a number of generations
  for (int i = 0; i < GENERATIONS; i++) {
    update_board();
    print_board();
  }

  return 0;
}