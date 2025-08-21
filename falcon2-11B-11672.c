//Falcon2-11B DATASET v1.0 Category: Checkers Game ; Style: protected
#include <stdio.h>
#include <stdlib.h>

// Board struct to represent the game board
typedef struct board_t {
  int board[8][8];
} board_t;

// Function to handle user input and validate moves
int validateMove(int row, int col, int color, board_t* board) {
  // Check if the move is valid
  if (board->board[row][col] == 0 && board->board[row][col]!= -1) {
    board->board[row][col] = color;
    return 1;
  }
  return 0;
}

// Function to update the board state after a move
void updateBoard(int row, int col, int color, board_t* board) {
  board->board[row][col] = color;
}

// Function to check for a winning move
int isWinner(int row, int col, int color, board_t* board) {
  // Check for a winning move in the current direction
  if (board->board[row][col] == color &&
      (board->board[row + 1][col] == color ||
      board->board[row - 1][col] == color ||
      board->board[row][col + 1] == color ||
      board->board[row][col - 1] == color)) {
    return 1;
  }
  return 0;
}

// Function to determine the winner of the game
int determineWinner(board_t* board) {
  // Check for a winner
  int color = -1;
  int row = -1, col = -1;

  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      if (board->board[i][j]!= 0) {
        color = board->board[i][j];
        row = i;
        col = j;
        break;
      }
    }
    if (color!= -1) {
      break;
    }
  }

  if (color!= -1) {
    return 1;
  } else {
    return 0;
  }
}

// Main function to initialize the game, handle user input, and implement the game logic
int main() {
  board_t board;

  // Initialize the board
  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      board.board[i][j] = 0;
    }
  }

  // Game loop
  while (!determineWinner(&board)) {
    printf("\nPlayer 1's turn:\n");

    // Check for valid moves
    int row, col;
    char c;
    while (1) {
      printf("Enter row: ");
      scanf("%d", &row);

      printf("Enter column: ");
      scanf("%d", &col);

      c = 'a' + (row - 1);

      if (validateMove(row, col, c - 'a', &board)) {
        updateBoard(row, col, c - 'a', &board);
        break;
      } else {
        printf("Invalid move, try again.\n");
      }
    }

    printf("Player 2's turn:\n");

    // Check for valid moves
    while (1) {
      printf("Enter row: ");
      scanf("%d", &row);

      printf("Enter column: ");
      scanf("%d", &col);

      c = 'a' + (row - 1);

      if (validateMove(row, col, c - 'a', &board)) {
        updateBoard(row, col, c - 'a', &board);
        break;
      } else {
        printf("Invalid move, try again.\n");
      }
    }

    printf("\n");

    // Check for a winner
    if (determineWinner(&board)) {
      printf("Player %c wins!\n", 'a' + board.board[row][col]);
      break;
    }
  }

  return 0;
}