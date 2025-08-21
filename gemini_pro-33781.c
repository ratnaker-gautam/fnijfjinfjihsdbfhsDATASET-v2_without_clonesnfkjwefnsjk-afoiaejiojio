//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of balls to draw
#define NUM_BALLS 75

// Define the bingo card
int card[CARD_SIZE][CARD_SIZE];

// Define the array of balls
int balls[NUM_BALLS];

// Function to initialize the bingo card
void init_card() {
  // Initialize the random number generator
  srand(time(NULL));

  // Generate random numbers for the bingo card
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      card[i][j] = rand() % NUM_BALLS + 1;
    }
  }
}

// Function to draw a ball
int draw_ball() {
  // Generate a random number for the ball
  int ball = rand() % NUM_BALLS + 1;

  // Check if the ball has already been drawn
  for (int i = 0; i < NUM_BALLS; i++) {
    if (balls[i] == ball) {
      return draw_ball();
    }
  }

  // Return the ball
  return ball;
}

// Function to check if a player has won
int check_win(int ball) {
  // Check each row
  for (int i = 0; i < CARD_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card[i][j] == ball) {
        count++;
      }
    }
    if (count == CARD_SIZE) {
      return 1;
    }
  }

  // Check each column
  for (int i = 0; i < CARD_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card[j][i] == ball) {
        count++;
      }
    }
    if (count == CARD_SIZE) {
      return 1;
    }
  }

  // Check each diagonal
  int count = 0;
  for (int i = 0; i < CARD_SIZE; i++) {
    if (card[i][i] == ball) {
      count++;
    }
  }
  if (count == CARD_SIZE) {
    return 1;
  }

  count = 0;
  for (int i = 0; i < CARD_SIZE; i++) {
    if (card[i][CARD_SIZE - 1 - i] == ball) {
      count++;
    }
  }
  if (count == CARD_SIZE) {
    return 1;
  }

  // No winner yet
  return 0;
}

// Function to print the bingo card
void print_card() {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      printf("%2d ", card[i][j]);
    }
    printf("\n");
  }
}

// Function to play the bingo game
void play_bingo() {
  // Initialize the bingo card
  init_card();

  // Print the bingo card
  print_card();

  // Draw balls until a winner is found
  int winner = 0;
  int ball_count = 0;
  while (!winner) {
    // Draw a ball
    int ball = draw_ball();

    // Add the ball to the array of balls
    balls[ball_count++] = ball;

    // Print the ball
    printf("Ball %d drawn.\n", ball);

    // Check if a player has won
    winner = check_win(ball);
  }

  // Print the winning message
  printf("Player %d wins!\n", winner);
}

// Main function
int main() {
  // Play the bingo game
  play_bingo();

  return 0;
}