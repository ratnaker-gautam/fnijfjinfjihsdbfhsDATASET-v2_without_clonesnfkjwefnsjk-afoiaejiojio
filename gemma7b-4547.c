//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3

typedef struct Board {
  int **cells;
  int current_player;
  int game_status;
} Board;

Board *init_board() {
  Board *board = (Board *)malloc(sizeof(Board));
  board->cells = (int **)malloc(BOARD_SIZE * sizeof(int *));
  for (int i = 0; i < BOARD_SIZE; i++) {
    board->cells[i] = (int *)malloc(BOARD_SIZE * sizeof(int));
  }
  board->current_player = 1;
  board->game_status = 0;
  return board;
}

void play_game(Board *board) {
  int move_row, move_col;
  printf("Enter row (1-3): ");
  scanf("%d", &move_row);
  printf("Enter column (1-3): ");
  scanf("%d", &move_col);

  if (!valid_move(board, move_row, move_col)) {
    printf("Invalid move.\n");
    return;
  }

  board->cells[move_row][move_col] = board->current_player;

  if (check_win(board, board->current_player)) {
    board->game_status = 1;
    printf("Congratulations, Player %d, you won!\n", board->current_player);
  } else if (board->cells[0][0] == board->cells[0][1] && board->cells[0][1] == board->cells[0][2] && board->cells[0][2] == board->current_player) {
    board->game_status = 1;
    printf("Congratulations, Player %d, you won!\n", board->current_player);
  } else if (board->cells[1][0] == board->cells[1][1] && board->cells[1][1] == board->cells[1][2] && board->cells[1][2] == board->current_player) {
    board->game_status = 1;
    printf("Congratulations, Player %d, you won!\n", board->current_player);
  } else if (board->cells[2][0] == board->cells[2][1] && board->cells[2][1] == board->cells[2][2] && board->cells[2][2] == board->current_player) {
    board->game_status = 1;
    printf("Congratulations, Player %d, you won!\n", board->current_player);
  } else if (board->cells[0][0] == board->cells[1][0] && board->cells[1][0] == board->cells[2][0] && board->cells[2][0] == board->current_player) {
    board->game_status = 1;
    printf("Congratulations, Player %d, you won!\n", board->current_player);
  } else if (board->cells[0][1] == board->cells[1][1] && board->cells[1][1] == board->cells[2][1] && board->cells[2][1] == board->current_player) {
    board->game_status = 1;
    printf("Congratulations, Player %d, you won!\n", board->current_player);
  } else if (board->cells[0][2] == board->cells[1][2] && board->cells[1][2] == board->cells[2][2] && board->cells[2][2] == board->current_player) {
    board->game_status = 1;
    printf("Congratulations, Player %d, you won!\n", board->current_player);
  } else if (board->cells[0][0] == board->cells[1][1] && board->cells[1][1] == board->cells[2][2] && board->cells[2][2] == board->current_player) {
    board->game_status = 1;
    printf("Congratulations, Player %d, you won!\n", board->current_player);
  } else if (board->cells[0][2] == board->cells[1][1] && board->cells[1][1] == board->cells[2][0] && board->cells[2][0] == board->current_player) {
    board->game_status = 1;
    printf("Congratulations, Player %d, you won!\n", board->current_player);
  } else if (board->cells[0][0] == board->cells[1][0] && board->cells[1][0] == board->cells[2][0] && board->cells[2][0] == 0) {
    board->game_status = 2;
    printf("It's a draw!\n");
  } else {
    board->current_player = (board->current_player == 1) ? 2 : 1;
  }
}

int valid_move(Board *board, int move_row, int move_col) {
  return board->cells[move_row][move_col] == 0 && move_row >= 0 && move_row < BOARD_SIZE && move_col >= 0 && move_col < BOARD_SIZE;
}

int check_win(Board *board, int player) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board->cells[0][i] == player && board->cells[1][i] == player && board->cells[2][i] == player) {
      return 1;
    }
  }

  for (int j = 0; j < BOARD_SIZE; j++) {
    if (board->cells[j][0] == player && board->cells[j][1] == player && board->cells[j][2] == player) {
      return 1;
    }
  }

  if (board->cells[0][0] == player && board->cells[1][1] == player && board->cells[2][2] == player) {
    return 1;
  }

  if (board->cells[0][2] == player && board->cells[1][1] == player && board->cells[2][0] == player) {
    return 1;
  }

  return 0;
}

int main() {
  Board *board = init_board();
  play_game(board);

  return 0;
}