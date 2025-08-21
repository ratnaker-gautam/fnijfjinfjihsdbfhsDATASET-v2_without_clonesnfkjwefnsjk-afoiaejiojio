//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: Ada Lovelace
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define BOARD_SIZE 3

// Define the board structure
typedef struct Board {
  int board[BOARD_SIZE][BOARD_SIZE];
  int turn;
  int winner;
} Board;

// Function to initialize the board
void initBoard(Board *board) {
  board->board[0][0] = board->board[0][1] = board->board[0][2] = 0;
  board->board[1][0] = board->board[1][1] = board->board[1][2] = 0;
  board->board[2][0] = board->board[2][1] = board->board[2][2] = 0;
  board->turn = 0;
  board->winner = 0;
}

// Function to place a mark on the board
void placeMark(Board *board, int row, int col) {
  if (board->board[row][col] != 0) {
    return;
  }
  board->board[row][col] = board->turn;
  board->turn++;
}

// Function to check if the player has won
int checkWin(Board *board, int player) {
  // Check rows
  for (int r = 0; r < BOARD_SIZE; r++) {
    if (board->board[r][0] == player && board->board[r][1] == player && board->board[r][2] == player) {
      return 1;
    }
  }

  // Check columns
  for (int c = 0; c < BOARD_SIZE; c++) {
    if (board->board[0][c] == player && board->board[1][c] == player && board->board[2][c] == player) {
      return 1;
    }
  }

  // Check diagonals
  if (board->board[0][0] == player && board->board[1][1] == player && board->board[2][2] == player) {
    return 1;
  }
  if (board->board[0][2] == player && board->board[1][1] == player && board->board[2][0] == player) {
    return 1;
  }

  return 0;
}

// Main game loop
int main() {
  Board board;
  initBoard(&board);

  // Play until someone wins or it's a draw
  while (!checkWin(&board, board.turn) && board.turn < BOARD_SIZE * BOARD_SIZE) {
    // Get the player's move
    int row, col;
    printf("Enter your move (row, column): ");
    scanf("%d, %d", &row, &col);

    // Place the mark on the board
    placeMark(&board, row, col);
  }

  // Check if the player has won or it's a draw
  if (checkWin(&board, board.turn) == 1) {
    printf("You won!");
  } else if (board.turn == BOARD_SIZE * BOARD_SIZE) {
    printf("It's a draw!");
  } else {
    printf("The game was interrupted!");
  }

  return 0;
}