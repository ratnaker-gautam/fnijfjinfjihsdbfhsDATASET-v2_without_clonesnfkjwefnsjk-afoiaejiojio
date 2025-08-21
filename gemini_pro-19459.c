//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef struct {
  int x, y;
} Position;

typedef struct {
  char piece;
  Position position;
} Piece;

typedef struct {
  Piece board[BOARD_SIZE][BOARD_SIZE];
  int turn;
} Game;

void init_game(Game *game) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if ((i + j) % 2 == 0) {
        if (i < 3) {
          game->board[i][j].piece = 'B';
        } else if (i > 4) {
          game->board[i][j].piece = 'W';
        } else {
          game->board[i][j].piece = ' ';
        }
      } else {
        game->board[i][j].piece = ' ';
      }

      game->board[i][j].position.x = i;
      game->board[i][j].position.y = j;
    }
  }

  game->turn = 'B';
}

void print_board(Game *game) {
  printf("  ");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i);
  }
  printf("\n");

  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i);
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", game->board[i][j].piece);
    }
    printf("\n");
  }
}

int is_valid_move(Game *game, Position start, Position end) {
  if (game->board[start.x][start.y].piece == ' ') {
    return 0;
  }

  if (game->turn == 'B') {
    if (end.x - start.x != 1 || end.y - start.y != 1 || game->board[end.x][end.y].piece != ' ') {
      return 0;
    }
  } else {
    if (end.x - start.x != -1 || end.y - start.y != 1 || game->board[end.x][end.y].piece != ' ') {
      return 0;
    }
  }

  return 1;
}

int make_move(Game *game, Position start, Position end) {
  if (!is_valid_move(game, start, end)) {
    return 0;
  }

  game->board[start.x][start.y].piece = ' ';
  game->board[end.x][end.y].piece = game->turn;

  game->turn = game->turn == 'B' ? 'W' : 'B';

  return 1;
}

int is_game_over(Game *game) {
  int black_count = 0;
  int white_count = 0;

  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (game->board[i][j].piece == 'B') {
        black_count++;
      } else if (game->board[i][j].piece == 'W') {
        white_count++;
      }
    }
  }

  if (black_count == 0 || white_count == 0) {
    return 1;
  }

  return 0;
}

int main() {
  Game game;

  init_game(&game);

  while (!is_game_over(&game)) {
    print_board(&game);

    Position start, end;

    printf("Enter the starting position (x, y): ");
    scanf("%d %d", &start.x, &start.y);

    printf("Enter the ending position (x, y): ");
    scanf("%d %d", &end.x, &end.y);

    if (make_move(&game, start, end)) {
      printf("Move successful\n");
    } else {
      printf("Invalid move\n");
    }
  }

  print_board(&game);

  if (game.turn == 'B') {
    printf("White wins!\n");
  } else {
    printf("Black wins!\n");
  }

  return 0;
}