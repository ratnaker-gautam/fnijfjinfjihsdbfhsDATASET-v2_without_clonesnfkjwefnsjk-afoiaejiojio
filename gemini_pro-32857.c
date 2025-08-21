//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: irregular
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 50

// The game board
int board[WIDTH][HEIGHT];

// The next generation of the game board
int next[WIDTH][HEIGHT];

// Initialize the game board with random values
void init_board() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      board[i][j] = rand() % 2;
    }
  }
}

// Print the game board to the console
void print_board() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      printf("%d", board[i][j]);
    }
    printf("\n");
  }
}

// Get the number of neighbours of a cell
int get_neighbours(int x, int y) {
  int neighbours = 0;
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
      neighbours += board[nx][ny];
    }
  }
  return neighbours;
}

// Update the game board to the next generation
void update_board() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      int neighbours = get_neighbours(i, j);
      if (board[i][j] == 1) {
        if (neighbours < 2 || neighbours > 3) {
          next[i][j] = 0;
        } else {
          next[i][j] = 1;
        }
      } else {
        if (neighbours == 3) {
          next[i][j] = 1;
        } else {
          next[i][j] = 0;
        }
      }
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

  // Loop until the user presses a key
  while (getchar() != '\n') {
    // Update the game board to the next generation
    update_board();

    // Print the next generation of the game board
    print_board();
  }

  return 0;
}