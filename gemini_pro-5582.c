//GEMINI-pro DATASET v1.0 Category: Chess AI ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef struct {
  int x;
  int y;
} Position;

typedef struct {
  char type;
  char color;
  Position position;
} Piece;

typedef struct {
  Piece board[BOARD_SIZE][BOARD_SIZE];
} Board;

void initBoard(Board *board) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board->board[i][j].type = ' ';
      board->board[i][j].color = ' ';
      board->board[i][j].position.x = i;
      board->board[i][j].position.y = j;
    }
  }

  // Place white pieces
  for (int i = 0; i < BOARD_SIZE; i++) {
    board->board[i][1].type = 'P';
    board->board[i][1].color = 'W';
  }
  board->board[0][0].type = 'R';
  board->board[0][0].color = 'W';
  board->board[1][0].type = 'N';
  board->board[1][0].color = 'W';
  board->board[2][0].type = 'B';
  board->board[2][0].color = 'W';
  board->board[3][0].type = 'Q';
  board->board[3][0].color = 'W';
  board->board[4][0].type = 'K';
  board->board[4][0].color = 'W';
  board->board[5][0].type = 'B';
  board->board[5][0].color = 'W';
  board->board[6][0].type = 'N';
  board->board[6][0].color = 'W';
  board->board[7][0].type = 'R';
  board->board[7][0].color = 'W';

  // Place black pieces
  for (int i = 0; i < BOARD_SIZE; i++) {
    board->board[i][6].type = 'P';
    board->board[i][6].color = 'B';
  }
  board->board[0][7].type = 'R';
  board->board[0][7].color = 'B';
  board->board[1][7].type = 'N';
  board->board[1][7].color = 'B';
  board->board[2][7].type = 'B';
  board->board[2][7].color = 'B';
  board->board[3][7].type = 'Q';
  board->board[3][7].color = 'B';
  board->board[4][7].type = 'K';
  board->board[4][7].color = 'B';
  board->board[5][7].type = 'B';
  board->board[5][7].color = 'B';
  board->board[6][7].type = 'N';
  board->board[6][7].color = 'B';
  board->board[7][7].type = 'R';
  board->board[7][7].color = 'B';
}

void printBoard(Board *board) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c", board->board[i][j].type);
    }
    printf("\n");
  }
}

int main() {
  Board board;
  initBoard(&board);
  printBoard(&board);

  return 0;
}