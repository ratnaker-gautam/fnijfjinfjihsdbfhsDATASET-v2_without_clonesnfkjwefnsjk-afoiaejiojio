//Gemma-7B DATASET v1.0 Category: Checkers Game ; Style: creative
#include <stdio.h>
#include <stdlib.h>

#define MAX_BOARD_SIZE 6

typedef struct Board {
  int board[MAX_BOARD_SIZE][MAX_BOARD_SIZE];
  int turn;
  int game_over;
} Board;

void initialize_board(Board *board) {
  board->board[0][0] = 1;
  board->board[0][1] = 2;
  board->board[0][2] = 3;
  board->board[1][0] = 4;
  board->board[1][1] = 5;
  board->board[1][2] = 6;
  board->board[MAX_BOARD_SIZE - 1][MAX_BOARD_SIZE - 1] = 1;
  board->board[MAX_BOARD_SIZE - 1][MAX_BOARD_SIZE - 2] = 2;
  board->board[MAX_BOARD_SIZE - 1][MAX_BOARD_SIZE - 3] = 3;
  board->board[MAX_BOARD_SIZE - 2][MAX_BOARD_SIZE - 1] = 4;
  board->board[MAX_BOARD_SIZE - 2][MAX_BOARD_SIZE - 2] = 5;
  board->board[MAX_BOARD_SIZE - 2][MAX_BOARD_SIZE - 3] = 6;
  board->turn = 1;
  board->game_over = 0;
}

void print_board(Board *board) {
  for (int r = 0; r < MAX_BOARD_SIZE; r++) {
    for (int c = 0; c < MAX_BOARD_SIZE; c++) {
      printf("%d ", board->board[r][c]);
    }
    printf("\n");
  }
}

void make_move(Board *board, int x, int y) {
  if (board->board[x][y] == 0 || board->board[x][y] == 3) {
    return;
  }
  board->board[x][y] = 0;
  board->board[x][y] = board->turn;
  board->turn *= -1;
}

int main() {
  Board board;
  initialize_board(&board);
  print_board(&board);

  make_move(&board, 0, 0);
  make_move(&board, 0, 1);
  make_move(&board, 1, 0);
  make_move(&board, 1, 1);
  make_move(&board, 2, 0);
  make_move(&board, 2, 1);
  print_board(&board);

  return 0;
}