//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define BLACK 1
#define WHITE -1
#define EMPTY 0

int board[BOARD_SIZE][BOARD_SIZE];
int turn = BLACK;
int winner = EMPTY;

void init_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (i < 3) {
        board[i][j] = BLACK;
      } else if (i > 4) {
        board[i][j] = WHITE;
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
      if (board[i][j] == BLACK) {
        printf("B ");
      } else if (board[i][j] == WHITE) {
        printf("W ");
      } else {
        printf("  ");
      }
    }
    printf("\n");
  }
}

int valid_move(int from_i, int from_j, int to_i, int to_j) {
  if (board[from_i][from_j] == EMPTY) {
    return 0;
  }

  if (board[from_i][from_j] == turn) {
    if (to_i - from_i == 1 && (to_j - from_j == 1 || to_j - from_j == -1)) {
      return 1;
    } else if (board[from_i + (to_i - from_i) / 2][from_j + (to_j - from_j) / 2] == -turn) {
      if (to_i - from_i == 2 && (to_j - from_j == 2 || to_j - from_j == -2)) {
        return 1;
      }
    }
  }

  return 0;
}

void make_move(int from_i, int from_j, int to_i, int to_j) {
  board[to_i][to_j] = board[from_i][from_j];
  board[from_i][from_j] = EMPTY;

  if (to_i == 0 || to_i == BOARD_SIZE - 1) {
    board[to_i][to_j] = turn * -1;
  }

  if (abs(to_i - from_i) == 2) {
    board[from_i + (to_i - from_i) / 2][from_j + (to_j - from_j) / 2] = EMPTY;
  }
}

int check_winner() {
  int black_count = 0;
  int white_count = 0;

  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == BLACK) {
        black_count++;
      } else if (board[i][j] == WHITE) {
        white_count++;
      }
    }
  }

  if (black_count == 0) {
    return WHITE;
  } else if (white_count == 0) {
    return BLACK;
  } else {
    return EMPTY;
  }
}

int main() {
  init_board();
  print_board();

  while (winner == EMPTY) {
    int from_i, from_j, to_i, to_j;

    printf("It's %s's turn.\n", turn == BLACK ? "Black" : "White");
    printf("Enter the coordinates of the piece you want to move (from_i, from_j): ");
    scanf("%d %d", &from_i, &from_j);

    printf("Enter the coordinates of the square you want to move to (to_i, to_j): ");
    scanf("%d %d", &to_i, &to_j);

    if (valid_move(from_i, from_j, to_i, to_j)) {
      make_move(from_i, from_j, to_i, to_j);
      turn *= -1;
      print_board();
    } else {
      printf("Invalid move. Please try again.\n");
    }

    winner = check_winner();
  }

  if (winner == BLACK) {
    printf("Black wins!\n");
  } else {
    printf("White wins!\n");
  }

  return 0;
}