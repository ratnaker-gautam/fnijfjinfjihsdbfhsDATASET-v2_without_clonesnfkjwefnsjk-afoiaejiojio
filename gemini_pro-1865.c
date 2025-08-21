//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

// The board
char board[3][3];

// The player's mark
char playerMark;

// The AI's mark
char aiMark;

// Function to initialize the game
void initializeGame() {
  // Set all the cells to empty
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      board[i][j] = ' ';
    }
  }

  // Set the player's mark to 'X'
  playerMark = 'X';

  // Set the AI's mark to 'O'
  aiMark = 'O';
}

// Function to print the board
void printBoard() {
  printf("\n");
  for (int i = 0; i < 3; i++) {
    printf(" %c | %c | %c \n", board[i][0], board[i][1], board[i][2]);
    if (i < 2) {
      printf("---+---+---\n");
    }
  }
  printf("\n");
}

// Function to get the player's move
void getPlayerMove() {
  int row, col;

  printf("Enter your move (row, column): ");
  scanf("%d %d", &row, &col);

  // Check if the move is valid
  while (board[row - 1][col - 1] != ' ') {
    printf("Invalid move. Please try again: ");
    scanf("%d %d", &row, &col);
  }

  // Place the player's mark on the board
  board[row - 1][col - 1] = playerMark;
}

// Function to get the AI's move
void getAIMove() {
  // Check if the AI can win in the next move
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (board[i][j] == ' ') {
        board[i][j] = aiMark;
        if (checkWin()) {
          return;
        }
        board[i][j] = ' ';
      }
    }
  }

  // Check if the player can win in the next move
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (board[i][j] == ' ') {
        board[i][j] = playerMark;
        if (checkWin()) {
          board[i][j] = aiMark;
          return;
        }
        board[i][j] = ' ';
      }
    }
  }

  // Place the AI's mark in the center of the board
  if (board[1][1] == ' ') {
    board[1][1] = aiMark;
    return;
  }

  // Place the AI's mark in a corner
  for (int i = 0; i < 3; i += 2) {
    for (int j = 0; j < 3; j += 2) {
      if (board[i][j] == ' ') {
        board[i][j] = aiMark;
        return;
      }
    }
  }

  // Place the AI's mark on a side
  for (int i = 0; i < 3; i++) {
    for (int j = 1; j < 3; j += 2) {
      if (board[i][j] == ' ') {
        board[i][j] = aiMark;
        return;
      }
    }
  }
}

// Function to check if the game is over
int checkWin() {
  // Check if there is a winner in rows
  for (int i = 0; i < 3; i++) {
    if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != ' ') {
      return 1;
    }
  }

  // Check if there is a winner in columns
  for (int j = 0; j < 3; j++) {
    if (board[0][j] == board[1][j] && board[1][j] == board[2][j] && board[0][j] != ' ') {
      return 1;
    }
  }

  // Check if there is a winner in diagonals
  if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != ' ') {
    return 1;
  }
  if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != ' ') {
    return 1;
  }

  // Check if there is a draw
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (board[i][j] == ' ') {
        return 0;
      }
    }
  }

  return -1;
}

// Function to play the game
void playGame() {
  // Initialize the game
  initializeGame();

  // Print the board
  printBoard();

  // Get the player's move
  getPlayerMove();

  // Check if the game is over
  int winner = checkWin();

  // If the game is over, print the winner
  if (winner == 1) {
    printf("You win!\n");
  } else if (winner == -1) {
    printf("Draw!\n");
  } else {
    // Get the AI's move
    getAIMove();

    // Print the board
    printBoard();

    // Check if the game is over
    winner = checkWin();

    // If the game is over, print the winner
    if (winner == 1) {
      printf("I win!\n");
    } else if (winner == -1) {
      printf("Draw!\n");
    } else {
      // Continue playing the game
      playGame();
    }
  }
}

int main() {
  // Play the game
  playGame();

  return 0;
}