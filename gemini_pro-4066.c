//GEMINI-pro DATASET v1.0 Category: Chess engine ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef struct {
  int x;
  int y;
} Position;

typedef struct {
  char type;
  char color;
} Piece;

typedef struct {
  Piece board[BOARD_SIZE][BOARD_SIZE];
  int turn;
} Game;

void init_game(Game *game) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      game->board[i][j].type = ' ';
      game->board[i][j].color = ' ';
    }
  }

  // Place the pawns
  for (int i = 0; i < BOARD_SIZE; i++) {
    game->board[1][i].type = 'P';
    game->board[1][i].color = 'w';
    game->board[6][i].type = 'P';
    game->board[6][i].color = 'b';
  }

  // Place the other pieces
  game->board[0][0].type = 'R';
  game->board[0][0].color = 'w';
  game->board[0][1].type = 'N';
  game->board[0][1].color = 'w';
  game->board[0][2].type = 'B';
  game->board[0][2].color = 'w';
  game->board[0][3].type = 'Q';
  game->board[0][3].color = 'w';
  game->board[0][4].type = 'K';
  game->board[0][4].color = 'w';
  game->board[0][5].type = 'B';
  game->board[0][5].color = 'w';
  game->board[0][6].type = 'N';
  game->board[0][6].color = 'w';
  game->board[0][7].type = 'R';
  game->board[0][7].color = 'w';

  game->board[7][0].type = 'R';
  game->board[7][0].color = 'b';
  game->board[7][1].type = 'N';
  game->board[7][1].color = 'b';
  game->board[7][2].type = 'B';
  game->board[7][2].color = 'b';
  game->board[7][3].type = 'Q';
  game->board[7][3].color = 'b';
  game->board[7][4].type = 'K';
  game->board[7][4].color = 'b';
  game->board[7][5].type = 'B';
  game->board[7][5].color = 'b';
  game->board[7][6].type = 'N';
  game->board[7][6].color = 'b';
  game->board[7][7].type = 'R';
  game->board[7][7].color = 'b';

  game->turn = 'w';
}

void print_board(Game *game) {
  printf("  a b c d e f g h\n");
  printf("+-----------------+\n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d|", i + 1);
    for (int j = 0; j < BOARD_SIZE; j++) {
      Piece piece = game->board[i][j];
      if (piece.type == ' ') {
        printf("  ");
      } else {
        printf("%c%c", piece.color, piece.type);
      }
    }
    printf("|\n");
  }
  printf("+-----------------+\n");
}

int main() {
  Game game;
  init_game(&game);
  print_board(&game);

  return 0;
}