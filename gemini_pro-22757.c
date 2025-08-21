//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// The board is represented as a 3x3 array of characters.
char board[3][3];

// The player's symbol is 'X' and the computer's symbol is 'O'.
char playerSymbol = 'X';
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
      printf("%c |", board[i][j]);
    }
    printf("\n");
  }
  printf("\n");
}

// Function to check if the game is over.
int isGameOver() {
  // Check if there is a winner.
  for (int i = 0; i < 3; i++) {
    if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != ' ') {
      return 1;
    }
    if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != ' ') {
      return 1;
    }
  }

  // Check if there is a tie.
  int count = 0;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (board[i][j] != ' ') {
        count++;
      }
    }
  }

  if (count == 9) {
    return 2;
  }

  // The game is not over yet.
  return 0;
}

// Function to get the player's move.
void getPlayerMove() {
  int row, column;

  do {
    printf("Enter the row and column of your move (1-3): ");
    scanf("%d %d", &row, &column);
  } while (row < 1 || row > 3 || column < 1 || column > 3 || board[row - 1][column - 1] != ' ');

  board[row - 1][column - 1] = playerSymbol;
}

// Function to get the computer's move.
void getComputerMove() {
  // First, check if the computer can win in one move.
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (board[i][j] == ' ') {
        board[i][j] = computerSymbol;
        if (isGameOver() == 1) {
          return;
        }
        board[i][j] = ' ';
      }
    }
  }

  // Next, check if the player can win in one move.
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (board[i][j] == ' ') {
        board[i][j] = playerSymbol;
        if (isGameOver() == 1) {
          board[i][j] = computerSymbol;
          return;
        }
        board[i][j] = ' ';
      }
    }
  }

  // If neither the computer nor the player can win in one move, then the computer will choose a random empty square.
  srand(time(NULL));
  int row, column;
  do {
    row = rand() % 3;
    column = rand() % 3;
  } while (board[row][column] != ' ');

  board[row][column] = computerSymbol;
}

// Function to play the game.
void playGame() {
  initializeBoard();

  int gameOver = 0;
  while (!gameOver) {
    printBoard();

    getPlayerMove();
    gameOver = isGameOver();
    if (gameOver) {
      break;
    }

    getComputerMove();
    gameOver = isGameOver();
  }

  printBoard();

  if (gameOver == 1) {
    if (board[0][0] == playerSymbol && board[0][1] == playerSymbol && board[0][2] == playerSymbol) {
      printf("You win!\n");
    } else if (board[1][0] == playerSymbol && board[1][1] == playerSymbol && board[1][2] == playerSymbol) {
      printf("You win!\n");
    } else if (board[2][0] == playerSymbol && board[2][1] == playerSymbol && board[2][2] == playerSymbol) {
      printf("You win!\n");
    } else if (board[0][0] == playerSymbol && board[1][0] == playerSymbol && board[2][0] == playerSymbol) {
      printf("You win!\n");
    } else if (board[0][1] == playerSymbol && board[1][1] == playerSymbol && board[2][1] == playerSymbol) {
      printf("You win!\n");
    } else if (board[0][2] == playerSymbol && board[1][2] == playerSymbol && board[2][2] == playerSymbol) {
      printf("You win!\n");
    } else if (board[0][0] == playerSymbol && board[1][1] == playerSymbol && board[2][2] == playerSymbol) {
      printf("You win!\n");
    } else if (board[0][2] == playerSymbol && board[1][1] == playerSymbol && board[2][0] == playerSymbol) {
      printf("You win!\n");
    } else if (board[0][0] == computerSymbol && board[0][1] == computerSymbol && board[0][2] == computerSymbol) {
      printf("You lose!\n");
    } else if (board[1][0] == computerSymbol && board[1][1] == computerSymbol && board[1][2] == computerSymbol) {
      printf("You lose!\n");
    } else if (board[2][0] == computerSymbol && board[2][1] == computerSymbol && board[2][2] == computerSymbol) {
      printf("You lose!\n");
    } else if (board[0][0] == computerSymbol && board[1][0] == computerSymbol && board[2][0] == computerSymbol) {
      printf("You lose!\n");
    } else if (board[0][1] == computerSymbol && board[1][1] == computerSymbol && board[2][1] == computerSymbol) {
      printf("You lose!\n");
    } else if (board[0][2] == computerSymbol && board[1][2] == computerSymbol && board[2][2] == computerSymbol) {
      printf("You lose!\n");
    } else if (board[0][0] == computerSymbol && board[1][1] == computerSymbol && board[2][2] == computerSymbol) {
      printf("You lose!\n");
    } else if (board[0][2] == computerSymbol && board[1][1] == computerSymbol && board[2][0] == computerSymbol) {
      printf("You lose!\n");
    } else {
      printf("Tie!\n");
    }
  }
}

// Main function.
int main() {
  playGame();

  return 0;
}