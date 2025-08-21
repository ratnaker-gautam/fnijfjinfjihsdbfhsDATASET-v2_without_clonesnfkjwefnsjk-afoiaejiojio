//GEMINI-pro DATASET v1.0 Category: Chess AI ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int x;
  int y;
} Position;

typedef struct {
  char type;
  int color;
} Piece;

typedef struct {
  Piece pieces[8][8];
} Board;

void printBoard(Board board) {
  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      printf("%c", board.pieces[i][j].type);
    }
    printf("\n");
  }
}

int main() {
  Board board;

  // Initialize the board
  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      board.pieces[i][j].type = '.';
      board.pieces[i][j].color = 0;
    }
  }

  // Place the pieces on the board
  board.pieces[0][0].type = 'R';
  board.pieces[0][0].color = 1;
  board.pieces[0][1].type = 'N';
  board.pieces[0][1].color = 1;
  board.pieces[0][2].type = 'B';
  board.pieces[0][2].color = 1;
  board.pieces[0][3].type = 'Q';
  board.pieces[0][3].color = 1;
  board.pieces[0][4].type = 'K';
  board.pieces[0][4].color = 1;
  board.pieces[0][5].type = 'B';
  board.pieces[0][5].color = 1;
  board.pieces[0][6].type = 'N';
  board.pieces[0][6].color = 1;
  board.pieces[0][7].type = 'R';
  board.pieces[0][7].color = 1;

  board.pieces[7][0].type = 'r';
  board.pieces[7][0].color = -1;
  board.pieces[7][1].type = 'n';
  board.pieces[7][1].color = -1;
  board.pieces[7][2].type = 'b';
  board.pieces[7][2].color = -1;
  board.pieces[7][3].type = 'q';
  board.pieces[7][3].color = -1;
  board.pieces[7][4].type = 'k';
  board.pieces[7][4].color = -1;
  board.pieces[7][5].type = 'b';
  board.pieces[7][5].color = -1;
  board.pieces[7][6].type = 'n';
  board.pieces[7][6].color = -1;
  board.pieces[7][7].type = 'r';
  board.pieces[7][7].color = -1;

  // Print the board
  printBoard(board);

  return 0;
}