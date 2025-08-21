//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef enum { EMPTY, BLACK, WHITE } Piece;

typedef struct {
  Piece board[BOARD_SIZE][BOARD_SIZE];
  Piece turn;
} Game;

void init_game(Game *game) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if ((i + j) % 2 == 0) {
        if (i < 3) {
          game->board[i][j] = BLACK;
        } else if (i > 4) {
          game->board[i][j] = WHITE;
        } else {
          game->board[i][j] = EMPTY;
        }
      } else {
        game->board[i][j] = EMPTY;
      }
    }
  }
  game->turn = BLACK;
}

void print_board(const Game *game) {
  printf("  ");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
  }
  printf("\n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
    for (int j = 0; j < BOARD_SIZE; j++) {
      switch (game->board[i][j]) {
      case EMPTY:
        printf(". ");
        break;
      case BLACK:
        printf("B ");
        break;
      case WHITE:
        printf("W ");
        break;
      }
    }
    printf("\n");
  }
}

int is_valid_move(const Game *game, int x1, int y1, int x2, int y2) {
  if (x1 < 0 || x1 >= BOARD_SIZE || y1 < 0 || y1 >= BOARD_SIZE ||
      x2 < 0 || x2 >= BOARD_SIZE || y2 < 0 || y2 >= BOARD_SIZE) {
    return 0;
  }
  if (game->board[x1][y1] == EMPTY) {
    return 0;
  }
  if (game->board[x1][y1] == game->turn && game->board[x2][y2] == EMPTY) {
    if (abs(x1 - x2) == 1 && abs(y1 - y2) == 1) {
      return 1;
    } else if (abs(x1 - x2) == 2 && abs(y1 - y2) == 2 &&
               game->board[(x1 + x2) / 2][(y1 + y2) / 2] ==
                   (game->turn == BLACK ? WHITE : BLACK)) {
      return 1;
    }
  }
  return 0;
}

void make_move(Game *game, int x1, int y1, int x2, int y2) {
  if (!is_valid_move(game, x1, y1, x2, y2)) {
    return;
  }
  game->board[x2][y2] = game->board[x1][y1];
  game->board[x1][y1] = EMPTY;
  if (abs(x1 - x2) == 2 && abs(y1 - y2) == 2) {
    game->board[(x1 + x2) / 2][(y1 + y2) / 2] = EMPTY;
  }
  if (y2 == 0 || y2 == BOARD_SIZE - 1) {
    game->board[x2][y2] = (game->turn == BLACK ? WHITE : BLACK);
  }
  game->turn = (game->turn == BLACK ? WHITE : BLACK);
}

int main() {
  Game game;
  init_game(&game);
  print_board(&game);

  while (1) {
    int x1, y1, x2, y2;
    printf("Enter the coordinates of the piece to move (x1, y1): ");
    scanf("%d %d", &x1, &y1);
    printf("Enter the coordinates of the destination (x2, y2): ");
    scanf("%d %d", &x2, &y2);
    make_move(&game, x1 - 1, y1 - 1, x2 - 1, y2 - 1);
    print_board(&game);
  }

  return 0;
}