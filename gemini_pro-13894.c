//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define WHITE 1
#define BLACK 2
#define EMPTY 0

typedef struct {
  int row;
  int col;
} Position;

typedef struct {
  int color;
  Position pos;
} Piece;

typedef struct {
  Piece board[BOARD_SIZE][BOARD_SIZE];
  int turn;
} Board;

void initBoard(Board *board) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board->board[i][j].color = EMPTY;
    }
  }

  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (i % 2 == 0) {
        board->board[i][j].color = BLACK;
      } else {
        board->board[i][j].color = WHITE;
      }
    }
  }
}

void printBoard(Board *board) {
  printf("  ");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
  }
  printf("\n");

  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
    for (int j = 0; j < BOARD_SIZE; j++) {
      switch (board->board[i][j].color) {
        case WHITE:
          printf("W ");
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

int isValidMove(Board *board, Position start, Position end) {
  if (start.row < 0 || start.row >= BOARD_SIZE || start.col < 0 || start.col >= BOARD_SIZE) {
    return 0;
  }

  if (end.row < 0 || end.row >= BOARD_SIZE || end.col < 0 || end.col >= BOARD_SIZE) {
    return 0;
  }

  if (board->board[start.row][start.col].color == EMPTY) {
    return 0;
  }

  if (board->board[start.row][start.col].color == board->turn) {
    return 0;
  }

  if (abs(start.row - end.row) != abs(start.col - end.col)) {
    return 0;
  }

  if (abs(start.row - end.row) != 1 && abs(start.row - end.row) != 2) {
    return 0;
  }

  if (board->board[end.row][end.col].color != EMPTY) {
    return 0;
  }

  return 1;
}

void makeMove(Board *board, Position start, Position end) {
  board->board[end.row][end.col] = board->board[start.row][start.col];
  board->board[start.row][start.col].color = EMPTY;

  if (abs(start.row - end.row) == 2) {
    int middleRow = (start.row + end.row) / 2;
    int middleCol = (start.col + end.col) / 2;
    board->board[middleRow][middleCol].color = EMPTY;
  }

  board->turn = 3 - board->turn;
}

int isGameOver(Board *board) {
  int whiteCount = 0;
  int blackCount = 0;

  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board->board[i][j].color == WHITE) {
        whiteCount++;
      } else if (board->board[i][j].color == BLACK) {
        blackCount++;
      }
    }
  }

  if (whiteCount == 0 || blackCount == 0) {
    return 1;
  }

  return 0;
}

int main() {
  Board board;
  initBoard(&board);

  while (!isGameOver(&board)) {
    printBoard(&board);

    printf("Player %d's turn:\n", board.turn);

    Position start, end;
    printf("Enter start position (row, col): ");
    scanf("%d %d", &start.row, &start.col);

    printf("Enter end position (row, col): ");
    scanf("%d %d", &end.row, &end.col);

    if (isValidMove(&board, start, end)) {
      makeMove(&board, start, end);
    } else {
      printf("Invalid move!\n");
    }
  }

  printBoard(&board);

  if (board.turn == WHITE) {
    printf("Black wins!\n");
  } else {
    printf("White wins!\n");
  }

  return 0;
}