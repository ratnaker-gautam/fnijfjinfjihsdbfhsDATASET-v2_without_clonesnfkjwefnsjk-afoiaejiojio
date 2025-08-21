//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_ROWS 5
#define BINGO_COLS 5

// Bingo card represented as a 2D array
int bingoCard[BINGO_ROWS][BINGO_COLS];

// Array of bingo numbers
int bingoNumbers[BINGO_ROWS * BINGO_COLS];

// Function to generate a random bingo number
int generateBingoNumber() {
  // Generate a random number between 1 and 75
  int number = rand() % 75 + 1;

  // Check if the number has already been generated
  for (int i = 0; i < BINGO_ROWS * BINGO_COLS; i++) {
    if (bingoNumbers[i] == number) {
      // If the number has already been generated, generate a new number
      return generateBingoNumber();
    }
  }

  // Return the generated number
  return number;
}

// Function to fill the bingo card with random numbers
void fillBingoCard() {
  // Generate random numbers and fill the bingo card
  for (int i = 0; i < BINGO_ROWS; i++) {
    for (int j = 0; j < BINGO_COLS; j++) {
      bingoCard[i][j] = generateBingoNumber();
    }
  }
}

// Function to print the bingo card
void printBingoCard() {
  // Print the bingo card
  for (int i = 0; i < BINGO_ROWS; i++) {
    for (int j = 0; j < BINGO_COLS; j++) {
      printf("%d  ", bingoCard[i][j]);
    }
    printf("\n");
  }
}

// Function to check if a number is on the bingo card
int checkBingoNumber(int number) {
  // Check if the number is on the bingo card
  for (int i = 0; i < BINGO_ROWS; i++) {
    for (int j = 0; j < BINGO_COLS; j++) {
      if (bingoCard[i][j] == number) {
        // If the number is on the bingo card, mark it as called
        bingoCard[i][j] = -1;
        return 1;
      }
    }
  }

  // If the number is not on the bingo card, return 0
  return 0;
}

// Function to check if bingo has been achieved
int checkBingo() {
  // Check for horizontal bingo
  for (int i = 0; i < BINGO_ROWS; i++) {
    int count = 0;
    for (int j = 0; j < BINGO_COLS; j++) {
      if (bingoCard[i][j] == -1) {
        count++;
      }
    }
    if (count == BINGO_COLS) {
      return 1;
    }
  }

  // Check for vertical bingo
  for (int i = 0; i < BINGO_COLS; i++) {
    int count = 0;
    for (int j = 0; j < BINGO_ROWS; j++) {
      if (bingoCard[j][i] == -1) {
        count++;
      }
    }
    if (count == BINGO_ROWS) {
      return 1;
    }
  }

  // Check for diagonal bingo
  int count1 = 0;
  for (int i = 0; i < BINGO_ROWS; i++) {
    if (bingoCard[i][i] == -1) {
      count1++;
    }
  }
  if (count1 == BINGO_ROWS) {
    return 1;
  }

  int count2 = 0;
  for (int i = 0; i < BINGO_ROWS; i++) {
    if (bingoCard[i][BINGO_COLS - 1 - i] == -1) {
      count2++;
    }
  }
  if (count2 == BINGO_ROWS) {
    return 1;
  }

  // If no bingo has been achieved, return 0
  return 0;
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Fill the bingo card with random numbers
  fillBingoCard();

  // Print the bingo card
  printf("Your bingo card:\n");
  printBingoCard();

  // Get the bingo numbers
  printf("Bingo numbers:\n");
  for (int i = 0; i < BINGO_ROWS * BINGO_COLS; i++) {
    bingoNumbers[i] = generateBingoNumber();
    printf("%d  ", bingoNumbers[i]);
  }
  printf("\n");

  // Play the bingo game
  int number;
  while (!checkBingo()) {
    // Get a random bingo number
    number = generateBingoNumber();

    // Check if the number is on the bingo card
    if (checkBingoNumber(number)) {
      // If the number is on the bingo card, print it
      printf("Bingo number: %d\n", number);

      // Print the bingo card
      printf("Your bingo card:\n");
      printBingoCard();
    }
  }

  // Bingo has been achieved
  printf("Bingo! You win!\n");

  return 0;
}