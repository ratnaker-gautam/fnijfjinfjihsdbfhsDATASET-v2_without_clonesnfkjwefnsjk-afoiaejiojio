//Code Llama-13B DATASET v1.0 Category: Chess AI ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8
#define WHITE 1
#define BLACK 2
#define EMPTY 0

typedef struct {
  int x;
  int y;
} Coord;

typedef struct {
  int player;
  int board[BOARD_SIZE][BOARD_SIZE];
} Game;

void print_board(Game* game) {
  printf("  1   2   3   4   5   6   7   8\n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (game->board[i][j] == WHITE) {
        printf("W ");
      } else if (game->board[i][j] == BLACK) {
        printf("B ");
      } else {
        printf("- ");
      }
    }
    printf("\n");
  }
}

void init_game(Game* game) {
  game->player = WHITE;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      game->board[i][j] = EMPTY;
    }
  }
}

void make_move(Game* game, int player, Coord coord) {
  game->board[coord.x][coord.y] = player;
  game->player = player == WHITE ? BLACK : WHITE;
}

void random_move(Game* game) {
  Coord coord;
  coord.x = rand() % BOARD_SIZE;
  coord.y = rand() % BOARD_SIZE;
  make_move(game, game->player, coord);
}

int main() {
  Game game;
  init_game(&game);
  print_board(&game);
  random_move(&game);
  print_board(&game);
  return 0;
}