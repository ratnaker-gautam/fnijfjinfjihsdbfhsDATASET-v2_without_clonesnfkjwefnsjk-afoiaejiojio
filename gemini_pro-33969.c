//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 3
#define COMPUTER 'X'
#define HUMAN 'O'
#define EMPTY ' '

int main() {
  char board[BOARD_SIZE][BOARD_SIZE];
  int turn = 0;
  int winner = 0;
  int row, col;

  // Initialize the board
  for (row = 0; row < BOARD_SIZE; row++) {
    for (col = 0; col < BOARD_SIZE; col++) {
      board[row][col] = EMPTY;
    }
  }

  // Game loop
  while (winner == 0) {
    // Get the human's move
    printf("Your turn (row, column): ");
    scanf("%d %d", &row, &col);

    // Check if the move is valid
    if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE || board[row][col] != EMPTY) {
      printf("Invalid move. Try again.\n");
      continue;
    }

    // Place the human's move on the board
    board[row][col] = HUMAN;

    // Check if the human has won
    winner = check_winner(board);

    // If the human has not won, get the computer's move
    if (winner == 0) {
      computer_move(board);
    }

    // Check if the computer has won
    winner = check_winner(board);
  }

  // Print the board
  for (row = 0; row < BOARD_SIZE; row++) {
    for (col = 0; col < BOARD_SIZE; col++) {
      printf("%c ", board[row][col]);
    }
    printf("\n");
  }

  // Print the winner
  if (winner == COMPUTER) {
    printf("Computer wins!\n");
  } else if (winner == HUMAN) {
    printf("Human wins!\n");
  } else {
    printf("Tie!\n");
  }

  return 0;
}

// Function to check if there is a winner
int check_winner(char board[BOARD_SIZE][BOARD_SIZE]) {
  int row, col;

  // Check for a winner in each row
  for (row = 0; row < BOARD_SIZE; row++) {
    if (board[row][0] != EMPTY && board[row][0] == board[row][1] && board[row][1] == board[row][2]) {
      return board[row][0];
    }
  }

  // Check for a winner in each column
  for (col = 0; col < BOARD_SIZE; col++) {
    if (board[0][col] != EMPTY && board[0][col] == board[1][col] && board[1][col] == board[2][col]) {
      return board[0][col];
    }
  }

  // Check for a winner in each diagonal
  if (board[0][0] != EMPTY && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
    return board[0][0];
  }
  if (board[0][2] != EMPTY && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
    return board[0][2];
  }

  // No winner yet
  return 0;
}

// Function to get the computer's move
void computer_move(char board[BOARD_SIZE][BOARD_SIZE]) {
  int row, col;

  // Try to win
  for (row = 0; row < BOARD_SIZE; row++) {
    for (col = 0; col < BOARD_SIZE; col++) {
      if (board[row][col] == EMPTY) {
        board[row][col] = COMPUTER;
        if (check_winner(board) == COMPUTER) {
          return;
        }
        board[row][col] = EMPTY;
      }
    }
  }

  // Try to block the human
  for (row = 0; row < BOARD_SIZE; row++) {
    for (col = 0; col < BOARD_SIZE; col++) {
      if (board[row][col] == EMPTY) {
        board[row][col] = HUMAN;
        if (check_winner(board) == HUMAN) {
          board[row][col] = COMPUTER;
          return;
        }
        board[row][col] = EMPTY;
      }
    }
  }

  // Place the computer's move in an empty corner
  for (row = 0; row < BOARD_SIZE; row += 2) {
    for (col = 0; col < BOARD_SIZE; col += 2) {
      if (board[row][col] == EMPTY) {
        board[row][col] = COMPUTER;
        return;
      }
    }
  }

  // Place the computer's move in an empty side
  for (row = 1; row < BOARD_SIZE - 1; row++) {
    for (col = 1; col < BOARD_SIZE - 1; col++) {
      if (board[row][col] == EMPTY) {
        board[row][col] = COMPUTER;
        return;
      }
    }
  }
}