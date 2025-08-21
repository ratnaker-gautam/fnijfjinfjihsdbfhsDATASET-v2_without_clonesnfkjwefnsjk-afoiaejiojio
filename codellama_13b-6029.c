//Code Llama-13B DATASET v1.0 Category: Checkers Game ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 8
#define COLS 8

typedef struct {
  int x;
  int y;
} Position;

typedef struct {
  Position start;
  Position end;
} Move;

int board[ROWS][COLS];

void init_board() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      board[i][j] = 0;
    }
  }
}

void print_board() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }
}

void make_move(Move move) {
  board[move.start.x][move.start.y] = 0;
  board[move.end.x][move.end.y] = 1;
}

void generate_move() {
  srand(time(NULL));
  Move move;
  move.start.x = rand() % ROWS;
  move.start.y = rand() % COLS;
  move.end.x = rand() % ROWS;
  move.end.y = rand() % COLS;
  make_move(move);
}

int main() {
  init_board();
  print_board();
  for (int i = 0; i < 100; i++) {
    generate_move();
    print_board();
  }
  return 0;
}