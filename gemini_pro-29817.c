//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define BLACK 'B'
#define WHITE 'W'
#define EMPTY ' '

typedef struct {
  char color;
  int x;
  int y;
} piece;

typedef struct {
  piece board[BOARD_SIZE][BOARD_SIZE];
} board;

void initialize_board(board *b) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if ((i + j) % 2 == 0) {
        b->board[i][j].color = EMPTY;
      } else if (i < 3) {
        b->board[i][j].color = BLACK;
      } else if (i >= 5) {
        b->board[i][j].color = WHITE;
      } else {
        b->board[i][j].color = EMPTY;
      }
      b->board[i][j].x = i;
      b->board[i][j].y = j;
    }
  }
}

void print_board(board *b) {
  printf("  ");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i);
  }
  printf("\n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i);
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", b->board[i][j].color);
    }
    printf("\n");
  }
}

int main() {
  board b;

  initialize_board(&b);
  print_board(&b);

  return 0;
}