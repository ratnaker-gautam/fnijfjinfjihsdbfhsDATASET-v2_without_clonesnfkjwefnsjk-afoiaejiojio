//GEMINI-pro DATASET v1.0 Category: Chess AI ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  int x;
  int y;
} Position;

typedef enum {
  WHITE,
  BLACK
} Colour;

typedef struct {
  Colour colour;
  char type;
} Piece;

typedef struct {
  Piece pieces[8][8];
} Board;

void print_board(Board board) {
  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      printf("%c", board.pieces[i][j].type);
    }
    printf("\n");
  }
}

int main() {
  Board board;
  memset(&board, 0, sizeof(Board));

  // Initialize the board.
  for (int i = 0; i < 8; i++) {
    board.pieces[i][1].colour = WHITE;
    board.pieces[i][1].type = 'P';
    board.pieces[i][6].colour = BLACK;
    board.pieces[i][6].type = 'P';
  }

  board.pieces[0][0].colour = WHITE;
  board.pieces[0][0].type = 'R';
  board.pieces[1][0].colour = WHITE;
  board.pieces[1][0].type = 'N';
  board.pieces[2][0].colour = WHITE;
  board.pieces[2][0].type = 'B';
  board.pieces[3][0].colour = WHITE;
  board.pieces[3][0].type = 'Q';
  board.pieces[4][0].colour = WHITE;
  board.pieces[4][0].type = 'K';
  board.pieces[5][0].colour = WHITE;
  board.pieces[5][0].type = 'B';
  board.pieces[6][0].colour = WHITE;
  board.pieces[6][0].type = 'N';
  board.pieces[7][0].colour = WHITE;
  board.pieces[7][0].type = 'R';

  board.pieces[0][7].colour = BLACK;
  board.pieces[0][7].type = 'R';
  board.pieces[1][7].colour = BLACK;
  board.pieces[1][7].type = 'N';
  board.pieces[2][7].colour = BLACK;
  board.pieces[2][7].type = 'B';
  board.pieces[3][7].colour = BLACK;
  board.pieces[3][7].type = 'Q';
  board.pieces[4][7].colour = BLACK;
  board.pieces[4][7].type = 'K';
  board.pieces[5][7].colour = BLACK;
  board.pieces[5][7].type = 'B';
  board.pieces[6][7].colour = BLACK;
  board.pieces[6][7].type = 'N';
  board.pieces[7][7].colour = BLACK;
  board.pieces[7][7].type = 'R';

  print_board(board);

  return 0;
}