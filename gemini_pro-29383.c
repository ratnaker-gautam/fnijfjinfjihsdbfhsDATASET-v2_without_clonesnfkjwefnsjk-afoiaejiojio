//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: authentic
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

typedef enum {
  EMPTY = 0,
  WHITE = 1,
  BLACK = -1,
} Piece;

typedef struct {
  Piece board[BOARD_SIZE][BOARD_SIZE];
  Piece next_turn;
} Board;

void init_board(Board *board) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if ((i + j) % 2 == 0) {
        if (i < 3) {
          board->board[i][j] = BLACK;
        } else if (i > 4) {
          board->board[i][j] = WHITE;
        } else {
          board->board[i][j] = EMPTY;
        }
      } else {
        board->board[i][j] = EMPTY;
      }
    }
  }
  board->next_turn = WHITE;
}

void print_board(const Board *board) {
  printf("  a b c d e f g h\n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
    for (int j = 0; j < BOARD_SIZE; j++) {
      switch (board->board[i][j]) {
        case EMPTY:
          printf(" ");
          break;
        case WHITE:
          printf("W");
          break;
        case BLACK:
          printf("B");
          break;
      }
    }
    printf("\n");
  }
}

int main() {
  Board board;
  init_board(&board);
  print_board(&board);

  return 0;
}