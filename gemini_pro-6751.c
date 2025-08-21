//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define MAX_GENERATIONS 1000

// The game board
char board[HEIGHT][WIDTH];

// The next generation board
char next_board[HEIGHT][WIDTH];

// Initialize the game board with random values
void init_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = (rand() % 2) ? '*' : ' ';
    }
  }
}

// Print the game board
void print_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", board[i][j]);
    }
    printf("\n");
  }
}

// Count the number of live neighbors of a cell
int count_neighbors(int x, int y) {
  int count = 0;
  for (int i = x - 1; i <= x + 1; i++) {
    for (int j = y - 1; j <= y + 1; j++) {
      if (i >= 0 && i < HEIGHT && j >= 0 && j < WIDTH && !(i == x && j == y) && board[i][j] == '*') {
        count++;
      }
    }
  }
  return count;
}

// Update the next generation board
void update_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int neighbors = count_neighbors(i, j);
      if (board[i][j] == '*') {
        if (neighbors == 2 || neighbors == 3) {
          next_board[i][j] = '*';
        } else {
          next_board[i][j] = ' ';
        }
      } else {
        if (neighbors == 3) {
          next_board[i][j] = '*';
        } else {
          next_board[i][j] = ' ';
        }
      }
    }
  }
}

// Copy the next generation board to the game board
void copy_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = next_board[i][j];
    }
  }
}

// Run the Game of Life for a given number of generations
void run_game(int generations) {
  for (int i = 0; i < generations; i++) {
    update_board();
    copy_board();
    print_board();
    printf("\n");
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the game board
  init_board();

  // Run the Game of Life for 1000 generations
  run_game(MAX_GENERATIONS);

  return 0;
}