//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// The number of rows and columns on the bingo card
#define ROWS 5
#define COLS 5

// The number of balls to draw
#define BALLS 75

// The bingo card
int card[ROWS][COLS];

// The drawn balls
int drawn[BALLS];

// The current number of drawn balls
int numDrawn = 0;

// Function to initialize the bingo card
void initCard() {
  // Initialize the card to all zeros
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      card[i][j] = 0;
    }
  }

  // Generate a random number for each cell on the card
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      int num = (rand() % 15) + 1;
      card[i][j] = num;
    }
  }
}

// Function to draw a ball
int drawBall() {
  // Generate a random number between 1 and 75
  int num = (rand() % 75) + 1;

  // Check if the ball has already been drawn
  for (int i = 0; i < numDrawn; i++) {
    if (drawn[i] == num) {
      return drawBall();
    }
  }

  // Add the ball to the list of drawn balls
  drawn[numDrawn] = num;
  numDrawn++;

  // Return the ball
  return num;
}

// Function to check if the card has won
int checkCard() {
  // Check for a horizontal win
  for (int i = 0; i < ROWS; i++) {
    int count = 0;
    for (int j = 0; j < COLS; j++) {
      if (card[i][j] == 0) {
        count++;
      }
    }
    if (count == 5) {
      return 1;
    }
  }

  // Check for a vertical win
  for (int i = 0; i < COLS; i++) {
    int count = 0;
    for (int j = 0; j < ROWS; j++) {
      if (card[j][i] == 0) {
        count++;
      }
    }
    if (count == 5) {
      return 1;
    }
  }

  // Check for a diagonal win
  int count = 0;
  for (int i = 0; i < ROWS; i++) {
    if (card[i][i] == 0) {
      count++;
    }
  }
  if (count == 5) {
    return 1;
  }

  count = 0;
  for (int i = 0; i < ROWS; i++) {
    if (card[i][ROWS - i - 1] == 0) {
      count++;
    }
  }
  if (count == 5) {
    return 1;
  }

  // No win yet
  return 0;
}

// Function to print the card
void printCard() {
  printf("  B  I  N  G  O\n");
  printf("---------------------\n");
  for (int i = 0; i < ROWS; i++) {
    printf("| ");
    for (int j = 0; j < COLS; j++) {
      if (card[i][j] == 0) {
        printf("X ");
      } else {
        printf("%2d ", card[i][j]);
      }
    }
    printf("|\n");
  }
  printf("---------------------\n");
}

// Function to play the game
void playGame() {
  // Initialize the card
  initCard();

  // Print the card
  printCard();

  // Draw balls until someone wins
  while (!checkCard()) {
    // Draw a ball
    int ball = drawBall();

    // Mark the ball on the card
    for (int i = 0; i < ROWS; i++) {
      for (int j = 0; j < COLS; j++) {
        if (card[i][j] == ball) {
          card[i][j] = 0;
        }
      }
    }

    // Print the card
    printCard();
  }

  // Print the winning message
  printf("You won!\n");
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play the game
  playGame();

  return 0;
}