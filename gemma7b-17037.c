//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3

typedef struct Cell {
  int x;
  int y;
  char state;
} Cell;

Cell board[BOARD_SIZE][BOARD_SIZE];

void initializeBoard() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j].x = i;
      board[i][j].y = j;
      board[i][j].state = ' ';
    }
  }
}

int isBoardFull() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j].state == ' ') {
        return 0;
      }
    }
  }
  return 1;
}

int getRandMove() {
  srand(time(NULL));
  int move = rand() % (BOARD_SIZE * BOARD_SIZE);
  int x = move / BOARD_SIZE;
  int y = move % BOARD_SIZE;
  return x * BOARD_SIZE + y;
}

int main() {
  initializeBoard();

  // Game loop
  while (!isBoardFull()) {
    int move = getRandMove();
    board[move / BOARD_SIZE][move % BOARD_SIZE].state = 'X';
  }

  // Game over
  printf("Game over!\n");

  return 0;
}