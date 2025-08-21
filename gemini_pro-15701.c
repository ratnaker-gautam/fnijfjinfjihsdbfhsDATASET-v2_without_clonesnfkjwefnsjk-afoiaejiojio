//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: immersive
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 3

char board[BOARD_SIZE][BOARD_SIZE];
int player = 1; // 1 = X, 2 = O

void printBoard() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

int checkWin() {
  // Check rows
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != ' ') {
      return board[i][0] == 'X' ? 1 : 2;
    }
  }

  // Check columns
  for (int j = 0; j < BOARD_SIZE; j++) {
    if (board[0][j] == board[1][j] && board[1][j] == board[2][j] && board[0][j] != ' ') {
      return board[0][j] == 'X' ? 1 : 2;
    }
  }

  // Check diagonals
  if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != ' ') {
    return board[0][0] == 'X' ? 1 : 2;
  }
  if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != ' ') {
    return board[0][2] == 'X' ? 1 : 2;
  }

  return 0; // No winner yet
}

int minimax(int depth, int maximizingPlayer) {
  int winner = checkWin();

  if (winner == 1) {
    return -10; // X wins
  } else if (winner == 2) {
    return 10; // O wins
  } else if (depth == 0) {
    return 0; // Draw
  }

  int bestScore;

  if (maximizingPlayer) {
    bestScore = -10000;

    for (int i = 0; i < BOARD_SIZE; i++) {
      for (int j = 0; j < BOARD_SIZE; j++) {
        if (board[i][j] == ' ') {
          board[i][j] = 'X';
          int score = minimax(depth - 1, 0);
          board[i][j] = ' ';
          if (score > bestScore) {
            bestScore = score;
          }
        }
      }
    }
  } else {
    bestScore = 10000;

    for (int i = 0; i < BOARD_SIZE; i++) {
      for (int j = 0; j < BOARD_SIZE; j++) {
        if (board[i][j] == ' ') {
          board[i][j] = 'O';
          int score = minimax(depth - 1, 1);
          board[i][j] = ' ';
          if (score < bestScore) {
            bestScore = score;
          }
        }
      }
    }
  }

  return bestScore;
}

void makeMove() {
  int bestScore = -10000;
  int bestMoveX = -1;
  int bestMoveY = -1;

  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        board[i][j] = player == 1 ? 'X' : 'O';
        int score = minimax(2, player == 1 ? 0 : 1);
        board[i][j] = ' ';
        if (score > bestScore) {
          bestScore = score;
          bestMoveX = i;
          bestMoveY = j;
        }
      }
    }
  }

  board[bestMoveX][bestMoveY] = player == 1 ? 'X' : 'O';
}

int main() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = ' ';
    }
  }

  while (1) {
    printBoard();

    if (player == 1) {
      makeMove();
    } else {
      int x, y;
      printf("Enter move (row, column): ");
      scanf("%d %d", &x, &y);
      board[x - 1][y - 1] = 'O';
    }

    int winner = checkWin();

    if (winner == 1) {
      printBoard();
      printf("X wins!\n");
      break;
    } else if (winner == 2) {
      printBoard();
      printf("O wins!\n");
      break;
    } else if (checkWin() == 0) {
      printBoard();
      printf("Draw!\n");
      break;
    }

    player = player == 1 ? 2 : 1;
  }

  return 0;
}