//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ROWS 5
#define COLS 5

typedef struct {
  bool marked;
  int value;
} Cell;

typedef struct {
  Cell cells[ROWS][COLS];
} Board;

Board create_board() {
  Board board;
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      board.cells[i][j].marked = false;
      board.cells[i][j].value = rand() % 100;
    }
  }
  return board;
}

void print_board(Board board) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%2d ", board.cells[i][j].value);
    }
    printf("\n");
  }
}

bool check_row(Board board, int row) {
  for (int i = 0; i < COLS; i++) {
    if (!board.cells[row][i].marked) {
      return false;
    }
  }
  return true;
}

bool check_col(Board board, int col) {
  for (int i = 0; i < ROWS; i++) {
    if (!board.cells[i][col].marked) {
      return false;
    }
  }
  return true;
}

bool check_diagonal(Board board) {
  for (int i = 0; i < ROWS; i++) {
    if (!board.cells[i][i].marked) {
      return false;
    }
  }
  return true;
}

bool check_reverse_diagonal(Board board) {
  for (int i = 0; i < ROWS; i++) {
    if (!board.cells[i][ROWS - i - 1].marked) {
      return false;
    }
  }
  return true;
}

bool check_win(Board board) {
  for (int i = 0; i < ROWS; i++) {
    if (check_row(board, i)) {
      return true;
    }
    if (check_col(board, i)) {
      return true;
    }
  }
  if (check_diagonal(board)) {
    return true;
  }
  if (check_reverse_diagonal(board)) {
    return true;
  }
  return false;
}

int main() {
  Board board = create_board();
  print_board(board);

  int drawn_numbers[100];
  for (int i = 0; i < 100; i++) {
    drawn_numbers[i] = rand() % 100;
  }

  int winning_number = -1;
  for (int i = 0; i < 100; i++) {
    for (int j = 0; j < ROWS; j++) {
      for (int k = 0; k < COLS; k++) {
        if (board.cells[j][k].value == drawn_numbers[i]) {
          board.cells[j][k].marked = true;
          if (check_win(board)) {
            winning_number = drawn_numbers[i];
            goto end;
          }
        }
      }
    }
  }

end:
  if (winning_number == -1) {
    printf("No winner");
  } else {
    printf("Winning number: %d", winning_number);
  }

  return 0;
}