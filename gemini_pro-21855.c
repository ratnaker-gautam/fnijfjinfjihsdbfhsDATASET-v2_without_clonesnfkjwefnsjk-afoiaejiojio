//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between 1 and 75
int generateRandomNumber() {
  return rand() % 75 + 1;
}

// Function to check if a number has been called
int checkIfNumberCalled(int number, int *calledNumbers, int calledNumbersCount) {
  for (int i = 0; i < calledNumbersCount; i++) {
    if (number == calledNumbers[i]) {
      return 1;
    }
  }

  return 0;
}

// Function to play the game of bingo
void playBingo() {
  // Initialize the game board
  int gameBoard[5][5];
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      gameBoard[i][j] = generateRandomNumber();
    }
  }

  // Initialize the called numbers array
  int calledNumbers[75];
  int calledNumbersCount = 0;

  // Play the game until a winner is declared
  while (1) {
    // Generate a random number
    int number = generateRandomNumber();

    // Check if the number has been called
    if (checkIfNumberCalled(number, calledNumbers, calledNumbersCount)) {
      continue;
    }

    // Add the number to the called numbers array
    calledNumbers[calledNumbersCount] = number;
    calledNumbersCount++;

    // Check if a player has won
    for (int i = 0; i < 5; i++) {
      if (gameBoard[i][0] == number && gameBoard[i][1] == number && gameBoard[i][2] == number && gameBoard[i][3] == number && gameBoard[i][4] == number) {
        printf("Player 1 has won!\n");
        return;
      }
      if (gameBoard[0][i] == number && gameBoard[1][i] == number && gameBoard[2][i] == number && gameBoard[3][i] == number && gameBoard[4][i] == number) {
        printf("Player 2 has won!\n");
        return;
      }
    }

    // Check if the game is a draw
    if (calledNumbersCount == 75) {
      printf("The game is a draw!\n");
      return;
    }
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play the game of bingo
  playBingo();

  return 0;
}