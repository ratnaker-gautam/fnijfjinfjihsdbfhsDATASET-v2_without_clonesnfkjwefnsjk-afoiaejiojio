//GEMINI-pro DATASET v1.0 Category: Chess engine ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define BLACK 1
#define WHITE -1
#define EMPTY 0

typedef struct {
  int x;
  int y;
} Position;

typedef struct {
  int type;
  Position position;
} Piece;

typedef struct {
  Piece pieces[BOARD_SIZE * BOARD_SIZE];
  int turn;
} Board;

void initBoard(Board *board) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board->pieces[i * BOARD_SIZE + j].type = EMPTY;
      board->pieces[i * BOARD_SIZE + j].position.x = i;
      board->pieces[i * BOARD_SIZE + j].position.y = j;
    }
  }

  // Place the pawns
  for (int i = 0; i < BOARD_SIZE; i++) {
    board->pieces[i * BOARD_SIZE + 1].type = BLACK;
    board->pieces[i * BOARD_SIZE + 6].type = WHITE;
  }

  // Place the rooks
  board->pieces[0].type = BLACK;
  board->pieces[0].position.x = 0;
  board->pieces[0].position.y = 0;
  board->pieces[7].type = BLACK;
  board->pieces[7].position.x = 0;
  board->pieces[7].position.y = 7;
  board->pieces[56].type = WHITE;
  board->pieces[56].position.x = 7;
  board->pieces[56].position.y = 0;
  board->pieces[63].type = WHITE;
  board->pieces[63].position.x = 7;
  board->pieces[63].position.y = 7;

  // Place the knights
  board->pieces[1].type = BLACK;
  board->pieces[1].position.x = 0;
  board->pieces[1].position.y = 1;
  board->pieces[6].type = BLACK;
  board->pieces[6].position.x = 0;
  board->pieces[6].position.y = 6;
  board->pieces[57].type = WHITE;
  board->pieces[57].position.x = 7;
  board->pieces[57].position.y = 1;
  board->pieces[62].type = WHITE;
  board->pieces[62].position.x = 7;
  board->pieces[62].position.y = 6;

  // Place the bishops
  board->pieces[2].type = BLACK;
  board->pieces[2].position.x = 0;
  board->pieces[2].position.y = 2;
  board->pieces[5].type = BLACK;
  board->pieces[5].position.x = 0;
  board->pieces[5].position.y = 5;
  board->pieces[58].type = WHITE;
  board->pieces[58].position.x = 7;
  board->pieces[58].position.y = 2;
  board->pieces[61].type = WHITE;
  board->pieces[61].position.x = 7;
  board->pieces[61].position.y = 5;

  // Place the queen
  board->pieces[3].type = BLACK;
  board->pieces[3].position.x = 0;
  board->pieces[3].position.y = 3;
  board->pieces[59].type = WHITE;
  board->pieces[59].position.x = 7;
  board->pieces[59].position.y = 3;

  // Place the king
  board->pieces[4].type = BLACK;
  board->pieces[4].position.x = 0;
  board->pieces[4].position.y = 4;
  board->pieces[60].type = WHITE;
  board->pieces[60].position.x = 7;
  board->pieces[60].position.y = 4;

  board->turn = WHITE;
}

void printBoard(Board *board) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      Piece piece = board->pieces[i * BOARD_SIZE + j];
      if (piece.type == EMPTY) {
        printf(" . ");
      } else if (piece.type == BLACK) {
        printf(" %c ", piece.type == BLACK ? 'B' : 'W');
      } else if (piece.type == WHITE) {
        printf(" %c ", piece.type == BLACK ? 'B' : 'W');
      }
    }
    printf("\n");
  }
  printf("\n");
}

int main() {
  Board board;
  initBoard(&board);
  printBoard(&board);

  return 0;
}