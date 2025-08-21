//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: innovative
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

typedef struct {
  int x;
  int y;
} Point;

typedef struct {
  Point position;
  int value;
} Piece;

typedef struct {
  Piece pieces[BOARD_SIZE * BOARD_SIZE];
  int num_pieces;
} Board;

void init_board(Board *board) {
  int i, j;
  for (i = 0; i < BOARD_SIZE; i++) {
    for (j = 0; j < BOARD_SIZE; j++) {
      board->pieces[i * BOARD_SIZE + j].position.x = i;
      board->pieces[i * BOARD_SIZE + j].position.y = j;
      board->pieces[i * BOARD_SIZE + j].value = 0;
    }
  }
  board->num_pieces = 0;
}

void print_board(const Board *board) {
  int i, j;
  for (i = 0; i < BOARD_SIZE; i++) {
    for (j = 0; j < BOARD_SIZE; j++) {
      printf("%d", board->pieces[i * BOARD_SIZE + j].value);
    }
    printf("\n");
  }
}

int is_valid_move(const Board *board, const Point *from, const Point *to) {
  if (from->x < 0 || from->x >= BOARD_SIZE || from->y < 0 || from->y >= BOARD_SIZE) {
    return 0;
  }
  if (to->x < 0 || to->x >= BOARD_SIZE || to->y < 0 || to->y >= BOARD_SIZE) {
    return 0;
  }
  if (board->pieces[from->x * BOARD_SIZE + from->y].value == 0) {
    return 0;
  }
  if (board->pieces[to->x * BOARD_SIZE + to->y].value != 0) {
    return 0;
  }
  return 1;
}

void make_move(Board *board, const Point *from, const Point *to) {
  if (!is_valid_move(board, from, to)) {
    return;
  }
  board->pieces[to->x * BOARD_SIZE + to->y] = board->pieces[from->x * BOARD_SIZE + from->y];
  board->pieces[from->x * BOARD_SIZE + from->y].value = 0;
  board->num_pieces++;
}

int is_game_over(const Board *board) {
  if (board->num_pieces == BOARD_SIZE * BOARD_SIZE) {
    return 1;
  }
  return 0;
}

int main() {
  Board board;
  init_board(&board);
  print_board(&board);

  while (!is_game_over(&board)) {
    Point from, to;
    printf("Enter the coordinates of the piece you want to move (x, y): ");
    scanf("%d %d", &from.x, &from.y);
    printf("Enter the coordinates of the square you want to move to (x, y): ");
    scanf("%d %d", &to.x, &to.y);
    make_move(&board, &from, &to);
    print_board(&board);
  }

  printf("Game over!\n");

  return 0;
}