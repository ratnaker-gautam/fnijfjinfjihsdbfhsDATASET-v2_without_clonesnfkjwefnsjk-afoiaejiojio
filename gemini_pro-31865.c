//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define BLACK 1
#define WHITE 2
#define EMPTY 0

typedef struct {
  int color;
  int king;
} piece;

typedef struct {
  piece board[BOARD_SIZE][BOARD_SIZE];
  int turn;
} game;

void init_game(game *g) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if ((i + j) % 2 == 0) {
        if (i < 3) {
          g->board[i][j].color = BLACK;
          g->board[i][j].king = 0;
        } else if (i > 4) {
          g->board[i][j].color = WHITE;
          g->board[i][j].king = 0;
        } else {
          g->board[i][j].color = EMPTY;
          g->board[i][j].king = 0;
        }
      } else {
        g->board[i][j].color = EMPTY;
        g->board[i][j].king = 0;
      }
    }
  }
  g->turn = BLACK;
}

void print_board(game *g) {
  printf("  ");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
  }
  printf("\n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (g->board[i][j].color == BLACK) {
        printf("B ");
      } else if (g->board[i][j].color == WHITE) {
        printf("W ");
      } else {
        printf("  ");
      }
    }
    printf("\n");
  }
}

int is_valid_move(game *g, int x1, int y1, int x2, int y2) {
  if (x1 < 0 || x1 >= BOARD_SIZE || y1 < 0 || y1 >= BOARD_SIZE ||
      x2 < 0 || x2 >= BOARD_SIZE || y2 < 0 || y2 >= BOARD_SIZE) {
    return 0;
  }
  if (g->board[x1][y1].color != g->turn) {
    return 0;
  }
  if (g->board[x2][y2].color != EMPTY) {
    return 0;
  }
  if (abs(x1 - x2) != abs(y1 - y2)) {
    return 0;
  }
  if (abs(x1 - x2) == 1) {
    return 1;
  }
  if (abs(x1 - x2) == 2) {
    int x3 = (x1 + x2) / 2;
    int y3 = (y1 + y2) / 2;
    if (g->board[x3][y3].color != 3 - g->turn) {
      return 0;
    }
    return 1;
  }
  return 0;
}

void make_move(game *g, int x1, int y1, int x2, int y2) {
  g->board[x2][y2] = g->board[x1][y1];
  g->board[x1][y1].color = EMPTY;
  g->board[x1][y1].king = 0;
  if (abs(x1 - x2) == 2) {
    int x3 = (x1 + x2) / 2;
    int y3 = (y1 + y2) / 2;
    g->board[x3][y3].color = EMPTY;
    g->board[x3][y3].king = 0;
  }
  if (x2 == 0 || x2 == BOARD_SIZE - 1) {
    g->board[x2][y2].king = 1;
  }
  g->turn = 3 - g->turn;
}

int is_game_over(game *g) {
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
  if (black_count == 0) {
    return WHITE;
  } else if (white_count == 0) {
    return BLACK;
  } else {
    return 0;
  }
}

int main() {
  game g;
  init_game(&g);
  print_board(&g);

  while (1) {
    int x1, y1, x2, y2;
    printf("Player %d's turn: ", g.turn);
    scanf("%d %d %d %d", &x1, &y1, &x2, &y2);
    if (is_valid_move(&g, x1 - 1, y1 - 1, x2 - 1, y2 - 1)) {
      make_move(&g, x1 - 1, y1 - 1, x2 - 1, y2 - 1);
      print_board(&g);
    } else {
      printf("Invalid move\n");
    }
    int winner = is_game_over(&g);
    if (winner != 0) {
      printf("Player %d wins!\n", winner);
      break;
    }
  }

  return 0;
}