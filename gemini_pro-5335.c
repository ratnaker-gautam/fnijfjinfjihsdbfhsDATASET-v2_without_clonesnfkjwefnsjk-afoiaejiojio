//GEMINI-pro DATASET v1.0 Category: Chess AI ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  int x, y;
} pos;

int board[8][8];
int white_king_pos[2];
int black_king_pos[2];
int white_to_move = 1;

void print_board() {
  for (int i = 7; i >= 0; i--) {
    for (int j = 0; j < 8; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

int make_move(pos from, pos to) {
  if (board[from.x][from.y] == 0) {
    return 0;
  }
  if (board[to.x][to.y] != 0 &&
      board[from.x][from.y] * board[to.x][to.y] > 0) {
    return 0;
  }
  board[to.x][to.y] = board[from.x][from.y];
  board[from.x][from.y] = 0;
  if (board[to.x][to.y] == 1) {
    white_king_pos[0] = to.x;
    white_king_pos[1] = to.y;
  } else if (board[to.x][to.y] == -1) {
    black_king_pos[0] = to.x;
    black_king_pos[1] = to.y;
  }
  white_to_move = !white_to_move;
  return 1;
}

int in_check(int color) {
  int king_pos[2];
  if (color == 1) {
    king_pos[0] = white_king_pos[0];
    king_pos[1] = white_king_pos[1];
  } else {
    king_pos[0] = black_king_pos[0];
    king_pos[1] = black_king_pos[1];
  }
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0) {
        continue;
      }
      pos to = {king_pos[0] + i, king_pos[1] + j};
      if (to.x >= 0 && to.x < 8 && to.y >= 0 && to.y < 8 &&
          board[to.x][to.y] * color < 0) {
        return 1;
      }
    }
  }
  return 0;
}

int main() {
  memset(board, 0, sizeof(board));
  board[0][0] = -2;
  board[0][1] = -3;
  board[0][2] = -4;
  board[0][3] = -5;
  board[0][4] = -6;
  board[0][5] = -4;
  board[0][6] = -3;
  board[0][7] = -2;
  for (int i = 0; i < 8; i++) {
    board[1][i] = -1;
  }
  for (int i = 2; i < 6; i++) {
    for (int j = 0; j < 8; j++) {
      board[i][j] = 0;
    }
  }
  for (int i = 6; i < 8; i++) {
    board[i][0] = 1;
    board[i][1] = 3;
    board[i][2] = 4;
    board[i][3] = 5;
    board[i][4] = 6;
    board[i][5] = 4;
    board[i][6] = 3;
    board[i][7] = 1;
  }
  white_king_pos[0] = 7;
  white_king_pos[1] = 4;
  black_king_pos[0] = 0;
  black_king_pos[1] = 4;
  while (1) {
    print_board();
    if (in_check(white_to_move)) {
      printf("Check!\n");
    }
    if (white_to_move) {
      printf("White's move: ");
    } else {
      printf("Black's move: ");
    }
    char from[3], to[3];
    scanf("%s %s", from, to);
    pos from_pos = {from[0] - 'a', from[1] - '1'};
    pos to_pos = {to[0] - 'a', to[1] - '1'};
    if (make_move(from_pos, to_pos)) {
      if (in_check(!white_to_move)) {
        printf("Checkmate!\n");
        break;
      }
    } else {
      printf("Invalid move.\n");
    }
  }
  return 0;
}