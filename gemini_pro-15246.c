//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: invasive
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define RED 1
#define BLACK 2
#define EMPTY 0

int board[BOARD_SIZE][BOARD_SIZE];

void init_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (i < 3) {
        board[i][j] = BLACK;
      } else if (i > 4) {
        board[i][j] = RED;
      } else {
        board[i][j] = EMPTY;
      }
    }
  }
}

void print_board() {
  printf("  ");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
  }
  printf("\n");

  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
    for (int j = 0; j < BOARD_SIZE; j++) {
      switch (board[i][j]) {
        case RED:
          printf("R ");
          break;
        case BLACK:
          printf("B ");
          break;
        case EMPTY:
          printf("- ");
          break;
      }
    }
    printf("\n");
  }
}

int get_player_input() {
  int player;
  printf("Enter player (1 for RED, 2 for BLACK): ");
  scanf("%d", &player);
  return player;
}

int get_move_input() {
  int move;
  printf("Enter move (row, col): ");
  scanf("%d %d", &move, &move);
  return move;
}

int check_move(int player, int move) {
  int valid = 0;
  int row = move / 10 - 1;
  int col = move % 10 - 1;

  if (row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE) {
    if (board[row][col] == EMPTY) {
      valid = 1;
    } else if (board[row][col] == player) {
      valid = 1;
    }
  }

  return valid;
}

void make_move(int player, int move) {
  int row = move / 10 - 1;
  int col = move % 10 - 1;

  board[row][col] = player;
}

int check_win(int player) {
  int win = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == player) {
        win = 1;
      }
    }
  }

  return win;
}

int main() {
  init_board();
  print_board();

  int player = get_player_input();
  int move;

  while (!check_win(player)) {
    move = get_move_input();
    if (check_move(player, move)) {
      make_move(player, move);
      print_board();
      player = (player == RED) ? BLACK : RED;
    } else {
      printf("Invalid move!\n");
    }
  }

  printf("Player %d wins!\n", player);

  return 0;
}