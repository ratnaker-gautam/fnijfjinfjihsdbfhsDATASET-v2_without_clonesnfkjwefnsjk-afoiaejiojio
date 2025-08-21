//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50

typedef struct {
  int x;
  int y;
} point;

void print_board(char board[HEIGHT][WIDTH]) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

void update_board(char board[HEIGHT][WIDTH], point p) {
  int neighbors = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0) {
        continue;
      }
      int x = p.x + i;
      int y = p.y + j;
      if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        continue;
      }
      if (board[y][x] == '*') {
        neighbors++;
      }
    }
  }
  if (board[p.y][p.x] == '*') {
    if (neighbors < 2 || neighbors > 3) {
      board[p.y][p.x] = ' ';
    }
  } else {
    if (neighbors == 3) {
      board[p.y][p.x] = '*';
    }
  }
}

int main() {
  char board[HEIGHT][WIDTH];
  srand(time(NULL));
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = ' ';
    }
  }
  point p;
  while (1) {
    print_board(board);
    p.x = rand() % WIDTH;
    p.y = rand() % HEIGHT;
    update_board(board, p);
    sleep(1);
  }
  return 0;
}