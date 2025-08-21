//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define WHITE 'W'
#define BLACK 'B'
#define EMPTY ' '

typedef struct {
  char board[BOARD_SIZE][BOARD_SIZE];
  char turn;
  int white_pieces;
  int black_pieces;
} game_state;

void print_board(game_state *state) {
  printf("   a b c d e f g h\n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c", state->board[i][j]);
    }
    printf("\n");
  }
}

int is_valid_move(game_state *state, int start_row, int start_col, int end_row,
                   int end_col) {
  if (start_row < 0 || start_row >= BOARD_SIZE || start_col < 0 ||
      start_col >= BOARD_SIZE || end_row < 0 || end_row >= BOARD_SIZE ||
      end_col < 0 || end_col >= BOARD_SIZE) {
    return 0;
  }
  if (state->board[start_row][start_col] == EMPTY ||
      state->board[end_row][end_col] != EMPTY) {
    return 0;
  }
  if (state->turn == WHITE) {
    if (end_row <= start_row) {
      return 0;
    }
    if (state->board[start_row][start_col] == 'w' && end_row - start_row == 1) {
      return 0;
    }
    if (state->board[start_row][start_col] == 'W' && end_row - start_row == 2 &&
        state->board[start_row + 1][start_col] == BLACK) {
      return 1;
    }
  } else {
    if (end_row >= start_row) {
      return 0;
    }
    if (state->board[start_row][start_col] == 'b' && start_row - end_row == 1) {
      return 0;
    }
    if (state->board[start_row][start_col] == 'B' && start_row - end_row == 2 &&
        state->board[start_row - 1][start_col] == WHITE) {
      return 1;
    }
  }
  return 0;
}

void make_move(game_state *state, int start_row, int start_col, int end_row,
                int end_col) {
  state->board[end_row][end_col] = state->board[start_row][start_col];
  state->board[start_row][start_col] = EMPTY;
  if (state->turn == WHITE) {
    if (end_row == BOARD_SIZE - 1) {
      state->board[end_row][end_col] = 'W';
    }
    if (state->board[end_row][end_col] == 'W' && end_row - start_row == 2 &&
        state->board[start_row + 1][start_col] == BLACK) {
      state->board[start_row + 1][start_col] = EMPTY;
      state->black_pieces--;
    }
  } else {
    if (end_row == 0) {
      state->board[end_row][end_col] = 'B';
    }
    if (state->board[end_row][end_col] == 'B' && start_row - end_row == 2 &&
        state->board[start_row - 1][start_col] == WHITE) {
      state->board[start_row - 1][start_col] = EMPTY;
      state->white_pieces--;
    }
  }
  state->turn = state->turn == WHITE ? BLACK : WHITE;
}

int is_game_over(game_state *state) {
  if (state->white_pieces == 0 || state->black_pieces == 0) {
    return 1;
  }
  int has_valid_moves = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (state->board[i][j] == WHITE || state->board[i][j] == 'w') {
        for (int k = 0; k < BOARD_SIZE; k++) {
          for (int l = 0; l < BOARD_SIZE; l++) {
            if (is_valid_move(state, i, j, k, l)) {
              has_valid_moves = 1;
            }
          }
        }
      } else if (state->board[i][j] == BLACK || state->board[i][j] == 'b') {
        for (int k = 0; k < BOARD_SIZE; k++) {
          for (int l = 0; l < BOARD_SIZE; l++) {
            if (is_valid_move(state, i, j, k, l)) {
              has_valid_moves = 1;
            }
          }
        }
      }
    }
  }
  return !has_valid_moves;
}

void get_player_move(game_state *state) {
  int start_row, start_col, end_row, end_col;
  while (1) {
    printf("Enter the starting row and column: ");
    scanf("%d %d", &start_row, &start_col);
    printf("Enter the ending row and column: ");
    scanf("%d %d", &end_row, &end_col);
    if (is_valid_move(state, start_row - 1, start_col - 1, end_row - 1,
                       end_col - 1)) {
      break;
    } else {
      printf("Invalid move. Please try again.\n");
    }
  }
  make_move(state, start_row - 1, start_col - 1, end_row - 1, end_col - 1);
}

int main() {
  game_state state;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if ((i + j) % 2 == 0) {
        state.board[i][j] = EMPTY;
      } else if (i < 3) {
        state.board[i][j] = BLACK;
        state.black_pieces++;
      } else if (i > 4) {
        state.board[i][j] = WHITE;
        state.white_pieces++;
      }
    }
  }
  state.turn = WHITE;
  print_board(&state);
  while (!is_game_over(&state)) {
    if (state.turn == WHITE) {
      printf("White's turn\n");
    } else {
      printf("Black's turn\n");
    }
    get_player_move(&state);
    print_board(&state);
  }
  if (state.white_pieces == 0) {
    printf("Black wins!\n");
  } else {
    printf("White wins!\n");
  }
  return 0;
}