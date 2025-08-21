//GEMINI-pro DATASET v1.0 Category: Chess AI ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define NUM_PIECES 16
#define PAWN 1
#define KNIGHT 2
#define BISHOP 3
#define ROOK 4
#define QUEEN 5
#define KING 6

typedef struct {
  int type;
  int color;
  int x;
  int y;
} Piece;

Piece board[BOARD_SIZE][BOARD_SIZE];

void printBoard() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      Piece piece = board[i][j];
      if (piece.type == 0) {
        printf("  ");
      } else {
        printf("%c%c", (piece.color == 0) ? 'W' : 'B', (piece.type == PAWN) ? 'P' : (piece.type == KNIGHT) ? 'N' : (piece.type == BISHOP) ? 'B' : (piece.type == ROOK) ? 'R' : (piece.type == QUEEN) ? 'Q' : 'K');
      }
    }
    printf("\n");
  }
}

int main() {
  // Initialize the board
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j].type = 0;
      board[i][j].color = 0;
      board[i][j].x = i;
      board[i][j].y = j;
    }
  }

  // Place the pieces on the board
  board[0][0].type = ROOK;
  board[0][0].color = 0;
  board[0][1].type = KNIGHT;
  board[0][1].color = 0;
  board[0][2].type = BISHOP;
  board[0][2].color = 0;
  board[0][3].type = QUEEN;
  board[0][3].color = 0;
  board[0][4].type = KING;
  board[0][4].color = 0;
  board[0][5].type = BISHOP;
  board[0][5].color = 0;
  board[0][6].type = KNIGHT;
  board[0][6].color = 0;
  board[0][7].type = ROOK;
  board[0][7].color = 0;

  board[7][0].type = ROOK;
  board[7][0].color = 1;
  board[7][1].type = KNIGHT;
  board[7][1].color = 1;
  board[7][2].type = BISHOP;
  board[7][2].color = 1;
  board[7][3].type = QUEEN;
  board[7][3].color = 1;
  board[7][4].type = KING;
  board[7][4].color = 1;
  board[7][5].type = BISHOP;
  board[7][5].color = 1;
  board[7][6].type = KNIGHT;
  board[7][6].color = 1;
  board[7][7].type = ROOK;
  board[7][7].color = 1;

  for (int i = 2; i < 6; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j].type = PAWN;
      board[i][j].color = (i < 4) ? 0 : 1;
    }
  }

  // Print the board
  printBoard();

  return 0;
}