//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <string.h>

#define BOARD_SIZE 3
#define NUM_SQUARES (BOARD_SIZE * BOARD_SIZE)

typedef enum {
  EMPTY,
  X,
  O
} Square;

typedef struct {
  Square squares[NUM_SQUARES];
  bool x_turn;
  int num_moves;
} Board;

typedef struct {
  int num_wins;
  int num_losses;
  int num_draws;
} Stats;

void print_board(Board *board) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      switch (board->squares[i * BOARD_SIZE + j]) {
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

bool is_valid_move(Board *board, int square) {
  return board->squares[square] == EMPTY;
}

void make_move(Board *board, int square) {
  if (board->x_turn) {
    board->squares[square] = X;
  } else {
    board->squares[square] = O;
  }
  board->x_turn = !board->x_turn;
  board->num_moves++;
}

int evaluate_board(Board *board) {
  // Check if there is a winner.
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board->squares[i * BOARD_SIZE + 0] != EMPTY &&
        board->squares[i * BOARD_SIZE + 0] == board->squares[i * BOARD_SIZE + 1] &&
        board->squares[i * BOARD_SIZE + 0] == board->squares[i * BOARD_SIZE + 2]) {
      return board->squares[i * BOARD_SIZE + 0] == X ? 1 : -1;
    }
    if (board->squares[0 * BOARD_SIZE + i] != EMPTY &&
        board->squares[0 * BOARD_SIZE + i] == board->squares[1 * BOARD_SIZE + i] &&
        board->squares[0 * BOARD_SIZE + i] == board->squares[2 * BOARD_SIZE + i]) {
      return board->squares[0 * BOARD_SIZE + i] == X ? 1 : -1;
    }
  }
  if (board->squares[0 * BOARD_SIZE + 0] != EMPTY &&
      board->squares[0 * BOARD_SIZE + 0] == board->squares[1 * BOARD_SIZE + 1] &&
      board->squares[0 * BOARD_SIZE + 0] == board->squares[2 * BOARD_SIZE + 2]) {
    return board->squares[0 * BOARD_SIZE + 0] == X ? 1 : -1;
  }
  if (board->squares[0 * BOARD_SIZE + 2] != EMPTY &&
      board->squares[0 * BOARD_SIZE + 2] == board->squares[1 * BOARD_SIZE + 1] &&
      board->squares[0 * BOARD_SIZE + 2] == board->squares[2 * BOARD_SIZE + 0]) {
    return board->squares[0 * BOARD_SIZE + 2] == X ? 1 : -1;
  }

  // Check if there is a draw.
  if (board->num_moves == NUM_SQUARES) {
    return 0;
  }

  // The game is still in progress.
  return -2;
}

int minimax(Board *board, int depth, bool maximizing_player) {
  int score = evaluate_board(board);
  if (score != -2) {
    return score;
  }

  int best_score = maximizing_player ? -2 : 2;
  for (int square = 0; square < NUM_SQUARES; square++) {
    if (is_valid_move(board, square)) {
      make_move(board, square);
      int score = minimax(board, depth + 1, !maximizing_player);
      make_move(board, square);  // Undo the move.
      if (maximizing_player) {
        best_score = fmax(best_score, score);
      } else {
        best_score = fmin(best_score, score);
      }
    }
  }

  return best_score;
}

int get_best_move(Board *board) {
  int best_score = -2;
  int best_move = -1;
  for (int square = 0; square < NUM_SQUARES; square++) {
    if (is_valid_move(board, square)) {
      make_move(board, square);
      int score = minimax(board, 0, false);
      make_move(board, square);  // Undo the move.
      if (score > best_score) {
        best_score = score;
        best_move = square;
      }
    }
  }

  return best_move;
}

void play_game(Board *board) {
  int winner = -2;
  while (winner == -2) {
    if (board->x_turn) {
      printf("Human's turn:\n");
      int move;
      do {
        printf("Enter a move (0-8): ");
        scanf("%d", &move);
      } while (!is_valid_move(board, move));
      make_move(board, move);
    } else {
      printf("AI's turn:\n");
      int move = get_best_move(board);
      make_move(board, move);
    }
    winner = evaluate_board(board);
    print_board(board);
  }
  if (winner == 1) {
    printf("Human wins!\n");
  } else if (winner == -1) {
    printf("AI wins!\n");
  } else {
    printf("Draw!\n");
  }
}

int main() {
  // Initialize the board.
  Board board;
  for (int i = 0; i < NUM_SQUARES; i++) {
    board.squares[i] = EMPTY;
  }
  board.x_turn = true;
  board.num_moves = 0;

  // Play the game.
  play_game(&board);

  // Print the final board.
  print_board(&board);

  return 0;
}