//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define MOVE_SIZE 2

typedef struct Move {
  int x;
  int y;
} Move;

Move generateMove() {
  Move move;
  move.x = rand() % BOARD_SIZE;
  move.y = rand() % BOARD_SIZE;
  return move;
}

int main() {
  char board[BOARD_SIZE][BOARD_SIZE] = {
    { ' ', ' ', ' ' },
    { ' ', ' ', ' ' },
    { ' ', ' ', ' ' }
  };

  int player = 1;
  int gameWon = 0;
  int moveMade = 0;

  while (!gameWon && moveMade < BOARD_SIZE * BOARD_SIZE) {
    Move move = generateMove();

    if (board[move.x][move.y] == ' ') {
      board[move.x][move.y] = player;
      moveMade++;

      if (checkWin(board, player) == 1) {
        gameWon = 1;
      } else if (moveMade == BOARD_SIZE * BOARD_SIZE - 1) {
        gameWon = 1;
      }
    }
  }

  return 0;
}

int checkWin(char board[BOARD_SIZE][BOARD_SIZE], int player) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[0][i] == player && board[1][i] == player && board[2][i] == player) {
      return 1;
    }
  }

  for (int j = 0; j < BOARD_SIZE; j++) {
    if (board[j][0] == player && board[j][1] == player && board[j][2] == player) {
      return 1;
    }
  }

  if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
    return 1;
  }

  return 0;
}