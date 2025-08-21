//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define PLAYER_X 'X'
#define PLAYER_O 'O'

typedef struct GameBoard {
  char board[BOARD_SIZE][BOARD_SIZE];
  char currentPlayer;
  int gameStatus;
} GameBoard;

void initializeGameBoard(GameBoard *board) {
  board->currentPlayer = PLAYER_X;
  board->gameStatus = 0;
  for (int r = 0; r < BOARD_SIZE; r++) {
    for (int c = 0; c < BOARD_SIZE; c++) {
      board->board[r][c] = ' ';
    }
  }
}

void displayGameBoard(GameBoard *board) {
  for (int r = 0; r < BOARD_SIZE; r++) {
    for (int c = 0; c < BOARD_SIZE; c++) {
      printf("%c ", board->board[r][c]);
    }
    printf("\n");
  }
}

int isBoardFull(GameBoard *board) {
  for (int r = 0; r < BOARD_SIZE; r++) {
    for (int c = 0; c < BOARD_SIZE; c++) {
      if (board->board[r][c] == ' ') {
        return 0;
      }
    }
  }
  return 1;
}

int checkWin(GameBoard *board) {
  // Horizontal wins
  for (int r = 0; r < BOARD_SIZE; r++) {
    if (board->board[r][0] == board->board[r][1] && board->board[r][0] == board->board[r][2] && board->board[r][0] != ' ') {
      return 1;
    }
  }

  // Vertical wins
  for (int c = 0; c < BOARD_SIZE; c++) {
    if (board->board[0][c] == board->board[1][c] && board->board[0][c] == board->board[2][c] && board->board[0][c] != ' ') {
      return 1;
    }
  }

  // Diagonal wins
  if (board->board[0][0] == board->board[1][1] && board->board[0][0] == board->board[2][2] && board->board[0][0] != ' ') {
    return 1;
  }

  // Draw
  if (isBoardFull(board) == 1) {
    return 2;
  }

  return 0;
}

int main() {
  GameBoard board;
  initializeGameBoard(&board);

  // Player 1 (X) moves
  board.board[1][1] = PLAYER_X;
  board.board[0][0] = PLAYER_X;

  // Player 2 (O) moves
  board.board[0][2] = PLAYER_O;
  board.board[2][0] = PLAYER_O;

  // Check if there is a winner or draw
  int winner = checkWin(&board);

  // Display the final board
  displayGameBoard(&board);

  // Print the winner or draw message
  switch (winner) {
    case 1:
      printf("Player %c won!", board.currentPlayer);
      break;
    case 2:
      printf("It's a draw!");
      break;
    default:
      printf("Error");
  }

  return 0;
}