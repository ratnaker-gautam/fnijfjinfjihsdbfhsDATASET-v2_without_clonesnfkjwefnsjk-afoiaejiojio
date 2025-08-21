//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

typedef struct {
  int x;
  int y;
} Position;

typedef struct {
  Position position;
  int color;
} Piece;

typedef struct {
  Piece board[BOARD_SIZE][BOARD_SIZE];
  int current_player;
} Board;

void print_board(Board *board) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      Piece piece = board->board[i][j];
      if (piece.color == 0) {
        printf(" ");
      } else if (piece.color == 1) {
        printf("B");
      } else if (piece.color == 2) {
        printf("W");
      } else if (piece.color == 3) {
        printf("K");
      }
    }
    printf("\n");
  }
}

int main() {
  Board board;

  // Initialize the board
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board.board[i][j].color = 0;
    }
  }

  // Place the pieces on the board
  for (int i = 0; i < BOARD_SIZE; i++) {
    board.board[i][0].color = 1;
    board.board[i][BOARD_SIZE - 1].color = 2;
  }

  // Set the current player
  board.current_player = 1;

  // Print the board
  print_board(&board);

  return 0;
}