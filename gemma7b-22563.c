//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: Dennis Ritchie
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3

typedef struct Move {
  int row;
  int col;
} Move;

Move generate_move() {
  Move move;
  move.row = rand() % BOARD_SIZE;
  move.col = rand() % BOARD_SIZE;
  return move;
}

int main() {
  int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0},
                                 {0, 0, 0},
                                 {0, 0, 0}};
  Move move;
  int player = 1;
  int game_over = 0;

  while (!game_over) {
    move = generate_move();
    if (board[move.row][move.col] == 0) {
      board[move.row][move.col] = player;
      player = (player == 1) ? 2 : 1;
    } else {
      move = generate_move();
    }
    game_over = check_game_over(board, player);
  }

  return 0;
}

int check_game_over(int board[BOARD_SIZE][BOARD_SIZE], int player) {
  // Check rows
  for (int r = 0; r < BOARD_SIZE; r++) {
    if (board[r][0] == board[r][1] && board[r][0] == board[r][2] && board[r][0] == player) {
      return 1;
    }
  }

  // Check columns
  for (int c = 0; c < BOARD_SIZE; c++) {
    if (board[0][c] == board[1][c] && board[0][c] == board[2][c] && board[0][c] == player) {
      return 1;
    }
  }

  // Check diagonals
  if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0] == player) {
    return 1;
  }

  // If all else fails, it's a draw
  return 2;
}