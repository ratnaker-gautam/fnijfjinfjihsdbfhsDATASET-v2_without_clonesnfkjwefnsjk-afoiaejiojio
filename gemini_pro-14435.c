//GEMINI-pro DATASET v1.0 Category: Chess engine ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  int x, y;
} move;

typedef struct {
  move moves[100];
  int num_moves;
} moves_list;

typedef struct {
  char board[8][8];
  moves_list moves[2];
} game;

void print_board(game *g) {
  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      printf("%c ", g->board[i][j]);
    }
    printf("\n");
  }
}

void init_board(game *g) {
  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      g->board[i][j] = '.';
    }
  }
  g->board[0][0] = 'r';
  g->board[0][1] = 'n';
  g->board[0][2] = 'b';
  g->board[0][3] = 'q';
  g->board[0][4] = 'k';
  g->board[0][5] = 'b';
  g->board[0][6] = 'n';
  g->board[0][7] = 'r';
  g->board[1][0] = 'p';
  g->board[1][1] = 'p';
  g->board[1][2] = 'p';
  g->board[1][3] = 'p';
  g->board[1][4] = 'p';
  g->board[1][5] = 'p';
  g->board[1][6] = 'p';
  g->board[1][7] = 'p';
  g->board[7][0] = 'R';
  g->board[7][1] = 'N';
  g->board[7][2] = 'B';
  g->board[7][3] = 'Q';
  g->board[7][4] = 'K';
  g->board[7][5] = 'B';
  g->board[7][6] = 'N';
  g->board[7][7] = 'R';
  g->board[6][0] = 'P';
  g->board[6][1] = 'P';
  g->board[6][2] = 'P';
  g->board[6][3] = 'P';
  g->board[6][4] = 'P';
  g->board[6][5] = 'P';
  g->board[6][6] = 'P';
  g->board[6][7] = 'P';
}

int main() {
  game g;
  init_board(&g);
  print_board(&g);
  return 0;
}