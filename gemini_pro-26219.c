//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define PIECE_EMPTY 0
#define PIECE_BLACK 1
#define PIECE_WHITE 2
#define PIECE_KING 3

typedef struct {
  int x;
  int y;
} Position;

typedef struct {
  int type;
  Position position;
} Piece;

typedef struct {
  Piece board[BOARD_SIZE][BOARD_SIZE];
  int turn; // 1 for black, 2 for white
} Game;

void init_board(Game *game) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      game->board[i][j].type = PIECE_EMPTY;
      if ((i + j) % 2 == 0) {
        if (i < 3) {
          game->board[i][j].type = PIECE_BLACK;
        } else if (i > 4) {
          game->board[i][j].type = PIECE_WHITE;
        }
      }
    }
  }
}

void print_board(Game *game) {
  printf("  ");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
  }
  printf("\n");

  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
    for (int j = 0; j < BOARD_SIZE; j++) {
      switch (game->board[i][j].type) {
        case PIECE_EMPTY:
          printf("  ");
          break;
        case PIECE_BLACK:
          printf("B ");
          break;
        case PIECE_WHITE:
          printf("W ");
          break;
        case PIECE_KING:
          printf("K ");
          break;
      }
    }
    printf("\n");
  }
}

int get_valid_moves(Game *game, Position *moves, int max_moves) {
  int num_moves = 0;

  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      Piece piece = game->board[i][j];
      if (piece.type != PIECE_EMPTY && piece.type == game->turn) {
        if (piece.type == PIECE_BLACK || piece.type == PIECE_KING) {
          if (i + 1 < BOARD_SIZE && j + 1 < BOARD_SIZE && game->board[i + 1][j + 1].type == PIECE_EMPTY) {
            moves[num_moves++] = (Position){i + 1, j + 1};
          }
          if (i + 1 < BOARD_SIZE && j - 1 >= 0 && game->board[i + 1][j - 1].type == PIECE_EMPTY) {
            moves[num_moves++] = (Position){i + 1, j - 1};
          }
          if (piece.type == PIECE_KING) {
            if (i - 1 >= 0 && j + 1 < BOARD_SIZE && game->board[i - 1][j + 1].type == PIECE_EMPTY) {
              moves[num_moves++] = (Position){i - 1, j + 1};
            }
            if (i - 1 >= 0 && j - 1 >= 0 && game->board[i - 1][j - 1].type == PIECE_EMPTY) {
              moves[num_moves++] = (Position){i - 1, j - 1};
            }
          }
        } else if (piece.type == PIECE_WHITE || piece.type == PIECE_KING) {
          if (i - 1 >= 0 && j + 1 < BOARD_SIZE && game->board[i - 1][j + 1].type == PIECE_EMPTY) {
            moves[num_moves++] = (Position){i - 1, j + 1};
          }
          if (i - 1 >= 0 && j - 1 >= 0 && game->board[i - 1][j - 1].type == PIECE_EMPTY) {
            moves[num_moves++] = (Position){i - 1, j - 1};
          }
          if (piece.type == PIECE_KING) {
            if (i + 1 < BOARD_SIZE && j + 1 < BOARD_SIZE && game->board[i + 1][j + 1].type == PIECE_EMPTY) {
              moves[num_moves++] = (Position){i + 1, j + 1};
            }
            if (i + 1 < BOARD_SIZE && j - 1 >= 0 && game->board[i + 1][j - 1].type == PIECE_EMPTY) {
              moves[num_moves++] = (Position){i + 1, j - 1};
            }
          }
        }
      }
    }
  }

  return num_moves;
}

int make_move(Game *game, Position move) {
  Piece piece = game->board[move.x][move.y];
  if (piece.type == PIECE_EMPTY) {
    return -1;
  }
  if (piece.type == game->turn) {
    game->board[move.x][move.y] = game->board[piece.position.x][piece.position.y];
    game->board[piece.position.x][piece.position.y] = piece;
    piece.position = move;
    if (game->turn == PIECE_BLACK && move.x == BOARD_SIZE - 1) {
      piece.type = PIECE_KING;
    } else if (game->turn == PIECE_WHITE && move.x == 0) {
      piece.type = PIECE_KING;
    }
    game->turn = 3 - game->turn;
    return 0;
  } else {
    return -1;
  }
}

int main() {
  Game game;
  init_board(&game);

  Position moves[BOARD_SIZE * BOARD_SIZE];
  int num_moves;

  while (1) {
    print_board(&game);

    num_moves = get_valid_moves(&game, moves, BOARD_SIZE * BOARD_SIZE);
    if (num_moves == 0) {
      printf("Game over\n");
      break;
    }

    int move_index;
    printf("Enter move index (1-%d): ", num_moves);
    scanf("%d", &move_index);

    if (move_index < 1 || move_index > num_moves) {
      printf("Invalid move index\n");
      continue;
    }

    if (make_move(&game, moves[move_index - 1])) {
      printf("Invalid move\n");
    }
  }

  return 0;
}