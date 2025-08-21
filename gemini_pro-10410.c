//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: authentic
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define BLACK 'B'
#define WHITE 'W'
#define EMPTY ' '

typedef struct {
  char color;
  int x;
  int y;
} piece;

typedef struct {
  piece board[BOARD_SIZE][BOARD_SIZE];
  int black_pieces;
  int white_pieces;
} board;

void init_board(board *b) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      b->board[i][j].color = EMPTY;
    }
  }
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if ((i + j) % 2 == 0) {
        b->board[i][j].color = BLACK;
        b->black_pieces++;
      }
    }
  }
  for (int i = 5; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if ((i + j) % 2 == 0) {
        b->board[i][j].color = WHITE;
        b->white_pieces++;
      }
    }
  }
}

void print_board(board *b) {
  printf("  ");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i);
  }
  printf("\n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i);
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", b->board[i][j].color);
    }
    printf("\n");
  }
}

int is_valid_move(board *b, piece *p, int x, int y) {
  if (x < 0 || x >= BOARD_SIZE || y < 0 || y >= BOARD_SIZE) {
    return 0;
  }
  if (b->board[x][y].color != EMPTY) {
    return 0;
  }
  if (p->color == BLACK) {
    if (x <= p->x) {
      return 0;
    }
  } else {
    if (x >= p->x) {
      return 0;
    }
  }
  if (abs(x - p->x) != abs(y - p->y)) {
    return 0;
  }
  if (abs(x - p->x) == 1) {
    return 1;
  }
  if (b->board[(x + p->x) / 2][(y + p->y) / 2].color == (p->color == BLACK ? WHITE : BLACK)) {
    return 1;
  }
  return 0;
}

void make_move(board *b, piece *p, int x, int y) {
  b->board[p->x][p->y].color = EMPTY;
  b->board[x][y].color = p->color;
  p->x = x;
  p->y = y;
  if (abs(x - p->x) == 2) {
    b->board[(x + p->x) / 2][(y + p->y) / 2].color = EMPTY;
    if (p->color == BLACK) {
      b->white_pieces--;
    } else {
      b->black_pieces--;
    }
  }
  if (p->color == BLACK && x == BOARD_SIZE - 1) {
    p->color = WHITE;
  } else if (p->color == WHITE && x == 0) {
    p->color = BLACK;
  }
}

int is_game_over(board *b) {
  return b->black_pieces == 0 || b->white_pieces == 0;
}

int main() {
  board b;
  init_board(&b);
  print_board(&b);
  while (!is_game_over(&b)) {
    int x, y;
    printf("Enter the coordinates of the piece you want to move (x y): ");
    scanf("%d %d", &x, &y);
    piece *p = &b.board[x][y];
    if (p->color == EMPTY) {
      printf("Invalid move!\n");
      continue;
    }
    printf("Enter the coordinates of the square you want to move to (x y): ");
    scanf("%d %d", &x, &y);
    if (!is_valid_move(&b, p, x, y)) {
      printf("Invalid move!\n");
      continue;
    }
    make_move(&b, p, x, y);
    print_board(&b);
  }
  if (b.black_pieces == 0) {
    printf("White wins!\n");
  } else {
    printf("Black wins!\n");
  }
  return 0;
}