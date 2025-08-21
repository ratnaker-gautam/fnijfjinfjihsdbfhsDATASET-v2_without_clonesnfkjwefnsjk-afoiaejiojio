//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of rows and columns in the bingo card
#define ROWS 5
#define COLS 5

// Define the number of balls to draw
#define NUM_BALLS 75

// Create a bingo card
int card[ROWS][COLS];

// Create an array to store the drawn balls
int drawnBalls[NUM_BALLS];

// Create a function to initialize the bingo card
void initCard() {
  // Loop through each row and column in the bingo card
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      // Generate a random number between 1 and 75
      card[i][j] = rand() % 75 + 1;
    }
  }
}

// Create a function to draw a ball
int drawBall() {
  // Generate a random number between 1 and 75
  int ball = rand() % 75 + 1;

  // Check if the ball has already been drawn
  for (int i = 0; i < NUM_BALLS; i++) {
    if (drawnBalls[i] == ball) {
      // If the ball has already been drawn, draw a new ball
      return drawBall();
    }
  }

  // Add the ball to the array of drawn balls
  drawnBalls[NUM_BALLS] = ball;

  // Return the ball
  return ball;
}

// Create a function to check if a bingo has been won
int checkBingo() {
  // Check for a horizontal bingo
  for (int i = 0; i < ROWS; i++) {
    int count = 0;
    for (int j = 0; j < COLS; j++) {
      if (card[i][j] == 0) {
        count++;
      }
    }
    if (count == COLS) {
      return 1;
    }
  }

  // Check for a vertical bingo
  for (int j = 0; j < COLS; j++) {
    int count = 0;
    for (int i = 0; i < ROWS; i++) {
      if (card[i][j] == 0) {
        count++;
      }
    }
    if (count == ROWS) {
      return 1;
    }
  }

  // Check for a diagonal bingo
  int count = 0;
  for (int i = 0; i < ROWS; i++) {
    if (card[i][i] == 0) {
      count++;
    }
  }
  if (count == ROWS) {
    return 1;
  }

  count = 0;
  for (int i = 0; i < ROWS; i++) {
    if (card[i][ROWS - 1 - i] == 0) {
      count++;
    }
  }
  if (count == ROWS) {
    return 1;
  }

  // No bingo has been won
  return 0;
}

// Create a function to play the bingo game
void playBingo() {
  // Initialize the bingo card
  initCard();

  // Draw balls until a bingo has been won
  int ball;
  do {
    // Draw a ball
    ball = drawBall();

    // Mark the ball on the bingo card
    for (int i = 0; i < ROWS; i++) {
      for (int j = 0; j < COLS; j++) {
        if (card[i][j] == ball) {
          card[i][j] = 0;
        }
      }
    }

    // Check if a bingo has been won
  } while (!checkBingo());

  // Print the winning bingo card
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%d ", card[i][j]);
    }
    printf("\n");
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play the bingo game
  playBingo();

  return 0;
}