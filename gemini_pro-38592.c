//GEMINI-pro DATASET v1.0 Category: Chess engine ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef struct {
  int x;
  int y;
} Square;

typedef struct {
  char type;
  char color;
} Piece;

typedef struct {
  Piece board[BOARD_SIZE][BOARD_SIZE];
  int turn;
} Board;

void init_board(Board *board) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board->board[i][j].type = ' ';
      board->board[i][j].color = ' ';
    }
  }

  // White pieces
  board->board[0][0].type = 'R';
  board->board[0][1].type = 'N';
  board->board[0][2].type = 'B';
  board->board[0][3].type = 'Q';
  board->board[0][4].type = 'K';
  board->board[0][5].type = 'B';
  board->board[0][6].type = 'N';
  board->board[0][7].type = 'R';
  for (int i = 0; i < BOARD_SIZE; i++) {
    board->board[1][i].type = 'P';
  }

  // Black pieces
  board->board[7][0].type = 'r';
  board->board[7][1].type = 'n';
  board->board[7][2].type = 'b';
  board->board[7][3].type = 'q';
  board->board[7][4].type = 'k';
  board->board[7][5].type = 'b';
  board->board[7][6].type = 'n';
  board->board[7][7].type = 'r';
  for (int i = 0; i < BOARD_SIZE; i++) {
    board->board[6][i].type = 'p';
  }

  board->turn = 'w';
}

void print_board(Board *board) {
  printf("  a b c d e f g h\n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d", 8 - i);
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf(" %c", board->board[i][j].type);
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