//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: brave
#include <stdlib.h>
#include <time.h>
#include <stdio.h>

#define MAX_BOARD_SIZE 3

typedef struct GameBoard {
  int board[MAX_BOARD_SIZE][MAX_BOARD_SIZE];
  int currentPlayer;
  int winner;
} GameBoard;

void initializeGameBoard(GameBoard *board) {
  board->currentPlayer = 1;
  board->winner = 0;
  for (int r = 0; r < MAX_BOARD_SIZE; r++) {
    for (int c = 0; c < MAX_BOARD_SIZE; c++) {
      board->board[r][c] = 0;
    }
  }
}

int isBoardFull(GameBoard *board) {
  for (int r = 0; r < MAX_BOARD_SIZE; r++) {
    for (int c = 0; c < MAX_BOARD_SIZE; c++) {
      if (board->board[r][c] == 0) {
        return 0;
      }
    }
  }
  return 1;
}

int getBestMove(GameBoard *board) {
  int bestMove = -1;
  int maxScore = -1;
  for (int r = 0; r < MAX_BOARD_SIZE; r++) {
    for (int c = 0; c < MAX_BOARD_SIZE; c++) {
      if (board->board[r][c] == 0) {
        board->board[r][c] = board->currentPlayer;
        int score = evaluateBoard(board);
        if (score > maxScore) {
          maxScore = score;
          bestMove = board->board[r][c];
        }
        board->board[r][c] = 0;
      }
    }
  }
  return bestMove;
}

int evaluateBoard(GameBoard *board) {
  // Check rows
  for (int r = 0; r < MAX_BOARD_SIZE; r++) {
    if (board->board[r][0] == board->board[r][1] && board->board[r][0] == board->board[r][2] && board->board[r][0] != 0) {
      return board->board[r][0];
    }
  }

  // Check columns
  for (int c = 0; c < MAX_BOARD_SIZE; c++) {
    if (board->board[0][c] == board->board[1][c] && board->board[0][c] == board->board[2][c] && board->board[0][c] != 0) {
      return board->board[0][c];
    }
  }

  // Check diagonals
  if (board->board[0][0] == board->board[1][1] && board->board[0][0] == board->board[2][2] && board->board[0][0] != 0) {
    return board->board[0][0];
  }

  // If all else fails, it's a draw
  return 0;
}

int main() {
  GameBoard board;
  initializeGameBoard(&board);

  while (!isBoardFull(&board) && board.winner == 0) {
    int move = getBestMove(&board);
    board.board[move / MAX_BOARD_SIZE][move % MAX_BOARD_SIZE] = board.currentPlayer;
    board.currentPlayer = (board.currentPlayer == 1) ? 2 : 1;
  }

  if (board.winner != 0) {
    printf("Winner: Player %d\n", board.winner);
  } else {
    printf("It's a draw\n");
  }

  return 0;
}