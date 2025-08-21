//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
  bool alive;
  bool prev_alive;
} cell_t;

void print_board(cell_t board[HEIGHT][WIDTH]) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", board[i][j].alive ? '*' : ' ');
    }
    printf("\n");
  }
}

void update_board(cell_t board[HEIGHT][WIDTH]) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int alive_neighbors = 0;
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (k == 0 && l == 0) continue;
          int neighbor_i = (i + k + HEIGHT) % HEIGHT;
          int neighbor_j = (j + l + WIDTH) % WIDTH;
          alive_neighbors += board[neighbor_i][neighbor_j].alive;
        }
      }
      if (board[i][j].alive && alive_neighbors < 2) {
        board[i][j].alive = false;
      } else if (board[i][j].alive && alive_neighbors > 3) {
        board[i][j].alive = false;
      } else if (!board[i][j].alive && alive_neighbors == 3) {
        board[i][j].alive = true;
      }
    }
  }
}

int main() {
  cell_t board[HEIGHT][WIDTH];
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j].alive = false;
      board[i][j].prev_alive = false;
    }
  }

  board[5][25].alive = true;
  board[5][26].alive = true;
  board[5][27].alive = true;

  for (int i = 0; i < 100; i++) {
    print_board(board);
    update_board(board);
    printf("\n");
  }

  return 0;
}