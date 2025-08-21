//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: careful
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

typedef struct {
  int x;
  int y;
} Position;

typedef struct {
  char type;
  char color;
  Position position;
} Piece;

typedef struct {
  Piece board[BOARD_SIZE][BOARD_SIZE];
  int current_player;
} Game;

void initialize_game(Game *game) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      game->board[i][j].type = ' ';
      game->board[i][j].color = ' ';
      game->board[i][j].position.x = i;
      game->board[i][j].position.y = j;
    }
  }

  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if ((i + j) % 2 == 0) {
        game->board[i][j].type = 'P';
        game->board[i][j].color = 'B';
      }
    }
  }

  for (int i = BOARD_SIZE - 3; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if ((i + j) % 2 == 0) {
        game->board[i][j].type = 'P';
        game->board[i][j].color = 'W';
      }
    }
  }

  game->current_player = 'B';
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
      printf("%c ", game->board[i][j].type);
    }
    printf("\n");
  }
}

int is_valid_move(Game *game, Position *from, Position *to) {
  Piece piece = game->board[from->x][from->y];

  if (piece.type == ' ') {
    return 0;
  }

  if (piece.color != game->current_player) {
    return 0;
  }

  int dx = to->x - from->x;
  int dy = to->y - from->y;

  if (piece.type == 'P') {
    if (game->current_player == 'B') {
      if (dx != -1 || dy != -1) {
        return 0;
      }
    } else {
      if (dx != 1 || dy != 1) {
        return 0;
      }
    }
  } else if (piece.type == 'K') {
    if (abs(dx) != 1 || abs(dy) != 1) {
      return 0;
    }
  }

  return 1;
}

void make_move(Game *game, Position *from, Position *to) {
  Piece piece = game->board[from->x][from->y];

  game->board[from->x][from->y].type = ' ';
  game->board[from->x][from->y].color = ' ';

  game->board[to->x][to->y].type = piece.type;
  game->board[to->x][to->y].color = piece.color;

  if (piece.type == 'P' && (to->x == 0 || to->x == BOARD_SIZE - 1)) {
    game->board[to->x][to->y].type = 'K';
  }

  game->current_player = game->current_player == 'B' ? 'W' : 'B';
}

int is_game_over(Game *game) {
  int black_pieces = 0;
  int white_pieces = 0;

  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      Piece piece = game->board[i][j];

      if (piece.type == 'P' || piece.type == 'K') {
        if (piece.color == 'B') {
          black_pieces++;
        } else if (piece.color == 'W') {
          white_pieces++;
        }
      }
    }
  }

  if (black_pieces == 0 || white_pieces == 0) {
    return 1;
  }

  return 0;
}

int main() {
  Game game;

  initialize_game(&game);

  while (!is_game_over(&game)) {
    print_board(&game);

    Position from;
    Position to;

    printf("Enter the coordinates of the piece you want to move (from x,y): ");
    scanf("%d %d", &from.x, &from.y);

    printf("Enter the coordinates of the square you want to move to (to x,y): ");
    scanf("%d %d", &to.x, &to.y);

    if (is_valid_move(&game, &from, &to)) {
      make_move(&game, &from, &to);
    } else {
      printf("Invalid move. Please try again.\n");
    }
  }

  print_board(&game);

  if (game.current_player == 'B') {
    printf("White wins!\n");
  } else {
    printf("Black wins!\n");
  }

  return 0;
}