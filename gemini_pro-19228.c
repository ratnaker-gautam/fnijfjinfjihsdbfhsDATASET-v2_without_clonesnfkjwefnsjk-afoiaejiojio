//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of rows and columns in the bingo card
#define NUM_ROWS 5
#define NUM_COLS 5

// Define the number of balls to draw
#define NUM_BALLS 75

// Define the bingo card
int bingoCard[CARD_SIZE][CARD_SIZE];

// Define the array of balls
int balls[NUM_BALLS];

// Define the function to initialize the bingo card
void initializeBingoCard() {
  // Loop through each row and column of the bingo card
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      // Generate a random number between 1 and 75
      int number = rand() % 75 + 1;

      // Check if the number is already on the bingo card
      while (bingoCard[i][j] == number) {
        // If the number is already on the bingo card, generate a new number
        number = rand() % 75 + 1;
      }

      // Set the number on the bingo card
      bingoCard[i][j] = number;
    }
  }
}

// Define the function to print the bingo card
void printBingoCard() {
  // Loop through each row and column of the bingo card
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      // Print the number on the bingo card
      printf("%2d ", bingoCard[i][j]);
    }

    // Print a newline character
    printf("\n");
  }
}

// Define the function to draw a ball
int drawBall() {
  // Generate a random number between 1 and 75
  int ball = rand() % 75 + 1;

  // Return the ball
  return ball;
}

// Define the function to check if a ball is on the bingo card
int checkBall(int ball) {
  // Loop through each row and column of the bingo card
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      // Check if the ball is on the bingo card
      if (bingoCard[i][j] == ball) {
        // Return true if the ball is on the bingo card
        return 1;
      }
    }
  }

  // Return false if the ball is not on the bingo card
  return 0;
}

// Define the function to mark a ball on the bingo card
void markBall(int ball) {
  // Loop through each row and column of the bingo card
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      // Check if the ball is on the bingo card
      if (bingoCard[i][j] == ball) {
        // Mark the ball on the bingo card
        bingoCard[i][j] = -1;
      }
    }
  }
}

// Define the function to check if there is a winner
int checkWinner() {
  // Check for a horizontal winner
  for (int i = 0; i < NUM_ROWS; i++) {
    int count = 0;

    for (int j = 0; j < NUM_COLS; j++) {
      // Check if the number on the bingo card is marked
      if (bingoCard[i][j] == -1) {
        // Increment the count
        count++;
      }
    }

    // Check if the count is equal to the number of columns
    if (count == NUM_COLS) {
      // Return true if there is a horizontal winner
      return 1;
    }
  }

  // Check for a vertical winner
  for (int j = 0; j < NUM_COLS; j++) {
    int count = 0;

    for (int i = 0; i < NUM_ROWS; i++) {
      // Check if the number on the bingo card is marked
      if (bingoCard[i][j] == -1) {
        // Increment the count
        count++;
      }
    }

    // Check if the count is equal to the number of rows
    if (count == NUM_ROWS) {
      // Return true if there is a vertical winner
      return 1;
    }
  }

  // Check for a diagonal winner
  int count1 = 0;
  int count2 = 0;

  for (int i = 0; i < NUM_ROWS; i++) {
    // Check if the number on the bingo card is marked
    if (bingoCard[i][i] == -1) {
      // Increment the count
      count1++;
    }

    // Check if the number on the bingo card is marked
    if (bingoCard[i][NUM_COLS - i - 1] == -1) {
      // Increment the count
      count2++;
    }
  }

  // Check if the count is equal to the number of rows
  if (count1 == NUM_ROWS || count2 == NUM_ROWS) {
    // Return true if there is a diagonal winner
    return 1;
  }

  // Return false if there is no winner
  return 0;
}

// Define the main function
int main() {
  // Initialize the random seed
  srand(time(NULL));

  // Initialize the bingo card
  initializeBingoCard();

  // Print the bingo card
  printBingoCard();

  // Draw the balls
  for (int i = 0; i < NUM_BALLS; i++) {
    // Draw a ball
    int ball = drawBall();

    // Check if the ball is on the bingo card
    if (checkBall(ball)) {
      // Mark the ball on the bingo card
      markBall(ball);

      // Print the ball
      printf("Ball drawn: %d\n", ball);

      // Print the bingo card
      printBingoCard();

      // Check if there is a winner
      if (checkWinner()) {
        // Print the winning message
        printf("Bingo!\n");

        // Break out of the loop
        break;
      }
    }
  }

  // Return 0
  return 0;
}