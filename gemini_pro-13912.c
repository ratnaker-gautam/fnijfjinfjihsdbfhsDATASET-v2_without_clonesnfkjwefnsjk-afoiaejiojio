//GEMINI-pro DATASET v1.0 Category: Chess AI ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

typedef unsigned char u8;

typedef struct {
  u8 captures;
  u8 en_passant;
} Move;

typedef enum {
  PAWN = 1,
  ROOK,
  KNIGHT,
  BISHOP,
  QUEEN,
  KING,
} Piece;

typedef struct {
  Piece type;
  u8 color;
} Square;

typedef struct {
  Square board[BOARD_SIZE][BOARD_SIZE];
  u8 active_color;
} Board;

void print_board(const Board *board) {
  for (u8 y = 0; y < BOARD_SIZE; y++) {
    for (u8 x = 0; x < BOARD_SIZE; x++) {
      const Square *square = &board->board[y][x];
      printf("%c", square->color == 0 ? 'W' : 'B');
      printf("%c", square->type);
    }
    printf("\n");
  }
}

int main() {
  Board board;

  board.active_color = 0;

  // Initialize the board with the starting position
  for (u8 y = 0; y < BOARD_SIZE; y++) {
    for (u8 x = 0; x < BOARD_SIZE; x++) {
      board.board[y][x].color = 0;
      board.board[y][x].type = PAWN;
    }
  }

  board.board[0][0].type = ROOK;
  board.board[0][1].type = KNIGHT;
  board.board[0][2].type = BISHOP;
  board.board[0][3].type = QUEEN;
  board.board[0][4].type = KING;
  board.board[0][5].type = BISHOP;
  board.board[0][6].type = KNIGHT;
  board.board[0][7].type = ROOK;

  board.board[7][0].type = ROOK;
  board.board[7][1].type = KNIGHT;
  board.board[7][2].type = BISHOP;
  board.board[7][3].type = QUEEN;
  board.board[7][4].type = KING;
  board.board[7][5].type = BISHOP;
  board.board[7][6].type = KNIGHT;
  board.board[7][7].type = ROOK;

  // Print the board
  print_board(&board);

  return 0;
}