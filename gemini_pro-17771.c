//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: random
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define ITERATIONS 100
#define ALIVE_CHAR '*'
#define DEAD_CHAR '.'

typedef struct {
  int x;
  int y;
} point;

// Initialize the game board
void init_board(char board[HEIGHT][WIDTH]) {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      board[y][x] = (rand() % 100 < 10) ? ALIVE_CHAR : DEAD_CHAR;
      // Probability of being alive: 10%
    }
  }
}

// Count the number of alive neighbors for a given point
int count_neighbors(char board[HEIGHT][WIDTH], point p) {
  int count = 0;
  for (int y = p.y - 1; y <= p.y + 1; y++) {
    for (int x = p.x - 1; x <= p.x + 1; x++) {
      if (y >= 0 && y < HEIGHT && x >= 0 && x < WIDTH &&
          (y != p.y || x != p.x) && board[y][x] == ALIVE_CHAR) {
        count++;
      }
    }
  }
  return count;
}

// Update the state of the board based on the rules of the game of life
void update_board(char board[HEIGHT][WIDTH]) {
  char new_board[HEIGHT][WIDTH];
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      point p = {x, y};
      int neighbors = count_neighbors(board, p);
      if (board[y][x] == ALIVE_CHAR) {
        // An alive cell survives if it has 2 or 3 alive neighbors
        new_board[y][x] = (neighbors == 2 || neighbors == 3) ? ALIVE_CHAR : DEAD_CHAR;
      } else {
        // A dead cell comes to life if it has exactly 3 alive neighbors
        new_board[y][x] = (neighbors == 3) ? ALIVE_CHAR : DEAD_CHAR;
      }
    }
  }
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      board[y][x] = new_board[y][x];
    }
  }
}

// Print the current state of the board
void print_board(char board[HEIGHT][WIDTH]) {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      printf("%c", board[y][x]);
    }
    printf("\n");
  }
  printf("\n");
}

int main() {
  srand(time(NULL));

  char board[HEIGHT][WIDTH];
  init_board(board);

  for (int i = 0; i < ITERATIONS; i++) {
    update_board(board);
    print_board(board);
  }

  return 0;
}