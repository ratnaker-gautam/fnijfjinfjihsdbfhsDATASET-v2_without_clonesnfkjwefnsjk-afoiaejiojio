//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of rows and columns in the bingo card
#define ROWS 5
#define COLUMNS 5

// Define the number of balls to be drawn
#define NUM_BALLS 75

// Define the bingo card
int bingoCard[ROWS][COLUMNS];

// Define the array of balls
int balls[NUM_BALLS];

// Function to initialize the bingo card
void initializeBingoCard() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLUMNS; j++) {
      bingoCard[i][j] = 0;
    }
  }
}

// Function to generate the array of balls
void generateBalls() {
  for (int i = 0; i < NUM_BALLS; i++) {
    balls[i] = i + 1;
  }
}

// Function to shuffle the array of balls
void shuffleBalls() {
  for (int i = 0; i < NUM_BALLS; i++) {
    int j = rand() % NUM_BALLS;
    int temp = balls[i];
    balls[i] = balls[j];
    balls[j] = temp;
  }
}

// Function to draw a ball
int drawBall() {
  static int ballIndex = 0;
  return balls[ballIndex++];
}

// Function to check if the ball is on the bingo card
int checkBall(int ball) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLUMNS; j++) {
      if (bingoCard[i][j] == ball) {
        return 1;
      }
    }
  }
  return 0;
}

// Function to mark the ball on the bingo card
void markBall(int ball) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLUMNS; j++) {
      if (bingoCard[i][j] == ball) {
        bingoCard[i][j] = -1;
      }
    }
  }
}

// Function to check if there is a bingo
int checkBingo() {
  // Check rows
  for (int i = 0; i < ROWS; i++) {
    int count = 0;
    for (int j = 0; j < COLUMNS; j++) {
      if (bingoCard[i][j] == -1) {
        count++;
      }
    }
    if (count == COLUMNS) {
      return 1;
    }
  }

  // Check columns
  for (int j = 0; j < COLUMNS; j++) {
    int count = 0;
    for (int i = 0; i < ROWS; i++) {
      if (bingoCard[i][j] == -1) {
        count++;
      }
    }
    if (count == ROWS) {
      return 1;
    }
  }

  // Check diagonals
  int count1 = 0;
  int count2 = 0;
  for (int i = 0; i < ROWS; i++) {
    if (bingoCard[i][i] == -1) {
      count1++;
    }
    if (bingoCard[i][ROWS - i - 1] == -1) {
      count2++;
    }
  }
  if (count1 == ROWS || count2 == ROWS) {
    return 1;
  }

  return 0;
}

// Function to play bingo
void playBingo() {
  // Initialize the bingo card
  initializeBingoCard();

  // Generate the array of balls
  generateBalls();

  // Shuffle the array of balls
  shuffleBalls();

  // Draw balls until there is a bingo
  while (!checkBingo()) {
    // Draw a ball
    int ball = drawBall();

    // Check if the ball is on the bingo card
    int found = checkBall(ball);

    // Mark the ball on the bingo card
    if (found) {
      markBall(ball);
    }
  }

  // Print the winning bingo card
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLUMNS; j++) {
      printf("%2d ", bingoCard[i][j]);
    }
    printf("\n");
  }

  printf("Bingo!\n");
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play bingo
  playBingo();

  return 0;
}