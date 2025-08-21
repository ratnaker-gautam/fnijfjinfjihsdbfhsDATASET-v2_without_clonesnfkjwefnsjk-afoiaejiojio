//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 9

int table[N][N];
int moves[N*N];
int nmoves;

void init_table() {
  int i, j;
  for (i = 0; i < N; i++) {
    for (j = 0; j < N; j++) {
      table[i][j] = 0;
    }
  }
  srand(time(NULL));
  for (i = 0; i < N; i++) {
    for (j = 0; j < N; j++) {
      if (rand() % 2) {
        table[i][j] = 1;
      }
    }
  }
}

void print_table() {
  int i, j;
  for (i = 0; i < N; i++) {
    for (j = 0; j < N; j++) {
      printf("%d ", table[i][j]);
    }
    printf("\n");
  }
}

int is_valid_move(int x, int y) {
  return x >= 0 && x < N && y >= 0 && y < N && table[x][y] == 0;
}

void make_move(int x, int y) {
  table[x][y] = 1;
  moves[nmoves++] = x*N + y;
}

int has_won() {
  int i, j;
  for (i = 0; i < N; i++) {
    for (j = 0; j < N; j++) {
      if (table[i][j] == 0) {
        return 0;
      }
    }
  }
  return 1;
}

int main() {
  init_table();
  print_table();
  while (!has_won()) {
    int x, y;
    do {
      printf("Enter move: ");
      scanf("%d %d", &x, &y);
    } while (!is_valid_move(x, y));
    make_move(x, y);
    print_table();
  }
  printf("You win!\n");
  return 0;
}