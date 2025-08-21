//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: active
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

typedef struct {
  int x;
  int y;
} Position;

typedef struct {
  char type;
  Position position;
} Piece;

typedef struct {
  Piece board[BOARD_SIZE][BOARD_SIZE];
} Board;

void initializeBoard(Board *board) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if ((i + j) % 2 == 0) {
        board->board[i][j].type = ' ';
      } else if (i < 3) {
        board->board[i][j].type = 'b';
      } else if (i > 4) {
        board->board[i][j].type = 'w';
      } else {
        board->board[i][j].type = ' ';
      }
      board->board[i][j].position.x = i;
      board->board[i][j].position.y = j;
    }
  }
}

void printBoard(Board *board) {
  printf("  a b c d e f g h\n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", board->board[i][j].type);
    }
    printf("\n");
  }
}

int main() {
  Board board;
  initializeBoard(&board);
  printBoard(&board);

  return 0;
}