//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// The board is represented as a 2D array of characters.
char board[3][3];

// The player's symbol is 'X'.
char playerSymbol = 'X';

// The computer's symbol is 'O'.
char computerSymbol = 'O';

// Function to initialize the board.
void initializeBoard() {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      board[i][j] = ' ';
    }
  }
}

// Function to print the board.
void printBoard() {
  printf("\n");
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
  printf("\n");
}

// Function to check if the game is over.
bool isGameOver() {
  // Check if there is a winner.
  for (int i = 0; i < 3; i++) {
    if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
      return true;
    }
    if (board[0][i] != ' ' && board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
      return true;
    }
  }
  if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
    return true;
  }
  if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
    return true;
  }

  // Check if there is a tie.
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (board[i][j] == ' ') {
        return false;
      }
    }
  }

  return true;
}

// Function to get the player's move.
int getPlayerMove() {
  int move;
  printf("Enter your move (1-9): ");
  scanf("%d", &move);
  return move;
}

// Function to get the computer's move.
int getComputerMove() {
  // Check if the computer can win in one move.
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (board[i][j] == ' ') {
        board[i][j] = computerSymbol;
        if (isGameOver()) {
          board[i][j] = ' ';
          return i * 3 + j + 1;
        }
        board[i][j] = ' ';
      }
    }
  }

  // Check if the player can win in one move.
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (board[i][j] == ' ') {
        board[i][j] = playerSymbol;
        if (isGameOver()) {
          board[i][j] = ' ';
          return i * 3 + j + 1;
        }
        board[i][j] = ' ';
      }
    }
  }

  // Check if the center is empty.
  if (board[1][1] == ' ') {
    return 5;
  }

  // Check if the corners are empty.
  for (int i = 0; i < 3; i += 2) {
    for (int j = 0; j < 3; j += 2) {
      if (board[i][j] == ' ') {
        return i * 3 + j + 1;
      }
    }
  }

  // Check if the sides are empty.
  for (int i = 0; i < 3; i++) {
    for (int j = 1; j < 3; j++) {
      if (board[i][j] == ' ') {
        return i * 3 + j + 1;
      }
    }
  }

  return -1;
}

// Function to play the game.
void playGame() {
  initializeBoard();
  printBoard();

  while (!isGameOver()) {
    int move = getPlayerMove();
    if (move < 1 || move > 9 || board[(move - 1) / 3][(move - 1) % 3] != ' ') {
      printf("Invalid move. Please try again.\n");
      continue;
    }
    board[(move - 1) / 3][(move - 1) % 3] = playerSymbol;
    printBoard();

    if (isGameOver()) {
      break;
    }

    move = getComputerMove();
    board[(move - 1) / 3][(move - 1) % 3] = computerSymbol;
    printBoard();
  }

  if (isGameOver()) {
    if (board[0][0] != ' ' && board[0][0] == board[0][1] && board[0][1] == board[0][2]) {
      printf("Player wins!\n");
    } else if (board[0][0] != ' ' && board[0][0] == board[1][0] && board[1][0] == board[2][0]) {
      printf("Player wins!\n");
    } else if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
      printf("Player wins!\n");
    } else if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
      printf("Player wins!\n");
    } else if (board[1][0] != ' ' && board[1][0] == board[1][1] && board[1][1] == board[1][2]) {
      printf("Player wins!\n");
    } else if (board[2][0] != ' ' && board[2][0] == board[2][1] && board[2][1] == board[2][2]) {
      printf("Player wins!\n");
    } else if (board[0][1] != ' ' && board[0][1] == board[1][1] && board[1][1] == board[2][1]) {
      printf("Player wins!\n");
    } else if (board[0][2] != ' ' && board[0][2] == board[1][2] && board[1][2] == board[2][2]) {
      printf("Player wins!\n");
    } else {
      printf("Tie!\n");
    }
  }
}

// The main function.
int main() {
  playGame();
  return 0;
}