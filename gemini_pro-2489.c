//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define WHITE 1
#define BLACK 2
#define EMPTY 0

int board[BOARD_SIZE][BOARD_SIZE];

void initBoard() {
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

void printBoard() {
  printf("  ");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i);
  }
  printf("\n");

  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i);
    for (int j = 0; j < BOARD_SIZE; j++) {
      switch (board[i][j]) {
        case WHITE:
          printf("O ");
          break;
        case BLACK:
          printf("X ");
          break;
        case EMPTY:
          printf("  ");
          break;
      }
    }
    printf("\n");
  }
}

int isMoveValid(int x1, int y1, int x2, int y2) {
  if (x1 < 0 || x1 >= BOARD_SIZE || y1 < 0 || y1 >= BOARD_SIZE ||
      x2 < 0 || x2 >= BOARD_SIZE || y2 < 0 || y2 >= BOARD_SIZE) {
    return 0;
  }

  if (board[x1][y1] == EMPTY) {
    return 0;
  }

  if (board[x1][y1] == board[x2][y2]) {
    return 0;
  }

  if (abs(x1 - x2) != abs(y1 - y2)) {
    return 0;
  }

  if (abs(x1 - x2) == 1) {
    return 1;
  }

  if (board[x1 + (x2 - x1) / 2][y1 + (y2 - y1) / 2] != board[x1][y1]) {
    return 0;
  }

  return 1;
}

void makeMove(int x1, int y1, int x2, int y2) {
  board[x2][y2] = board[x1][y1];
  board[x1][y1] = EMPTY;

  if (abs(x1 - x2) == 2) {
    board[x1 + (x2 - x1) / 2][y1 + (y2 - y1) / 2] = EMPTY;
  }
}

int isGameOver() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == EMPTY) {
        return 0;
      }
    }
  }

  return 1;
}

int main() {
  initBoard();

  while (!isGameOver()) {
    printBoard();

    int x1, y1, x2, y2;

    printf("Enter the coordinates of the piece you want to move (x1, y1): ");
    scanf("%d %d", &x1, &y1);

    printf("Enter the coordinates of the square you want to move to (x2, y2): ");
    scanf("%d %d", &x2, &y2);

    if (isMoveValid(x1, y1, x2, y2)) {
      makeMove(x1, y1, x2, y2);
    } else {
      printf("Invalid move!\n");
    }
  }

  printBoard();

  if (board[BOARD_SIZE / 2][BOARD_SIZE / 2] == WHITE) {
    printf("White wins!\n");
  } else {
    printf("Black wins!\n");
  }

  return 0;
}