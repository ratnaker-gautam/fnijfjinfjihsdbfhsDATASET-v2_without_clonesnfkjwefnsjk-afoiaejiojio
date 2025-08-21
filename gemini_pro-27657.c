//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define GENERATIONS 100

int board[WIDTH][HEIGHT];

void init_board() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      board[i][j] = rand() % 2;
    }
  }
}

void print_board() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      printf("%c", board[i][j] ? '#' : '.');
    }
    printf("\n");
  }
}

int count_neighbors(int x, int y) {
  int count = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0) continue;
      if (board[(x + i + WIDTH) % WIDTH][(y + j + HEIGHT) % HEIGHT]) count++;
    }
  }
  return count;
}

void update_board() {
  int new_board[WIDTH][HEIGHT];
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      int neighbors = count_neighbors(i, j);
      if (board[i][j]) {
        new_board[i][j] = neighbors == 2 || neighbors == 3;
      } else {
        new_board[i][j] = neighbors == 3;
      }
    }
  }
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      board[i][j] = new_board[i][j];
    }
  }
}

int main() {
  srand(time(NULL));
  init_board();
  print_board();
  for (int i = 0; i < GENERATIONS; i++) {
    update_board();
    print_board();
    printf("\n");
  }
  return 0;
}