//Code Llama-13B DATASET v1.0 Category: Tic Tac Toe AI ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define MAX_SCORE 3

typedef enum { EMPTY, X, O } SquareValue;

typedef struct {
  SquareValue board[BOARD_SIZE][BOARD_SIZE];
  int score;
  int turn;
} GameState;

void print_board(GameState state) {
  int i, j;
  for (i = 0; i < BOARD_SIZE; i++) {
    for (j = 0; j < BOARD_SIZE; j++) {
      switch (state.board[i][j]) {
      case EMPTY:
        printf(" ");
        break;
      case X:
        printf("X");
        break;
      case O:
        printf("O");
        break;
      }
    }
    printf("\n");
  }
}

void make_move(GameState* state, int row, int col, SquareValue player) {
  state->board[row][col] = player;
  state->turn++;
}

void evaluate_game(GameState* state) {
  int i, j, k;
  SquareValue player = state->board[0][0];
  for (i = 0; i < BOARD_SIZE; i++) {
    for (j = 0; j < BOARD_SIZE; j++) {
      if (state->board[i][j] != player) {
        player = state->board[i][j];
        break;
      }
    }
  }
  if (player == EMPTY) {
    state->score = 0;
    return;
  }
  for (i = 0; i < BOARD_SIZE; i++) {
    for (j = 0; j < BOARD_SIZE; j++) {
      if (state->board[i][j] == player) {
        state->score++;
      }
    }
  }
}

void ai_move(GameState* state) {
  int i, j, k;
  int best_move = -1;
  int best_score = -1;
  for (i = 0; i < BOARD_SIZE; i++) {
    for (j = 0; j < BOARD_SIZE; j++) {
      if (state->board[i][j] == EMPTY) {
        make_move(state, i, j, X);
        evaluate_game(state);
        if (state->score > best_score) {
          best_move = i * BOARD_SIZE + j;
          best_score = state->score;
        }
        make_move(state, i, j, EMPTY);
      }
    }
  }
  if (best_move == -1) {
    return;
  }
  make_move(state, best_move / BOARD_SIZE, best_move % BOARD_SIZE, O);
}

int main() {
  GameState state = {
    .board = {
      { EMPTY, EMPTY, EMPTY },
      { EMPTY, EMPTY, EMPTY },
      { EMPTY, EMPTY, EMPTY },
    },
    .score = 0,
    .turn = 0,
  };
  while (1) {
    print_board(state);
    if (state.turn % 2 == 0) {
      int row, col;
      printf("Enter move: ");
      scanf("%d %d", &row, &col);
      make_move(&state, row, col, X);
    } else {
      ai_move(&state);
    }
    evaluate_game(&state);
    if (state.score >= MAX_SCORE) {
      break;
    }
  }
  print_board(state);
  return 0;
}