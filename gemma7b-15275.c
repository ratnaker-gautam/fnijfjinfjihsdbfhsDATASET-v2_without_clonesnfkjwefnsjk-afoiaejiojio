//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3

char board[BOARD_SIZE][BOARD_SIZE] = {{' ', ' ', ' '}, {' ', ' ', ' '}, {' ', ' ', ' '}};

void drawBoard() {
  for (int r = 0; r < BOARD_SIZE; r++) {
    for (int c = 0; c < BOARD_SIZE; c++) {
      printf("%c ", board[r][c]);
    }
    printf("\n");
  }
}

void placeMove(char player, int row, int col) {
  if (board[row][col] != ' ') {
    return;
  }
  board[row][col] = player;
}

int checkWin(char player) {
  // Check rows
  for (int r = 0; r < BOARD_SIZE; r++) {
    if (board[r][0] == board[r][1] && board[r][0] == board[r][2] && board[r][0] == player) {
      return 1;
    }
  }

  // Check columns
  for (int c = 0; c < BOARD_SIZE; c++) {
    if (board[0][c] == board[1][c] && board[0][c] == board[2][c] && board[0][c] == player) {
      return 1;
    }
  }

  // Check diagonals
  if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0] == player) {
    return 1;
  }

  // If all cells are filled and there is no winner, it's a draw
  return 0;
}

int main() {
  char currentPlayer = 'X';
  char winner = ' ';

  // Seed the random number generator
  srand(time(NULL));

  // Play until there is a winner or a draw
  while (winner == ' ' && !checkWin(currentPlayer)) {
    // Get the move of the current player
    int row = rand() % BOARD_SIZE;
    int col = rand() % BOARD_SIZE;

    // Place the move
    placeMove(currentPlayer, row, col);

    // Draw the board
    drawBoard();

    // Switch to the next player
    currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
  }

  // Draw the board one last time
  drawBoard();

  // Announce the winner or draw
  if (winner != ' ') {
    printf("Winner: %c\n", winner);
  } else {
    printf("It's a draw!\n");
  }

  return 0;
}