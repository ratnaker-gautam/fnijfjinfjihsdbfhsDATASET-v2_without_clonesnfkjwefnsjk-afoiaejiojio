//Gemma-7B DATASET v1.0 Category: Checkers Game ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define MAX_BOARD_SIZE 64

typedef struct Board {
  int board[MAX_BOARD_SIZE];
  int turn;
  int winner;
} Board;

void initializeBoard(Board *board) {
  board->board[0] = 0;
  board->board[1] = 1;
  board->board[2] = 1;
  board->board[3] = 0;
  board->board[4] = 0;
  board->board[5] = 1;
  board->board[6] = 1;
  board->board[7] = 0;
  board->board[8] = 0;
  board->board[9] = 1;
  board->board[10] = 1;
  board->board[MAX_BOARD_SIZE - 1] = 0;

  board->turn = 0;
  board->winner = -1;
}

void makeMove(Board *board, int move) {
  if (board->board[move] != 0 && board->board[move] != -1) {
    return;
  }

  board->board[move] = board->turn;

  switch (board->turn) {
    case 0:
      board->board[move] = -1;
      break;
    case 1:
      board->board[move] = 0;
      break;
  }

  board->turn = (board->turn + 1) % 2;
}

int checkWin(Board *board) {
  // Check rows
  for (int i = 0; i < MAX_BOARD_SIZE - 7; i++) {
    if (board->board[i] == board->board[i + 1] && board->board[i] == board->board[i + 2] && board->board[i] == board->board[i + 3] && board->board[i] != -1) {
      return board->board[i];
    }
  }

  // Check columns
  for (int i = 0; i < MAX_BOARD_SIZE - 7; i++) {
    if (board->board[i] == board->board[i + 8] && board->board[i] == board->board[i + 16] && board->board[i] == board->board[i + 24] && board->board[i] != -1) {
      return board->board[i];
    }
  }

  // Check diagonals
  for (int i = 0; i < MAX_BOARD_SIZE - 7; i++) {
    if (board->board[i] == board->board[i + 9] && board->board[i] == board->board[i + 18] && board->board[i] == board->board[i + 27] && board->board[i] != -1) {
      return board->board[i];
    }
  }

  return -1;
}

int main() {
  Board board;
  initializeBoard(&board);

  makeMove(&board, 1);
  makeMove(&board, 3);
  makeMove(&board, 5);
  makeMove(&board, 7);
  makeMove(&board, 9);
  makeMove(&board, 11);

  int winner = checkWin(&board);

  if (winner != -1) {
    printf("Winner: Player %d\n", winner);
  } else {
    printf("Draw\n");
  }

  return 0;
}