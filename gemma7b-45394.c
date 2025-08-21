//Gemma-7B DATASET v1.0 Category: Chess engine ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BOARD_SIZE 64

typedef struct Piece {
  int type;
  int color;
  int x;
  int y;
} Piece;

typedef struct Board {
  Piece pieces[MAX_BOARD_SIZE];
  int moveHistory[MAX_BOARD_SIZE];
  int moveHistoryIndex;
  int currentMove;
} Board;

Board board;

void makeMove(int x, int y, int type, int color) {
  board.pieces[board.currentMove].x = x;
  board.pieces[board.currentMove].y = y;
  board.pieces[board.currentMove].type = type;
  board.pieces[board.currentMove].color = color;
  board.moveHistory[board.moveHistoryIndex] = board.currentMove;
  board.moveHistoryIndex++;
  board.currentMove++;
}

void generateMove() {
  int moveType = rand() % 4;
  int x = rand() % 8;
  int y = rand() % 8;

  switch (moveType) {
    case 0:
      makeMove(x, y, 0, 1);
      break;
    case 1:
      makeMove(x, y, 1, 1);
      break;
    case 2:
      makeMove(x, y, 2, 1);
      break;
    case 3:
      makeMove(x, y, 3, 1);
      break;
  }
}

int main() {
  srand(time(NULL));

  board.moveHistoryIndex = 0;
  board.currentMove = 0;

  generateMove();
  generateMove();
  generateMove();

  printf("Move history:");
  for (int i = 0; i < board.moveHistoryIndex; i++) {
    printf(" %d (%d, %d) ", board.moveHistory[i], board.pieces[board.moveHistory[i]].x, board.pieces[board.moveHistory[i]].y);
  }

  return 0;
}