//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: Linus Torvalds
/* Linus Torvalds would be proud */

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define BOARD_SIZE 8
#define WHITE 'W'
#define BLACK 'B'
#define EMPTY ' '
#define KING 'K'

typedef struct {
  char type;
  int row;
  int col;
} piece;

typedef struct {
  piece board[BOARD_SIZE][BOARD_SIZE];
  int num_white;
  int num_black;
} board;

void init_board(board *b) {
  int i, j;

  for (i = 0; i < BOARD_SIZE; i++) {
    for (j = 0; j < BOARD_SIZE; j++) {
      b->board[i][j].type = EMPTY;
    }
  }

  for (i = 0; i < 3; i++) {
    for (j = 0; j < BOARD_SIZE; j++) {
      if (j % 2 == i % 2) {
        b->board[i][j].type = BLACK;
        b->num_black++;
      }
    }
  }

  for (i = BOARD_SIZE - 1; i > BOARD_SIZE - 4; i--) {
    for (j = 0; j < BOARD_SIZE; j++) {
      if (j % 2 == i % 2) {
        b->board[i][j].type = WHITE;
        b->num_white++;
      }
    }
  }
}

void print_board(board *b) {
  int i, j;

  printf("  ");
  for (i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
  }
  printf("\n");

  for (i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
    for (j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", b->board[i][j].type);
    }
    printf("\n");
  }
}

int is_valid_move(board *b, piece *p, int new_row, int new_col) {
  int dx, dy;

  if (new_row < 0 || new_row >= BOARD_SIZE ||
      new_col < 0 || new_col >= BOARD_SIZE) {
    return 0;
  }

  dx = new_col - p->col;
  dy = new_row - p->row;

  if (dx == 0 && dy == 0) {
    return 0;
  }

  if (abs(dx) == 1 && abs(dy) == 1) {
    return 1;
  }

  if (abs(dx) == 2 && abs(dy) == 2) {
    int x = p->col + dx / 2;
    int y = p->row + dy / 2;

    if (b->board[y][x].type != EMPTY) {
      return 1;
    }
  }

  return 0;
}

void make_move(board *b, piece *p, int new_row, int new_col) {
  int dx, dy;

  dx = new_col - p->col;
  dy = new_row - p->row;

  if (abs(dx) == 2 && abs(dy) == 2) {
    int x = p->col + dx / 2;
    int y = p->row + dy / 2;

    b->board[y][x].type = EMPTY;
  }

  p->row = new_row;
  p->col = new_col;

  if (p->type == WHITE && p->row == BOARD_SIZE - 1) {
    p->type = KING;
  } else if (p->type == BLACK && p->row == 0) {
    p->type = KING;
  }
}

int is_game_over(board *b) {
  return b->num_white == 0 || b->num_black == 0;
}

int main() {
  board b;
  piece *p;
  int new_row, new_col;
  char input[100];

  init_board(&b);

  while (!is_game_over(&b)) {
    print_board(&b);

    if (b.num_white > b.num_black) {
      printf("White's turn\n");
    } else {
      printf("Black's turn\n");
    }

    printf("Enter your move (e.g. A1 B2): ");
    fgets(input, 100, stdin);

    if (strlen(input) != 5 ||
        !isalpha(input[0]) || !isdigit(input[1]) ||
        !isalpha(input[2]) || !isdigit(input[3])) {
      printf("Invalid input\n");
      continue;
    }

    new_row = input[3] - '1';
    new_col = input[2] - 'A';

    p = &b.board[input[1] - '1'][input[0] - 'A'];

    if (p->type == EMPTY) {
      printf("Invalid move\n");
      continue;
    }

    if (!is_valid_move(&b, p, new_row, new_col)) {
      printf("Invalid move\n");
      continue;
    }

    make_move(&b, p, new_row, new_col);

    if (p->type == WHITE) {
      b.num_white++;
    } else {
      b.num_black++;
    }
  }

  print_board(&b);

  if (b.num_white > b.num_black) {
    printf("White wins!\n");
  } else {
    printf("Black wins!\n");
  }

  return 0;
}