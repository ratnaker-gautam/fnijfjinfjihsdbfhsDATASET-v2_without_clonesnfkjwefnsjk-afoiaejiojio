//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// The game board
char board[HEIGHT][WIDTH];

// The next generation of the game board
char next_board[HEIGHT][WIDTH];

// Initialize the game board
void init_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = (rand() % 2) ? 'X' : ' ';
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
      if (nx < 0 || nx >= HEIGHT || ny < 0 || ny >= WIDTH) {
        continue;
      }
      if (board[nx][ny] == 'X') {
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
      if (board[i][j] == 'X') {
        if (neighbors < 2 || neighbors > 3) {
          next_board[i][j] = ' ';
        } else {
          next_board[i][j] = 'X';
        }
      } else {
        if (neighbors == 3) {
          next_board[i][j] = 'X';
        } else {
          next_board[i][j] = ' ';
        }
      }
    }
  }

  // Copy the next generation to the current generation
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = next_board[i][j];
    }
  }
}

// Main game loop
int main() {
  // Initialize the game board
  init_board();

  // Print the game board
  print_board();

  // Main game loop
  while (1) {
    // Update the game board to the next generation
    update_board();

    // Print the game board
    print_board();
  }

  return 0;
}