//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

char board[9] = {'1', '2', '3', '4', '5', '6', '7', '8', '9'};

int checkWin() {
  for (int i = 0; i < 3; i++) {
    if (board[i] == board[i + 3] && board[i] == board[i + 6]) {
      return 1;
    }
    if (board[i] == board[i + 1] && board[i] == board[i + 2]) {
      return 1;
    }
  }
  for (int i = 0; i < 3; i++) {
    if (board[i] == board[i + 4] && board[i] == board[i + 8]) {
      return 1;
    }
  }
  if (board[0] == board[4] && board[0] == board[8]) {
    return 1;
  }
  if (board[2] == board[4] && board[2] == board[6]) {
    return 1;
  }
  return 0;
}

int checkDraw() {
  for (int i = 0; i < 9; i++) {
    if (board[i] != 'X' && board[i] != 'O') {
      return 0;
    }
  }
  return 1;
}

int minimax(int depth, int maximizingPlayer) {
  if (checkWin() == 1) {
    return maximizingPlayer ? -10 : 10;
  }
  if (checkDraw() == 1) {
    return 0;
  }
  int bestScore = maximizingPlayer ? -1000 : 1000;
  for (int i = 0; i < 9; i++) {
    if (board[i] != 'X' && board[i] != 'O') {
      board[i] = maximizingPlayer ? 'X' : 'O';
      int score = minimax(depth + 1, !maximizingPlayer);
      board[i] = i + 1 + '0';
      if (maximizingPlayer) {
        bestScore = fmax(bestScore, score);
      } else {
        bestScore = fmin(bestScore, score);
      }
    }
  }
  return bestScore;
}

int main() {
  int gameOver = 0;
  while (!gameOver) {
    printf("\nCurrent board:\n");
    for (int i = 0; i < 9; i++) {
      printf(" %c ", board[i]);
      if (i % 3 == 2) {
        printf("\n");
      }
    }
    printf("\n");

    int move;
    if (!gameOver) {
      printf("Enter your move (1-9): ");
      scanf("%d", &move);
      move--;
      if (board[move] != 'X' && board[move] != 'O') {
        board[move] = 'X';
        gameOver = checkWin();
      } else {
        printf("Invalid move\n");
      }
    }

    if (!gameOver) {
      int bestMove = -1;
      int bestScore = -1000;
      for (int i = 0; i < 9; i++) {
        if (board[i] != 'X' && board[i] != 'O') {
          board[i] = 'O';
          int score = minimax(0, 0);
          board[i] = i + 1 + '0';
          if (score > bestScore) {
            bestScore = score;
            bestMove = i;
          }
        }
      }
      board[bestMove] = 'O';
      gameOver = checkWin();
    }
  }

  if (gameOver == 1) {
    printf("You lose!\n");
  } else {
    printf("Draw!\n");
  }

  return 0;
}