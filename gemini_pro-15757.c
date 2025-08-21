//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: invasive
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define PLAYER_1 'X'
#define PLAYER_2 'O'
#define EMPTY ' '

typedef struct {
  char board[BOARD_SIZE][BOARD_SIZE];
  char current_player;
} game_state;

void init_game(game_state *game) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if ((i + j) % 2 == 0) {
        if (i < 3) {
          game->board[i][j] = PLAYER_1;
        } else if (i > 4) {
          game->board[i][j] = PLAYER_2;
        } else {
          game->board[i][j] = EMPTY;
        }
      } else {
        game->board[i][j] = EMPTY;
      }
    }
  }

  game->current_player = PLAYER_1;
}

void print_board(game_state *game) {
  printf("  ");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
  }
  printf("\n");

  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", game->board[i][j]);
    }
    printf("\n");
  }
}

int is_valid_move(game_state *game, int from_row, int from_col, int to_row,
                  int to_col) {
  if (from_row < 0 || from_col < 0 || from_row >= BOARD_SIZE ||
      from_col >= BOARD_SIZE || to_row < 0 || to_col < 0 || to_row >= BOARD_SIZE ||
      to_col >= BOARD_SIZE) {
    return 0;
  }

  if (game->board[from_row][from_col] != game->current_player) {
    return 0;
  }

  if (game->board[to_row][to_col] != EMPTY) {
    return 0;
  }

  int diff_row = to_row - from_row;
  int diff_col = to_col - from_col;

  if (game->current_player == PLAYER_1) {
    if (diff_row == -1 && diff_col == -1) {
      return 1;
    } else if (diff_row == -2 && diff_col == -2 &&
               game->board[from_row + 1][from_col + 1] == PLAYER_2) {
      return 1;
    }
  } else if (game->current_player == PLAYER_2) {
    if (diff_row == 1 && diff_col == 1) {
      return 1;
    } else if (diff_row == 2 && diff_col == 2 &&
               game->board[from_row - 1][from_col - 1] == PLAYER_1) {
      return 1;
    }
  }

  return 0;
}

void make_move(game_state *game, int from_row, int from_col, int to_row,
               int to_col) {
  game->board[from_row][from_col] = EMPTY;
  game->board[to_row][to_col] = game->current_player;

  if (abs(to_row - from_row) == 2) {
    int jump_row = (from_row + to_row) / 2;
    int jump_col = (from_col + to_col) / 2;
    game->board[jump_row][jump_col] = EMPTY;
  }

  if (to_row == 0 && game->current_player == PLAYER_1) {
    game->board[to_row][to_col] = PLAYER_1;
  } else if (to_row == BOARD_SIZE - 1 && game->current_player == PLAYER_2) {
    game->board[to_row][to_col] = PLAYER_2;
  }

  game->current_player =
      game->current_player == PLAYER_1 ? PLAYER_2 : PLAYER_1;
}

int is_game_over(game_state *game) {
  int player_1_count = 0;
  int player_2_count = 0;

  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (game->board[i][j] == PLAYER_1) {
        player_1_count++;
      } else if (game->board[i][j] == PLAYER_2) {
        player_2_count++;
      }
    }
  }

  if (player_1_count == 0) {
    return PLAYER_2;
  } else if (player_2_count == 0) {
    return PLAYER_1;
  } else {
    return 0;
  }
}

int main() {
  game_state game;
  init_game(&game);

  while (1) {
    print_board(&game);

    int from_row, from_col, to_row, to_col;
    printf("Enter your move (from row, from col, to row, to col): ");
    scanf("%d %d %d %d", &from_row, &from_col, &to_row, &to_col);

    if (!is_valid_move(&game, from_row - 1, from_col - 1, to_row - 1,
                       to_col - 1)) {
      printf("Invalid move!\n");
      continue;
    }

    make_move(&game, from_row - 1, from_col - 1, to_row - 1, to_col - 1);

    int winner = is_game_over(&game);
    if (winner != 0) {
      print_board(&game);
      printf("Player %c wins!\n", winner);
      break;
    }
  }

  return 0;
}