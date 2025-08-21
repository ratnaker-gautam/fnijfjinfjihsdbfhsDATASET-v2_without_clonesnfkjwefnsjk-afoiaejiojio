//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// The game board
char board[HEIGHT][WIDTH];

// The next generation of the game board
char next_board[HEIGHT][WIDTH];

// The number of living neighbors for each cell
int neighbor_count[HEIGHT][WIDTH];

// Initialize the game board
void init_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = (rand() % 2) ? 'X' : ' ';
    }
  }
}

// Count the number of living neighbors for each cell
void count_neighbors() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      neighbor_count[i][j] = 0;
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (i + k >= 0 && i + k < HEIGHT && j + l >= 0 && j + l < WIDTH &&
              (k != 0 || l != 0) && board[i + k][j + l] == 'X') {
            neighbor_count[i][j]++;
          }
        }
      }
    }
  }
}

// Update the game board to the next generation
void update_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (board[i][j] == 'X') {
        if (neighbor_count[i][j] < 2 || neighbor_count[i][j] > 3) {
          next_board[i][j] = ' ';
        } else {
          next_board[i][j] = 'X';
        }
      } else {
        if (neighbor_count[i][j] == 3) {
          next_board[i][j] = 'X';
        } else {
          next_board[i][j] = ' ';
        }
      }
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

// Main game loop
int main() {
  srand(time(NULL));
  init_board();

  while (1) {
    print_board();
    count_neighbors();
    update_board();

    // Copy the next generation to the current generation
    for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
        board[i][j] = next_board[i][j];
      }
    }

    // Sleep for 100 milliseconds
    usleep(100000);
  }

  return 0;
}