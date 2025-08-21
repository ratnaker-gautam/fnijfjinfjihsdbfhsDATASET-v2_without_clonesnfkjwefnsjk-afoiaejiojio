//Gemma-7B DATASET v1.0 Category: Checkers Game ; Style: realistic
#include <stdio.h>
#include <stdlib.h>

#define MAX_BOARD_SIZE 64

typedef struct Piece {
  int x;
  int y;
  int is_king;
} Piece;

void initialize_board(Piece board[]) {
  for (int i = 0; i < MAX_BOARD_SIZE; i++) {
    board[i].x = -1;
    board[i].y = -1;
    board[i].is_king = 0;
  }
}

void place_piece(Piece board[], int x, int y, int is_king) {
  board[x].x = x;
  board[x].y = y;
  board[x].is_king = is_king;
}

int move_piece(Piece board[], int from_x, int from_y, int to_x, int to_y) {
  if (board[from_x].x == -1 || board[from_x].y == -1) {
    return -1;
  }

  if (board[to_x].x != -1) {
    return -1;
  }

  board[to_x].x = to_x;
  board[to_x].y = to_y;

  board[from_x].x = -1;
  board[from_x].y = -1;

  return 0;
}

int main() {
  Piece board[MAX_BOARD_SIZE];
  initialize_board(board);

  place_piece(board, 0, 0, 0);
  place_piece(board, 1, 0, 1);
  place_piece(board, 2, 0, 2);
  place_piece(board, 3, 0, 3);
  place_piece(board, 4, 0, 4);
  place_piece(board, 5, 0, 5);

  move_piece(board, 0, 0, 2, 2);

  for (int i = 0; i < MAX_BOARD_SIZE; i++) {
    printf("(%d, %d) - %d\n", board[i].x, board[i].y, board[i].is_king);
  }

  return 0;
}