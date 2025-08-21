//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define BLACK 1
#define WHITE -1
#define EMPTY 0

typedef struct {
  int color;
  int king;
} piece;

typedef struct {
  piece board[BOARD_SIZE][BOARD_SIZE];
  int turn;
} game;

void print_board(game *g) {
  printf("  ");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i);
  }
  printf("\n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i);
    for (int j = 0; j < BOARD_SIZE; j++) {
      switch (g->board[i][j].color) {
      case BLACK:
        printf("B ");
        break;
      case WHITE:
        printf("W ");
        break;
      case EMPTY:
        printf("- ");
        break;
      }
    }
    printf("\n");
  }
}

int valid_move(game *g, int x1, int y1, int x2, int y2) {
  int dx = abs(x2 - x1);
  int dy = abs(y2 - y1);
  if (dx != dy || dx == 0) {
    return 0;
  }
  if (g->board[x1][y1].color == EMPTY) {
    return 0;
  }
  if (g->board[x2][y2].color != EMPTY) {
    return 0;
  }
  if (g->board[x1][y1].color == g->turn &&
      g->board[x1][y1].king == 0) {
    if (g->turn == BLACK && y2 > y1) {
      return 0;
    } else if (g->turn == WHITE && y2 < y1) {
      return 0;
    }
  }
  return 1;
}

int jump_move(game *g, int x1, int y1, int x2, int y2) {
  if (!valid_move(g, x1, y1, x2, y2)) {
    return 0;
  }
  int dx = x2 - x1;
  int dy = y2 - y1;
  int x3 = x1 + dx / 2;
  int y3 = y1 + dy / 2;
  if (g->board[x3][y3].color != -g->turn) {
    return 0;
  }
  return 1;
}

void make_move(game *g, int x1, int y1, int x2, int y2) {
  if (!valid_move(g, x1, y1, x2, y2)) {
    return;
  }
  int dx = x2 - x1;
  int dy = y2 - y1;
  if (abs(dx) == 2) {
    int x3 = x1 + dx / 2;
    int y3 = y1 + dy / 2;
    g->board[x3][y3].color = EMPTY;
  }
  g->board[x2][y2].color = g->board[x1][y1].color;
  g->board[x1][y1].color = EMPTY;
  if (g->board[x2][y2].color == BLACK && y2 == 0) {
    g->board[x2][y2].king = 1;
  } else if (g->board[x2][y2].color == WHITE && y2 == BOARD_SIZE - 1) {
    g->board[x2][y2].king = 1;
  }
  g->turn = -g->turn;
}

int game_over(game *g) {
  int black_count = 0;
  int white_count = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (g->board[i][j].color == BLACK) {
        black_count++;
      } else if (g->board[i][j].color == WHITE) {
        white_count++;
      }
    }
  }
  if (black_count == 0 || white_count == 0) {
    return 1;
  } else {
    return 0;
  }
}

int main() {
  game g;
  g.turn = BLACK;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if ((i + j) % 2 == 0) {
        g.board[i][j].color = EMPTY;
      } else if (i < 3) {
        g.board[i][j].color = WHITE;
      } else if (i > 4) {
        g.board[i][j].color = BLACK;
      } else {
        g.board[i][j].color = EMPTY;
      }
      g.board[i][j].king = 0;
    }
  }
  print_board(&g);
  while (!game_over(&g)) {
    int x1, y1, x2, y2;
    printf("Enter move from (x1, y1) to (x2, y2): ");
    scanf("%d %d %d %d", &x1, &y1, &x2, &y2);
    if (valid_move(&g, x1, y1, x2, y2)) {
      make_move(&g, x1, y1, x2, y2);
      print_board(&g);
    } else {
      printf("Invalid move.\n");
    }
  }
  if (g.turn == BLACK) {
    printf("White wins!\n");
  } else {
    printf("Black wins!\n");
  }
  return 0;
}