//GEMINI-pro DATASET v1.0 Category: Chess engine ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define NUM_PIECES 6

typedef struct {
  int x;
  int y;
} Position;

typedef struct {
  char type;
  char color;
  Position position;
} Piece;

Piece board[BOARD_SIZE][BOARD_SIZE];

void print_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j].type == ' ') {
        printf("  ");
      } else {
        printf("%c%c", board[i][j].color, board[i][j].type);
      }
    }
    printf("\n");
  }
}

int main() {
  // Initialize the board.
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j].type = ' ';
      board[i][j].color = ' ';
      board[i][j].position.x = i;
      board[i][j].position.y = j;
    }
  }

  // Place the pieces on the board.
  board[0][0].type = 'r';
  board[0][0].color = 'w';
  board[0][1].type = 'n';
  board[0][1].color = 'w';
  board[0][2].type = 'b';
  board[0][2].color = 'w';
  board[0][3].type = 'q';
  board[0][3].color = 'w';
  board[0][4].type = 'k';
  board[0][4].color = 'w';
  board[0][5].type = 'b';
  board[0][5].color = 'w';
  board[0][6].type = 'n';
  board[0][6].color = 'w';
  board[0][7].type = 'r';
  board[0][7].color = 'w';

  board[7][0].type = 'r';
  board[7][0].color = 'b';
  board[7][1].type = 'n';
  board[7][1].color = 'b';
  board[7][2].type = 'b';
  board[7][2].color = 'b';
  board[7][3].type = 'q';
  board[7][3].color = 'b';
  board[7][4].type = 'k';
  board[7][4].color = 'b';
  board[7][5].type = 'b';
  board[7][5].color = 'b';
  board[7][6].type = 'n';
  board[7][6].color = 'b';
  board[7][7].type = 'r';
  board[7][7].color = 'b';

  for (int i = 2; i < 6; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j].type = 'p';
      if (i == 2) {
        board[i][j].color = 'w';
      } else {
        board[i][j].color = 'b';
      }
    }
  }

  // Print the board.
  print_board();

  return 0;
}