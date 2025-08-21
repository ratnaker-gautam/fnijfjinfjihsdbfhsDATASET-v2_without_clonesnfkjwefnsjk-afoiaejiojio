//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 3

// Romeo and Juliet style Tic Tac Toe AI
// Inspired by the timeless love story of William Shakespeare's star-crossed lovers

// Represents the game board
char board[BOARD_SIZE][BOARD_SIZE];

// Romeo's turn
int romeoTurn = 1;

// Juliet's turn
int julietTurn = 0;

// Game over flag
int gameOver = 0;

// Function to initialize the game board
void initBoard() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = ' ';
    }
  }
}

// Function to print the game board
void printBoard() {
  printf("\n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("| %c |", board[i][j]);
    }
    printf("\n");
  }
}

// Function to check if the game is over
int checkGameOver() {
  // Check for rows
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != ' ') {
      return 1;
    }
  }

  // Check for columns
  for (int j = 0; j < BOARD_SIZE; j++) {
    if (board[0][j] == board[1][j] && board[1][j] == board[2][j] && board[0][j] != ' ') {
      return 1;
    }
  }

  // Check for diagonals
  if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != ' ') {
    return 1;
  }
  if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != ' ') {
    return 1;
  }

  // Check for draw
  int count = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] != ' ') {
        count++;
      }
    }
  }
  if (count == BOARD_SIZE * BOARD_SIZE) {
    return 2;
  }

  return 0;
}

// Romeo's AI
void romeoAI() {
  int i, j;

  // Check for a winning move
  for (i = 0; i < BOARD_SIZE; i++) {
    for (j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        board[i][j] = 'X';
        if (checkGameOver() == 1) {
          return;
        } else {
          board[i][j] = ' ';
        }
      }
    }
  }

  // Check for a blocking move
  for (i = 0; i < BOARD_SIZE; i++) {
    for (j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        board[i][j] = 'O';
        if (checkGameOver() == 1) {
          board[i][j] = 'X';
          return;
        } else {
          board[i][j] = ' ';
        }
      }
    }
  }

  // Play a random move
  while (1) {
    i = rand() % BOARD_SIZE;
    j = rand() % BOARD_SIZE;
    if (board[i][j] == ' ') {
      board[i][j] = 'X';
      return;
    }
  }
}

// Juliet's AI
void julietAI() {
  int i, j;

  // Check for a winning move
  for (i = 0; i < BOARD_SIZE; i++) {
    for (j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        board[i][j] = 'O';
        if (checkGameOver() == 1) {
          return;
        } else {
          board[i][j] = ' ';
        }
      }
    }
  }

  // Check for a blocking move
  for (i = 0; i < BOARD_SIZE; i++) {
    for (j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        board[i][j] = 'X';
        if (checkGameOver() == 1) {
          board[i][j] = 'O';
          return;
        } else {
          board[i][j] = ' ';
        }
      }
    }
  }

  // Play a random move
  while (1) {
    i = rand() % BOARD_SIZE;
    j = rand() % BOARD_SIZE;
    if (board[i][j] == ' ') {
      board[i][j] = 'O';
      return;
    }
  }
}

// Main function
int main() {
  // Initialize the game board
  initBoard();

  // Game loop
  while (!gameOver) {
    // Romeo's turn
    if (romeoTurn) {
      romeoAI();
      romeoTurn = 0;
      julietTurn = 1;
    }

    // Juliet's turn
    else if (julietTurn) {
      julietAI();
      romeoTurn = 1;
      julietTurn = 0;
    }

    // Check if the game is over
    gameOver = checkGameOver();
  }

  // Print the game board
  printBoard();

  // Print the game result
  if (gameOver == 1) {
    printf("Romeo and Juliet have found true love!\n");
  } else if (gameOver == 2) {
    printf("Romeo and Juliet have found a stalemate.\n");
  }

  return 0;
}