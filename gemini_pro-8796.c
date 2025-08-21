//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 8

int board[SIZE][SIZE];

void initBoard() {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      board[i][j] = 0;
    }
  }
}

void printBoard() {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }
}

int checkWin() {
  // Check rows
  for (int i = 0; i < SIZE; i++) {
    int sum = 0;
    for (int j = 0; j < SIZE; j++) {
      sum += board[i][j];
    }
    if (sum == SIZE) {
      return 1;
    }
  }

  // Check columns
  for (int j = 0; j < SIZE; j++) {
    int sum = 0;
    for (int i = 0; i < SIZE; i++) {
      sum += board[i][j];
    }
    if (sum == SIZE) {
      return 1;
    }
  }

  // Check diagonals
  int sum = 0;
  for (int i = 0; i < SIZE; i++) {
    sum += board[i][i];
  }
  if (sum == SIZE) {
    return 1;
  }

  sum = 0;
  for (int i = 0; i < SIZE; i++) {
    sum += board[i][SIZE - 1 - i];
  }
  if (sum == SIZE) {
    return 1;
  }

  return 0;
}

int main() {
  srand(time(NULL));

  initBoard();

  int turn = 0;
  int x, y;

  while (!checkWin()) {
    if (turn % 2 == 0) {
      printf("Player 1's turn (X): ");
    } else {
      printf("Player 2's turn (O): ");
    }

    scanf("%d %d", &x, &y);

    if (board[x][y] == 0) {
      if (turn % 2 == 0) {
        board[x][y] = 1;
      } else {
        board[x][y] = -1;
      }
      turn++;
    } else {
      printf("Invalid move. Try again.\n");
    }

    printBoard();
  }

  if (turn % 2 == 0) {
    printf("Player 1 wins!\n");
  } else {
    printf("Player 2 wins!\n");
  }

  return 0;
}