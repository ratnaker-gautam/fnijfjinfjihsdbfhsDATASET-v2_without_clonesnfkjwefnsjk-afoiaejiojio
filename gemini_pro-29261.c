//GEMINI-pro DATASET v1.0 Category: Chess AI ; Style: safe
#include <stdio.h>
#include <stdlib.h>

typedef enum { EMPTY, WHITE, BLACK } Piece;
typedef struct {
  Piece piece;
  int row;
  int col;
} Square;

typedef struct {
  Square board[8][8];
  int turn;
} Game;

void print_game(Game *game) {
  printf("  a b c d e f g h\n");
  for (int i = 0; i < 8; i++) {
    printf("%d ", i + 1);
    for (int j = 0; j < 8; j++) {
      switch (game->board[i][j].piece) {
        case EMPTY:
          printf("  ");
          break;
        case WHITE:
          printf("W ");
          break;
        case BLACK:
          printf("B ");
          break;
      }
    }
    printf("\n");
  }
}

int main() {
  Game game;

  // Initialize the game board.
  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      game.board[i][j].piece = EMPTY;
    }
  }

  // Place the pieces on the board.
  game.board[0][0].piece = WHITE;
  game.board[0][1].piece = BLACK;
  game.board[0][2].piece = WHITE;
  game.board[0][3].piece = BLACK;
  game.board[0][4].piece = WHITE;
  game.board[0][5].piece = BLACK;
  game.board[0][6].piece = WHITE;
  game.board[0][7].piece = BLACK;

  game.board[7][0].piece = BLACK;
  game.board[7][1].piece = WHITE;
  game.board[7][2].piece = BLACK;
  game.board[7][3].piece = WHITE;
  game.board[7][4].piece = BLACK;
  game.board[7][5].piece = WHITE;
  game.board[7][6].piece = BLACK;
  game.board[7][7].piece = WHITE;

  game.turn = WHITE;

  // Print the game board.
  print_game(&game);

  return 0;
}