//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 10

int board[N][N];
int player = 1;

void print_board() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (board[i][j] == 0) {
        printf(" ");
      } else if (board[i][j] == 1) {
        printf("X");
      } else if (board[i][j] == 2) {
        printf("O");
      }
    }
    printf("\n");
  }
}

bool check_win() {
  // check rows
  for (int i = 0; i < N; i++) {
    if (board[i][0] != 0 && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
      return true;
    }
  }

  // check columns
  for (int j = 0; j < N; j++) {
    if (board[0][j] != 0 && board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
      return true;
    }
  }

  // check diagonals
  if (board[0][0] != 0 && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
    return true;
  }

  if (board[0][2] != 0 && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
    return true;
  }

  return false;
}

bool is_draw() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (board[i][j] == 0) {
        return false;
      }
    }
  }

  return true;
}

int main() {
  // initialize the board
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      board[i][j] = 0;
    }
  }

  // print the board
  print_board();

  // game loop
  while (!check_win() && !is_draw()) {
    // get player input
    int x, y;
    printf("Player %d, enter your move (row, column): ", player);
    scanf("%d %d", &x, &y);

    // check if the move is valid
    if (x < 0 || x >= N || y < 0 || y >= N || board[x][y] != 0) {
      printf("Invalid move. Please try again.\n");
      continue;
    }

    // place the move on the board
    board[x][y] = player;

    // print the board
    print_board();

    // switch players
    player = 3 - player;
  }

  // check if there is a winner
  if (check_win()) {
    printf("Player %d wins!\n", player);
  } else {
    printf("Draw!\n");
  }

  return 0;
}