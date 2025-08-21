//GEMINI-pro DATASET v1.0 Category: Game ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_ROWS 6
#define NUM_COLUMNS 7
#define PLAYER_1 'X'
#define PLAYER_2 'O'

char board[NUM_ROWS][NUM_COLUMNS];

void initializeBoard() {
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLUMNS; j++) {
      board[i][j] = ' ';
    }
  }
}

void printBoard() {
  printf("  0 1 2 3 4 5 6\n");
  printf("-----------------\n");
  for (int i = 0; i < NUM_ROWS; i++) {
    printf("| ");
    for (int j = 0; j < NUM_COLUMNS; j++) {
      printf("%c ", board[i][j]);
    }
    printf("|\n");
  }
  printf("-----------------\n");
}

int checkForWin(char player) {
  // Check horizontal wins
  for (int i = 0; i < NUM_ROWS; i++) {
    int count = 0;
    for (int j = 0; j < NUM_COLUMNS; j++) {
      if (board[i][j] == player) {
        count++;
        if (count == 4) {
          return 1;
        }
      } else {
        count = 0;
      }
    }
  }

  // Check vertical wins
  for (int j = 0; j < NUM_COLUMNS; j++) {
    int count = 0;
    for (int i = 0; i < NUM_ROWS; i++) {
      if (board[i][j] == player) {
        count++;
        if (count == 4) {
          return 1;
        }
      } else {
        count = 0;
      }
    }
  }

  // Check diagonal wins
  // Top-left to bottom-right diagonal
  int count = 0;
  for (int i = 0, j = 0; i < NUM_ROWS && j < NUM_COLUMNS; i++, j++) {
    if (board[i][j] == player) {
      count++;
      if (count == 4) {
        return 1;
      }
    } else {
      count = 0;
    }
  }

  // Top-right to bottom-left diagonal
  count = 0;
  for (int i = 0, j = NUM_COLUMNS - 1; i < NUM_ROWS && j >= 0; i++, j--) {
    if (board[i][j] == player) {
      count++;
      if (count == 4) {
        return 1;
      }
    } else {
      count = 0;
    }
  }

  return 0;
}

int checkForTie() {
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLUMNS; j++) {
      if (board[i][j] == ' ') {
        return 0;
      }
    }
  }
  return 1;
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the game board
  initializeBoard();

  // Print the initial game board
  printBoard();

  // Loop until a player wins or there is a tie
  int gameOver = 0;
  while (!gameOver) {
    // Get the player's move
    int player1Move;
    do {
      printf("Player 1's turn (0-6): ");
      scanf("%d", &player1Move);
    } while (player1Move < 0 || player1Move > 6 || board[0][player1Move] != ' ');

    // Place the player's move on the game board
    board[0][player1Move] = PLAYER_1;

    // Print the updated game board
    printBoard();

    // Check if player 1 has won
    if (checkForWin(PLAYER_1)) {
      printf("Player 1 wins!\n");
      gameOver = 1;
      break;
    }

    // Check if there is a tie
    if (checkForTie()) {
      printf("Tie game!\n");
      gameOver = 1;
      break;
    }

    // Get the computer's move
    int computerMove;
    do {
      computerMove = rand() % 7;
    } while (board[0][computerMove] != ' ');

    // Place the computer's move on the game board
    board[0][computerMove] = PLAYER_2;

    // Print the updated game board
    printBoard();

    // Check if the computer has won
    if (checkForWin(PLAYER_2)) {
      printf("Computer wins!\n");
      gameOver = 1;
      break;
    }

    // Check if there is a tie
    if (checkForTie()) {
      printf("Tie game!\n");
      gameOver = 1;
      break;
    }
  }

  return 0;
}