//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH  80
#define HEIGHT 25
#define MAX_LEN 1024

char board[HEIGHT][WIDTH];
char next[HEIGHT][WIDTH];

void init() {
  int i, j;
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      board[i][j] = (rand() % 2) ? 'X' : ' ';
    }
  }
}

void print() {
  int i, j;
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      printf("%c", board[i][j]);
    }
    printf("\n");
  }
}

int count_neighbors(int x, int y) {
  int count = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0) continue;
      if (x + i < 0 || x + i >= HEIGHT) continue;
      if (y + j < 0 || y + j >= WIDTH) continue;
      if (board[x + i][y + j] == 'X') count++;
    }
  }
  return count;
}

void evolve() {
  int i, j;
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      int count = count_neighbors(i, j);
      if (board[i][j] == 'X') {
        if (count < 2 || count > 3) next[i][j] = ' ';
        else next[i][j] = 'X';
      } else {
        if (count == 3) next[i][j] = 'X';
        else next[i][j] = ' ';
      }
    }
  }
  memcpy(board, next, sizeof(board));
}

int main() {
  srand(time(NULL));
  init();
  print();
  while (1) {
    putchar('\n');
    evolve();
    print();
    usleep(100000);
  }
  return 0;
}