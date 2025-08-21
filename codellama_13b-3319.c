//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: brave
// Brave Game of Life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100

// Cell state: 0 = dead, 1 = alive
typedef struct {
  int x, y;
  int state;
} Cell;

// Game board
Cell board[WIDTH][HEIGHT];

// Initialize game board
void init_board() {
  for (int x = 0; x < WIDTH; x++) {
    for (int y = 0; y < HEIGHT; y++) {
      board[x][y].x = x;
      board[x][y].y = y;
      board[x][y].state = 0;
    }
  }
}

// Print game board
void print_board() {
  for (int x = 0; x < WIDTH; x++) {
    for (int y = 0; y < HEIGHT; y++) {
      if (board[x][y].state == 0) {
        printf(" ");
      } else {
        printf("X");
      }
    }
    printf("\n");
  }
}

// Update cell state based on neighbors
void update_cell(Cell cell) {
  int neighbors = 0;
  for (int x = -1; x <= 1; x++) {
    for (int y = -1; y <= 1; y++) {
      if (x == 0 && y == 0) {
        continue;
      }
      int neighbor_x = cell.x + x;
      int neighbor_y = cell.y + y;
      if (neighbor_x < 0 || neighbor_x >= WIDTH || neighbor_y < 0 || neighbor_y >= HEIGHT) {
        continue;
      }
      if (board[neighbor_x][neighbor_y].state == 1) {
        neighbors++;
      }
    }
  }
  if (neighbors < 2 || neighbors > 3) {
    board[cell.x][cell.y].state = 0;
  } else if (neighbors == 3) {
    board[cell.x][cell.y].state = 1;
  }
}

// Run game
void run_game() {
  init_board();
  while (1) {
    print_board();
    for (int x = 0; x < WIDTH; x++) {
      for (int y = 0; y < HEIGHT; y++) {
        update_cell(board[x][y]);
      }
    }
    sleep(1);
  }
}

int main() {
  srand(time(NULL));
  run_game();
  return 0;
}