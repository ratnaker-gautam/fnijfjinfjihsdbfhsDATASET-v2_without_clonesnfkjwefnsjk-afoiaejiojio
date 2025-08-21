//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3

typedef enum CellState { EMPTY, PLAYER_X, PLAYER_O } CellState;

CellState board[BOARD_SIZE][BOARD_SIZE];

void initializeBoard() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = EMPTY;
    }
  }
}

void placeMark(int x, int y, CellState state) {
  board[x][y] = state;
}

CellState getWinner() {
  // Check rows
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[0][i] == board[1][i] && board[0][i] == board[2][i] && board[0][i] != EMPTY) {
      return board[0][i];
    }
  }

  // Check columns
  for (int j = 0; j < BOARD_SIZE; j++) {
    if (board[j][0] == board[j][1] && board[j][0] == board[j][2] && board[j][0] != EMPTY) {
      return board[j][0];
    }
  }

  // Check diagonals
  if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0] != EMPTY) {
    return board[0][0];
  }

  // If all cells are filled and no winner, it's a draw
  return EMPTY;
}

int main() {
  initializeBoard();

  // Game loop
  while (!getWinner() && board[1][1] != EMPTY) {
    // Get the player's move
    int x, y;
    printf("Enter your move (x, y): ");
    scanf("%d %d", &x, &y);

    // Place the mark
    placeMark(x, y, PLAYER_X);
  }

  // Check if there was a winner or a draw
  if (getWinner() == PLAYER_X) {
    printf("You won!");
  } else if (getWinner() == PLAYER_O) {
    printf("Computer won!");
  } else {
    printf("It's a draw!");
  }

  return 0;
}