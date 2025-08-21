//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of bingo balls
#define NUM_BALLS 75

// Create a bingo card
int card[CARD_SIZE][CARD_SIZE];

// Create an array to store the bingo balls
int balls[NUM_BALLS];

// Create a function to initialize the bingo card
void init_card() {
  // Initialize the card with random numbers
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      card[i][j] = rand() % NUM_BALLS + 1;
    }
  }
}

// Create a function to initialize the bingo balls
void init_balls() {
  // Initialize the balls with random numbers
  for (int i = 0; i < NUM_BALLS; i++) {
    balls[i] = i + 1;
  }
}

// Create a function to shuffle the bingo balls
void shuffle_balls() {
  // Shuffle the balls using the Fisher-Yates shuffle algorithm
  for (int i = NUM_BALLS - 1; i > 0; i--) {
    int j = rand() % (i + 1);
    int temp = balls[i];
    balls[i] = balls[j];
    balls[j] = temp;
  }
}

// Create a function to check if a bingo card has won
int check_card(int ball) {
  // Check each row and column for a complete set of numbers
  for (int i = 0; i < CARD_SIZE; i++) {
    int row_count = 0;
    int col_count = 0;
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card[i][j] == ball) {
        row_count++;
      }
      if (card[j][i] == ball) {
        col_count++;
      }
    }
    if (row_count == CARD_SIZE || col_count == CARD_SIZE) {
      return 1;
    }
  }

  // Check the diagonals for a complete set of numbers
  int diag1_count = 0;
  int diag2_count = 0;
  for (int i = 0; i < CARD_SIZE; i++) {
    if (card[i][i] == ball) {
      diag1_count++;
    }
    if (card[i][CARD_SIZE - i - 1] == ball) {
      diag2_count++;
    }
  }
  if (diag1_count == CARD_SIZE || diag2_count == CARD_SIZE) {
    return 1;
  }

  // No winning combination found
  return 0;
}

// Create a function to play a game of bingo
void play_bingo() {
  // Initialize the bingo card and balls
  init_card();
  init_balls();
  shuffle_balls();

  // Draw a ball until a winning card is found
  int winning_card = 0;
  int drawn_balls = 0;
  while (!winning_card) {
    // Draw a ball
    int ball = balls[drawn_balls];
    drawn_balls++;

    // Check each card for a winning combination
    for (int i = 0; i < NUM_BALLS; i++) {
      if (check_card(ball)) {
        winning_card = i + 1;
        break;
      }
    }
  }

  // Print the winning card number
  printf("Winning card: %d\n", winning_card);
  printf("Drawn balls: %d\n", drawn_balls);
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play a game of bingo
  play_bingo();

  return 0;
}