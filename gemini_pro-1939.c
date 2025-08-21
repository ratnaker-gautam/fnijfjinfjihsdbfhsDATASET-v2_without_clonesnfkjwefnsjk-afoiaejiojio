//GEMINI-pro DATASET v1.0 Category: Chess engine ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define WHITE 1
#define BLACK 2
#define EMPTY 0

typedef struct {
  int piece;
  int color;
} Square;

typedef struct {
  Square board[BOARD_SIZE][BOARD_SIZE];
} Board;

void init_board(Board *board) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board->board[i][j].piece = EMPTY;
      board->board[i][j].color = EMPTY;
    }
  }

  // White pieces
  for (int i = 0; i < BOARD_SIZE; i++) {
    board->board[1][i].piece = i == 4 ? 2 : i;
    board->board[1][i].color = WHITE;
  }

  // Black pieces
  for (int i = 0; i < BOARD_SIZE; i++) {
    board->board[6][i].piece = i == 4 ? 1 : i;
    board->board[6][i].color = BLACK;
  }
}

void print_board(Board *board) {
  printf("   a b c d e f g h\n");
  printf(" +-----------------+\n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d|", i + 1);
    for (int j = 0; j < BOARD_SIZE; j++) {
      char piece = ' ';
      switch (board->board[i][j].piece) {
        case 1:
          piece = 'K';
          break;
        case 2:
          piece = 'Q';
          break;
        case 3:
          piece = 'R';
          break;
        case 4:
          piece = 'B';
          break;
        case 5:
          piece = 'N';
          break;
        case 6:
          piece = 'P';
          break;
      }
      printf(" %c ", piece);
    }
    printf("|\n");
  }
  printf(" +-----------------+\n\n");
}

int main() {
  Board board;
  init_board(&board);
  print_board(&board);

  return 0;
}