//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define WHITE 1
#define BLACK 2

typedef struct {
  int row;
  int col;
} Position;

typedef struct {
  int color;
  Position position;
} Piece;

typedef struct {
  Piece board[BOARD_SIZE][BOARD_SIZE];
} Board;

void printBoard(Board *board) {
  printf("  ");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%2d", i + 1);
  }
  printf("\n");

  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%c ", i + 'A');
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board->board[i][j].color == WHITE) {
        printf("W ");
      } else if (board->board[i][j].color == BLACK) {
        printf("B ");
      } else {
        printf("  ");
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

  // Place the white pieces
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if ((i + j) % 2 == 0) {
        board.board[i][j].color = WHITE;
        board.board[i][j].position.row = i;
        board.board[i][j].position.col = j;
      }
    }
  }

  // Place the black pieces
  for (int i = 5; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if ((i + j) % 2 == 0) {
        board.board[i][j].color = BLACK;
        board.board[i][j].position.row = i;
        board.board[i][j].position.col = j;
      }
    }
  }

  // Print the board
  printBoard(&board);

  return 0;
}