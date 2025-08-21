//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef struct {
  int x;
  int y;
} Position;

typedef struct {
  char piece;
  Position position;
} Piece;

typedef struct {
  Piece pieces[BOARD_SIZE * BOARD_SIZE];
  int num_pieces;
} Board;

void init_board(Board *board) {
  for (int i = 0; i < BOARD_SIZE * BOARD_SIZE; i++) {
    board->pieces[i].piece = ' ';
    board->pieces[i].position.x = -1;
    board->pieces[i].position.y = -1;
  }
  board->num_pieces = 0;
}

void print_board(Board *board) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", board->pieces[i * BOARD_SIZE + j].piece);
    }
    printf("\n");
  }
}

int is_valid_move(Board *board, Piece *piece, Position *new_position) {
  if (new_position->x < 0 || new_position->x >= BOARD_SIZE ||
      new_position->y < 0 || new_position->y >= BOARD_SIZE) {
    return 0;
  }
  if (board->pieces[new_position->x * BOARD_SIZE + new_position->y].piece != ' ') {
    return 0;
  }
  return 1;
}

void move_piece(Board *board, Piece *piece, Position *new_position) {
  if (!is_valid_move(board, piece, new_position)) {
    return;
  }
  board->pieces[piece->position.x * BOARD_SIZE + piece->position.y].piece = ' ';
  piece->position.x = new_position->x;
  piece->position.y = new_position->y;
  board->pieces[piece->position.x * BOARD_SIZE + piece->position.y].piece = piece->piece;
}

int main() {
  Board board;
  init_board(&board);

  Piece piece1 = {'X', {0, 0}};
  Piece piece2 = {'O', {1, 1}};
  Piece piece3 = {'X', {2, 2}};
  Piece piece4 = {'O', {3, 3}};

  board.pieces[0] = piece1;
  board.pieces[1] = piece2;
  board.pieces[2] = piece3;
  board.pieces[3] = piece4;
  board.num_pieces = 4;

  print_board(&board);

  Position new_position1 = {1, 0};
  move_piece(&board, &piece1, &new_position1);

  Position new_position2 = {2, 1};
  move_piece(&board, &piece2, &new_position2);

  print_board(&board);

  return 0;
}