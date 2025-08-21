//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define WIDTH 100
#define HEIGHT 100

// The game board
bool board[WIDTH][HEIGHT];

// The next generation of the game board
bool next_board[WIDTH][HEIGHT];

// The number of living neighbors for each cell
int neighbors[WIDTH][HEIGHT];

// Initialize the game board
void init_board() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      board[i][j] = rand() % 2;
    }
  }
}

// Count the number of living neighbors for each cell
void count_neighbors() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      neighbors[i][j] = 0;
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (k == 0 && l == 0) {
            continue;
          }
          int x = i + k;
          int y = j + l;
          if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
            continue;
          }
          neighbors[i][j] += board[x][y];
        }
      }
    }
  }
}

// Update the game board to the next generation
void update_board() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      int num_neighbors = neighbors[i][j];
      if (board[i][j]) {
        if (num_neighbors < 2 || num_neighbors > 3) {
          next_board[i][j] = false;
        } else {
          next_board[i][j] = true;
        }
      } else {
        if (num_neighbors == 3) {
          next_board[i][j] = true;
        } else {
          next_board[i][j] = false;
        }
      }
    }
  }
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      board[i][j] = next_board[i][j];
    }
  }
}

// Print the game board to the console
void print_board() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      printf("%c", board[i][j] ? 'O' : ' ');
    }
    printf("\n");
  }
}

// Main game loop
int main() {
  init_board();
  while (true) {
    count_neighbors();
    update_board();
    print_board();
    getchar();
  }
  return 0;
}