//Gemma-7B DATASET v1.0 Category: Chess engine ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BOARD_SIZE 64

typedef struct Move {
  int from_square, to_square, piece_moved, move_type;
} Move;

Move make_move(char move_str) {
  Move move;
  move.from_square = move_str - 'a' + 1;
  move.to_square = move_str - 'a' + 1;
  switch (move_str) {
    case 'p':
      move.piece_moved = 1;
      move.move_type = 0;
      break;
    case 'r':
      move.piece_moved = 2;
      move.move_type = 1;
      break;
    case 'b':
      move.piece_moved = 3;
      move.move_type = 2;
      break;
    case 'n':
      move.piece_moved = 4;
      move.move_type = 3;
      break;
    case 'q':
      move.piece_moved = 5;
      move.move_type = 4;
      break;
    case 'k':
      move.piece_moved = 6;
      move.move_type = 5;
      break;
  }
  return move;
}

int main() {
  char move_str;
  Move move;

  printf("Enter your move: ");
  move_str = getchar();

  move = make_move(move_str);

  printf("Move: %d-%d, piece: %d, type: %d\n", move.from_square, move.to_square, move.piece_moved, move.move_type);

  return 0;
}