//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of balls to draw
#define NUM_BALLS 75

// Define the bingo card
int card[CARD_SIZE][CARD_SIZE];

// Define the bingo balls
int balls[NUM_BALLS];

// Initialize the bingo card
void init_card() {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      card[i][j] = 0;
    }
  }
}

// Initialize the bingo balls
void init_balls() {
  for (int i = 0; i < NUM_BALLS; i++) {
    balls[i] = i + 1;
  }
}

// Draw a bingo ball
int draw_ball() {
  // Get a random index
  int index = rand() % NUM_BALLS;

  // Get the ball at that index
  int ball = balls[index];

  // Remove the ball from the array
  for (int i = index; i < NUM_BALLS - 1; i++) {
    balls[i] = balls[i + 1];
  }

  // Return the ball
  return ball;
}

// Mark a bingo card
void mark_card(int ball) {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card[i][j] == ball) {
        card[i][j] = -1;
      }
    }
  }
}

// Check for a bingo
int check_for_bingo() {
  // Check for horizontal bingos
  for (int i = 0; i < CARD_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card[i][j] == -1) {
        count++;
      }
    }
    if (count == CARD_SIZE) {
      return 1;
    }
  }

  // Check for vertical bingos
  for (int j = 0; j < CARD_SIZE; j++) {
    int count = 0;
    for (int i = 0; i < CARD_SIZE; i++) {
      if (card[i][j] == -1) {
        count++;
      }
    }
    if (count == CARD_SIZE) {
      return 1;
    }
  }

  // Check for diagonal bingos
  int count = 0;
  for (int i = 0; i < CARD_SIZE; i++) {
    if (card[i][i] == -1) {
      count++;
    }
  }
  if (count == CARD_SIZE) {
    return 1;
  }

  count = 0;
  for (int i = 0; i < CARD_SIZE; i++) {
    if (card[i][CARD_SIZE - i - 1] == -1) {
      count++;
    }
  }
  if (count == CARD_SIZE) {
    return 1;
  }

  // No bingo yet
  return 0;
}

// Print the bingo card
void print_card() {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card[i][j] == -1) {
        printf(" X ");
      } else {
        printf(" %d ", card[i][j]);
      }
    }
    printf("\n");
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the bingo card and balls
  init_card();
  init_balls();

  // Draw balls until someone gets a bingo
  int ball;
  int bingo = 0;
  while (!bingo) {
    // Draw a ball
    ball = draw_ball();

    // Mark the bingo card
    mark_card(ball);

    // Print the bingo card
    print_card();

    // Check for a bingo
    bingo = check_for_bingo();
  }

  // Someone got a bingo!
  printf("BINGO!\n");

  return 0;
}