//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define RED 1
#define BLACK 2
#define EMPTY 0

typedef struct {
  int color;
  int king;
} piece;

piece board[BOARD_SIZE][BOARD_SIZE];

void init_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j].color = EMPTY;
      board[i][j].king = 0;
    }
  }

  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if ((i + j) % 2 == 0) {
        board[i][j].color = BLACK;
      }
    }
  }

  for (int i = 5; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if ((i + j) % 2 == 0) {
        board[i][j].color = RED;
      }
    }
  }
}

void print_board() {
  printf("   ");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
  }
  printf("\n");

  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j].color == EMPTY) {
        printf(" -");
      } else if (board[i][j].color == RED) {
        printf(" R");
      } else if (board[i][j].color == BLACK) {
        printf(" B");
      }
    }
    printf("\n");
  }
}

int valid_move(int from_row, int from_col, int to_row, int to_col) {
  if (board[from_row][from_col].color == EMPTY) {
    return 0;
  }

  if (board[to_row][to_col].color != EMPTY) {
    return 0;
  }

  int diff_row = abs(to_row - from_row);
  int diff_col = abs(to_col - from_col);

  if (diff_row != diff_col) {
    return 0;
  }

  if (board[from_row][from_col].color == RED) {
    if (to_row > from_row) {
      return 0;
    }
  } else if (board[from_row][from_col].color == BLACK) {
    if (to_row < from_row) {
      return 0;
    }
  }

  return 1;
}

int jump_move(int from_row, int from_col, int to_row, int to_col) {
  if (!valid_move(from_row, from_col, to_row, to_col)) {
    return 0;
  }

  int diff_row = abs(to_row - from_row);
  int diff_col = abs(to_col - from_col);

  int mid_row = (from_row + to_row) / 2;
  int mid_col = (from_col + to_col) / 2;

  if (board[mid_row][mid_col].color == EMPTY) {
    return 0;
  }

  if (board[mid_row][mid_col].color == board[from_row][from_col].color) {
    return 0;
  }

  return 1;
}

void make_move(int from_row, int from_col, int to_row, int to_col) {
  if (!valid_move(from_row, from_col, to_row, to_col)) {
    return;
  }

  board[to_row][to_col].color = board[from_row][from_col].color;
  board[to_row][to_col].king = board[from_row][from_col].king;
  board[from_row][from_col].color = EMPTY;
  board[from_row][from_col].king = 0;

  if (abs(to_row - from_row) == 2) {
    int mid_row = (from_row + to_row) / 2;
    int mid_col = (from_col + to_col) / 2;
    board[mid_row][mid_col].color = EMPTY;
  }

  if (to_row == 0 || to_row == BOARD_SIZE - 1) {
    board[to_row][to_col].king = 1;
  }
}

int main() {
  init_board();
  print_board();

  while (1) {
    int from_row, from_col, to_row, to_col;

    printf("Enter the row and column of the piece you want to move (e.g. 1 2): ");
    scanf("%d %d", &from_row, &from_col);

    printf("Enter the row and column of the square you want to move to (e.g. 3 4): ");
    scanf("%d %d", &to_row, &to_col);

    if (jump_move(from_row - 1, from_col - 1, to_row - 1, to_col - 1)) {
      make_move(from_row - 1, from_col - 1, to_row - 1, to_col - 1);
    } else if (jump_move(from_row - 1, from_col + 1, to_row - 1, to_col + 1)) {
      make_move(from_row - 1, from_col + 1, to_row - 1, to_col + 1);
    } else if (valid_move(from_row - 1, from_col - 1, to_row - 1, to_col - 1)) {
      make_move(from_row - 1, from_col - 1, to_row - 1, to_col - 1);
    } else if (valid_move(from_row - 1, from_col + 1, to_row - 1, to_col + 1)) {
      make_move(from_row - 1, from_col + 1, to_row - 1, to_col + 1);
    } else {
      printf("Invalid move!\n");
    }

    print_board();
  }

  return 0;
}