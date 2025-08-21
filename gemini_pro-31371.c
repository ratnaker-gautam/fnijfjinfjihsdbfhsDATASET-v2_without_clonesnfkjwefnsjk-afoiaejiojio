//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Declare the bingo card
int bingoCard[5][5];

// Declare the bingo numbers
int bingoNumbers[75];

// Declare the number of matches
int matches = 0;

// Declare the function to generate a random number
int generateRandomNumber(int min, int max) {
  return rand() % (max - min + 1) + min;
}

// Declare the function to mark a number on the bingo card
void markNumber(int number) {
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (bingoCard[i][j] == number) {
        bingoCard[i][j] = -1;
        matches++;
      }
    }
  }
}

// Declare the function to check if the player has won
int checkWin() {
  // Check if the player has won horizontally
  for (int i = 0; i < 5; i++) {
    int count = 0;
    for (int j = 0; j < 5; j++) {
      if (bingoCard[i][j] == -1) {
        count++;
      }
    }
    if (count == 5) {
      return 1;
    }
  }

  // Check if the player has won vertically
  for (int i = 0; i < 5; i++) {
    int count = 0;
    for (int j = 0; j < 5; j++) {
      if (bingoCard[j][i] == -1) {
        count++;
      }
    }
    if (count == 5) {
      return 1;
    }
  }

  // Check if the player has won diagonally
  int count1 = 0;
  int count2 = 0;
  for (int i = 0; i < 5; i++) {
    if (bingoCard[i][i] == -1) {
      count1++;
    }
    if (bingoCard[i][4 - i] == -1) {
      count2++;
    }
  }
  if (count1 == 5 || count2 == 5) {
    return 1;
  }

  // The player has not won yet
  return 0;
}

// Declare the main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate the bingo card
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      bingoCard[i][j] = generateRandomNumber(1, 75);
    }
  }

  // Generate the bingo numbers
  for (int i = 0; i < 75; i++) {
    bingoNumbers[i] = generateRandomNumber(1, 75);
  }

  // Play the game
  int number;
  while (matches < 25) {
    // Get a random number
    number = bingoNumbers[generateRandomNumber(0, 74)];

    // Mark the number on the bingo card
    markNumber(number);

    // Check if the player has won
    if (checkWin()) {
      break;
    }
  }

  // Print the results
  if (matches == 25) {
    printf("Congratulations! You won!\n");
  } else {
    printf("Sorry, you lost.\n");
  }

  return 0;
}