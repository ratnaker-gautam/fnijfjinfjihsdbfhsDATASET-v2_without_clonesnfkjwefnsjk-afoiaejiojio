//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef enum {
  EMPTY,
  RED,
  BLACK
} piece_t;

typedef struct {
  piece_t board[BOARD_SIZE][BOARD_SIZE];
  int turn; // 1 for red, 2 for black
} game_t;

void init_board(game_t *game) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if ((i + j) % 2 == 0) {
        game->board[i][j] = EMPTY;
      } else if (i < 3) {
        game->board[i][j] = BLACK;
      } else if (i > 4) {
        game->board[i][j] = RED;
      } else {
        game->board[i][j] = EMPTY;
      }
    }
  }
  game->turn = 1;
}

void print_board(game_t *game) {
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
          printf("  ");
          break;
        case RED:
          printf("R ");
          break;
        case BLACK:
          printf("B ");
          break;
      }
    }
    printf("\n");
  }
}

int get_player_input(game_t *game) {
  int move;
  do {
    printf("Enter your move (e.g. 12): ");
    scanf("%d", &move);
  } while (move < 11 || move > 88 || (move % 10) % 2 == 0 ||
           game->board[(move - 1) / 10][(move - 1) % 10] != game->turn);
  return move;
}

int check_move(game_t *game, int move) {
  int i = (move - 1) / 10;
  int j = (move - 1) % 10;
  if (game->board[i][j] != game->turn) {
    return -1; // Invalid move
  }
  int di = (i + j) % 2 == 0 ? -1 : -2;
  int dj = (i + j) % 2 == 0 ? -1 : -2;
  if (game->board[i + di][j + dj] == 3 - game->turn &&
      game->board[i + 2 * di][j + 2 * dj] == EMPTY) {
    return 1; // Capture move
  } else if (game->board[i + di][j + dj] == EMPTY) {
    return 0; // Regular move
  } else {
    return -1; // Invalid move
  }
}

int make_move(game_t *game, int move) {
  int i = (move - 1) / 10;
  int j = (move - 1) % 10;
  int di = (i + j) % 2 == 0 ? -1 : -2;
  int dj = (i + j) % 2 == 0 ? -1 : -2;
  if (game->board[i + di][j + dj] == 3 - game->turn) {
    game->board[i + di][j + dj] = EMPTY;
  }
  game->board[i][j] = EMPTY;
  game->board[i + 2 * di][j + 2 * dj] = game->turn;
  if (game->turn == 1) {
    if (i == 0) {
      game->board[0][j] = game->turn + 2;
    }
  } else {
    if (i == 7) {
      game->board[7][j] = game->turn + 2;
    }
  }
  game->turn = 3 - game->turn;
}

int check_winner(game_t *game) {
  int red_count = 0;
  int black_count = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (game->board[i][j] == RED) {
        red_count++;
      } else if (game->board[i][j] == BLACK) {
        black_count++;
      }
    }
  }
  if (red_count == 0) {
    return 2; // Black wins
  } else if (black_count == 0) {
    return 1; // Red wins
  } else {
    return 0; // No winner yet
  }
}

int main() {
  game_t game;
  init_board(&game);
  print_board(&game);
  while (check_winner(&game) == 0) {
    int move = get_player_input(&game);
    int result = check_move(&game, move);
    if (result == -1) {
      printf("Invalid move, try again.\n");
    } else if (result == 0) {
      make_move(&game, move);
      print_board(&game);
    } else {
      make_move(&game, move);
      print_board(&game);
    }
  }
  int winner = check_winner(&game);
  if (winner == 1) {
    printf("Red wins!\n");
  } else if (winner == 2) {
    printf("Black wins!\n");
  }
  return 0;
}