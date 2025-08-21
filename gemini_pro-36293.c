//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

#define ALIVE 'O'
#define DEAD '.'

// Initialize the game board
void init_board(char board[][WIDTH]) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = DEAD;
    }
  }
}

// Print the game board
void print_board(char board[][WIDTH]) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", board[i][j]);
    }
    printf("\n");
  }
}

// Count the number of alive neighbors of a cell
int count_neighbors(char board[][WIDTH], int x, int y) {
  int count = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0) continue;
      if (x + i < 0 || x + i >= HEIGHT) continue;
      if (y + j < 0 || y + j >= WIDTH) continue;
      if (board[x + i][y + j] == ALIVE) count++;
    }
  }
  return count;
}

// Update the game board according to the rules of Conway's Game of Life
void update_board(char board[][WIDTH]) {
  char new_board[HEIGHT][WIDTH];

  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int neighbors = count_neighbors(board, i, j);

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

  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = new_board[i][j];
    }
  }
}

// Main game loop
int main() {
  char board[HEIGHT][WIDTH];

  // Initialize the game board with a random pattern
  srand(time(NULL));
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = rand() % 2 ? ALIVE : DEAD;
    }
  }

  // Main game loop
  while (1) {
    // Print the game board
    print_board(board);

    // Update the game board
    update_board(board);

    // Sleep for a short period of time
    usleep(100000);
  }

  return 0;
}