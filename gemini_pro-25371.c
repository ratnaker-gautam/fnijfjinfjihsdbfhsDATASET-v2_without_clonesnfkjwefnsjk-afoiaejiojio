//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH  80
#define HEIGHT 25

#define ALIVE   1
#define DEAD    0

void init_board(int board[HEIGHT][WIDTH]) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = rand() % 2;
    }
  }
}

void print_board(int board[HEIGHT][WIDTH]) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", board[i][j] ? 'O' : ' ');
    }
    printf("\n");
  }
}

int count_neighbors(int board[HEIGHT][WIDTH], int x, int y) {
  int count = 0;

  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0) continue;

      int nx = x + i;
      int ny = y + j;

      if (nx < 0 || nx >= WIDTH || ny < 0 || ny >= HEIGHT) continue;

      count += board[ny][nx];
    }
  }

  return count;
}

void update_board(int board[HEIGHT][WIDTH]) {
  int new_board[HEIGHT][WIDTH];

  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int neighbors = count_neighbors(board, i, j);

      if (board[i][j] == ALIVE) {
        new_board[i][j] = (neighbors == 2 || neighbors == 3) ? ALIVE : DEAD;
      } else {
        new_board[i][j] = (neighbors == 3) ? ALIVE : DEAD;
      }
    }
  }

  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = new_board[i][j];
    }
  }
}

int main() {
  srand(time(NULL));

  int board[HEIGHT][WIDTH];

  init_board(board);

  while (1) {
    print_board(board);
    update_board(board);
    usleep(100000);
  }

  return 0;
}