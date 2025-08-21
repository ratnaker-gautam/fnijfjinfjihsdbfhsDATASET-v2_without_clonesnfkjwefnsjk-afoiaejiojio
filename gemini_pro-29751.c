//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define PIECE_EMPTY 0
#define PIECE_WHITE 1
#define PIECE_BLACK 2
#define PIECE_WHITE_KING 3
#define PIECE_BLACK_KING 4

typedef struct {
  int board[BOARD_SIZE][BOARD_SIZE];
  int turn; // 1 for white, 2 for black
  int winner; // 0 for no winner, 1 for white, 2 for black
} game_state;

void print_board(game_state *state) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      switch (state->board[i][j]) {
        case PIECE_EMPTY:
          printf("  ");
          break;
        case PIECE_WHITE:
          printf("W ");
          break;
        case PIECE_BLACK:
          printf("B ");
          break;
        case PIECE_WHITE_KING:
          printf("WK");
          break;
        case PIECE_BLACK_KING:
          printf("BK");
          break;
      }
    }
    printf("\n");
  }
}

int get_valid_moves(game_state *state, int x, int y, int **moves) {
  int num_moves = 0;
  int dx[] = {-1, -1, 1, 1};
  int dy[] = {-1, 1, -1, 1};

  for (int i = 0; i < 4; i++) {
    int nx = x + dx[i];
    int ny = y + dy[i];

    if (nx >= 0 && nx < BOARD_SIZE && ny >= 0 && ny < BOARD_SIZE) {
      if (state->board[nx][ny] == PIECE_EMPTY) {
        moves[num_moves][0] = nx;
        moves[num_moves][1] = ny;
        num_moves++;
      } else if (state->board[nx][ny] == PIECE_BLACK && state->turn == 1) {
        int nnx = nx + dx[i];
        int nny = ny + dy[i];

        if (nnx >= 0 && nnx < BOARD_SIZE && nny >= 0 && nny < BOARD_SIZE && state->board[nnx][nny] == PIECE_EMPTY) {
          moves[num_moves][0] = nnx;
          moves[num_moves][1] = nny;
          num_moves++;
        }
      } else if (state->board[nx][ny] == PIECE_WHITE && state->turn == 2) {
        int nnx = nx + dx[i];
        int nny = ny + dy[i];

        if (nnx >= 0 && nnx < BOARD_SIZE && nny >= 0 && nny < BOARD_SIZE && state->board[nnx][nny] == PIECE_EMPTY) {
          moves[num_moves][0] = nnx;
          moves[num_moves][1] = nny;
          num_moves++;
        }
      }
    }
  }

  return num_moves;
}

int make_move(game_state *state, int x1, int y1, int x2, int y2) {
  if (state->board[x1][y1] == PIECE_EMPTY || state->board[x2][y2] != PIECE_EMPTY) {
    return 0; // invalid move
  }

  if (state->turn == 1) {
    if (state->board[x1][y1] == PIECE_WHITE && x2 == 0) {
      state->board[x1][y1] = PIECE_WHITE_KING;
    } else if (state->board[x1][y1] == PIECE_WHITE_KING || abs(x2 - x1) > 1 || abs(y2 - y1) > 1) {
      return 0; // invalid move
    }
  } else if (state->turn == 2) {
    if (state->board[x1][y1] == PIECE_BLACK && x2 == BOARD_SIZE - 1) {
      state->board[x1][y1] = PIECE_BLACK_KING;
    } else if (state->board[x1][y1] == PIECE_BLACK_KING || abs(x2 - x1) > 1 || abs(y2 - y1) > 1) {
      return 0; // invalid move
    }
  }

  state->board[x2][y2] = state->board[x1][y1];
  state->board[x1][y1] = PIECE_EMPTY;

  if (abs(x2 - x1) == 2 && abs(y2 - y1) == 2) {
    int nx = (x1 + x2) / 2;
    int ny = (y1 + y2) / 2;
    state->board[nx][ny] = PIECE_EMPTY;
  }

  state->turn = 3 - state->turn;

  return 1; // valid move
}

int check_winner(game_state *state) {
  int num_white = 0;
  int num_black = 0;

  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (state->board[i][j] == PIECE_WHITE || state->board[i][j] == PIECE_WHITE_KING) {
        num_white++;
      } else if (state->board[i][j] == PIECE_BLACK || state->board[i][j] == PIECE_BLACK_KING) {
        num_black++;
      }
    }
  }

  if (num_white == 0) {
    return 2; // black wins
  } else if (num_black == 0) {
    return 1; // white wins
  } else {
    return 0; // no winner yet
  }
}

int main() {
  game_state state = {0};

  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if ((i + j) % 2 == 0) {
        if (i < 3) {
          state.board[i][j] = PIECE_BLACK;
        } else if (i > 4) {
          state.board[i][j] = PIECE_WHITE;
        } else {
          state.board[i][j] = PIECE_EMPTY;
        }
      } else {
        state.board[i][j] = PIECE_EMPTY;
      }
    }
  }

  state.turn = 1;

  while (state.winner == 0) {
    print_board(&state);

    int x1, y1, x2, y2;
    printf("Enter the coordinates of the piece you want to move (x1, y1): ");
    scanf("%d %d", &x1, &y1);

    printf("Enter the coordinates of the square you want to move to (x2, y2): ");
    scanf("%d %d", &x2, &y2);

    if (!make_move(&state, x1, y1, x2, y2)) {
      printf("Invalid move. Try again.\n");
    }

    state.winner = check_winner(&state);
  }

  print_board(&state);

  if (state.winner == 1) {
    printf("White wins!\n");
  } else if (state.winner == 2) {
    printf("Black wins!\n");
  }

  return 0;
}