//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Create a bingo board
int bingoBoard[5][5];
int bingoNumbers[5][5];
int bingoCalled[100];

// Function to initialize the bingo board
void initializeBoard() {
  int i, j;
  for (i = 0; i < 5; i++) {
    for (j = 0; j < 5; j++) {
      bingoBoard[i][j] = 0;
      bingoNumbers[i][j] = 0;
    }
  }
}

// Function to generate random bingo numbers
void generateBingoNumbers() {
  int i, j, number;
  for (i = 0; i < 5; i++) {
    for (j = 0; j < 5; j++) {
      do {
        number = rand() % 75 + 1;
      } while (bingoNumbers[i][j] == number);
      bingoNumbers[i][j] = number;
    }
  }
}

// Function to print the bingo board
void printBoard() {
  int i, j;
  printf("---------------------\n");
  for (i = 0; i < 5; i++) {
    printf("| ");
    for (j = 0; j < 5; j++) {
      if (bingoBoard[i][j] == 0) {
        printf("  ");
      } else {
        printf("%2d", bingoNumbers[i][j]);
      }
      printf(" | ");
    }
    printf("\n");
  }
  printf("---------------------\n");
}

// Function to check if a number has been called
int checkCalled(int number) {
  int i;
  for (i = 0; i < 100; i++) {
    if (bingoCalled[i] == number) {
      return 1;
    }
  }
  return 0;
}

// Function to mark a number on the bingo board
void markNumber(int number) {
  int i, j;
  for (i = 0; i < 5; i++) {
    for (j = 0; j < 5; j++) {
      if (bingoNumbers[i][j] == number) {
        bingoBoard[i][j] = 1;
      }
    }
  }
}

// Function to check if there is a winner
int checkWinner() {
  int i, j;
  // Check for horizontal lines
  for (i = 0; i < 5; i++) {
    if (bingoBoard[i][0] && bingoBoard[i][1] && bingoBoard[i][2] && bingoBoard[i][3] && bingoBoard[i][4]) {
      return 1;
    }
  }
  // Check for vertical lines
  for (j = 0; j < 5; j++) {
    if (bingoBoard[0][j] && bingoBoard[1][j] && bingoBoard[2][j] && bingoBoard[3][j] && bingoBoard[4][j]) {
      return 1;
    }
  }
  // Check for diagonals
  if (bingoBoard[0][0] && bingoBoard[1][1] && bingoBoard[2][2] && bingoBoard[3][3] && bingoBoard[4][4]) {
    return 1;
  }
  if (bingoBoard[0][4] && bingoBoard[1][3] && bingoBoard[2][2] && bingoBoard[3][1] && bingoBoard[4][0]) {
    return 1;
  }
  return 0;
}

// Main function
int main() {
  int i, number;

  // Initialize the bingo board
  initializeBoard();

  // Generate random bingo numbers
  generateBingoNumbers();

  // Print the bingo board
  printBoard();

  // Start the game
  while (!checkWinner()) {
    // Get a random number
    do {
      number = rand() % 75 + 1;
    } while (checkCalled(number));

    // Mark the number on the bingo board
    markNumber(number);

    // Print the called number
    printf("Calling %d\n", number);

    // Print the bingo board
    printBoard();
  }

  // Print the winning message
  printf("We have a winner!\n");

  return 0;
}