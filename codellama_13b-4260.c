//Code Llama-13B DATASET v1.0 Category: Tic Tac Toe AI ; Style: invasive
/*
 * Tic Tac Toe AI
 * Invasive style
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define EMPTY_CELL 0
#define PLAYER_X 1
#define PLAYER_O 2

int board[BOARD_SIZE][BOARD_SIZE];

void print_board(void) {
  printf(" 1 | 2 | 3 \n");
  printf(" --------- \n");
  printf(" 4 | 5 | 6 \n");
  printf(" --------- \n");
  printf(" 7 | 8 | 9 \n");
}

void init_board(void) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = EMPTY_CELL;
    }
  }
}

void update_board(int row, int col, int player) {
  board[row][col] = player;
}

int check_win(int player) {
  // Check rows
  for (int i = 0; i < BOARD_SIZE; i++) {
    int row_sum = 0;
    for (int j = 0; j < BOARD_SIZE; j++) {
      row_sum += board[i][j];
    }
    if (row_sum == player * BOARD_SIZE) {
      return 1;
    }
  }

  // Check columns
  for (int j = 0; j < BOARD_SIZE; j++) {
    int col_sum = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
      col_sum += board[i][j];
    }
    if (col_sum == player * BOARD_SIZE) {
      return 1;
    }
  }

  // Check diagonals
  int diag_sum = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    diag_sum += board[i][i];
  }
  if (diag_sum == player * BOARD_SIZE) {
    return 1;
  }

  diag_sum = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    diag_sum += board[i][BOARD_SIZE - i - 1];
  }
  if (diag_sum == player * BOARD_SIZE) {
    return 1;
  }

  return 0;
}

void make_move(int player) {
  int row, col;

  // Randomly select an empty cell
  do {
    row = rand() % BOARD_SIZE;
    col = rand() % BOARD_SIZE;
  } while (board[row][col] != EMPTY_CELL);

  update_board(row, col, player);
}

int main(void) {
  srand(time(NULL));

  init_board();
  print_board();

  int player = PLAYER_X;
  while (1) {
    make_move(player);
    print_board();

    if (check_win(player)) {
      printf("Player %d wins!\n", player);
      break;
    }

    player = player == PLAYER_X ? PLAYER_O : PLAYER_X;
  }

  return 0;
}