//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of balls to draw
#define NUM_BALLS 75

// Define the bingo card
int card[CARD_SIZE][CARD_SIZE];

// Initialize the bingo card
void init_card() {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      card[i][j] = 0;
    }
  }
}

// Generate a random bingo card
void generate_card() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate random numbers for the bingo card
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      // Generate a random number between 1 and 75
      int num = rand() % NUM_BALLS + 1;

      // Check if the number is already on the card
      while (card[i][j] == num) {
        // If the number is already on the card, generate a new number
        num = rand() % NUM_BALLS + 1;
      }

      // Add the number to the card
      card[i][j] = num;
    }
  }
}

// Print the bingo card
void print_card() {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      printf("%2d ", card[i][j]);
    }
    printf("\n");
  }
}

// Check if the card has a bingo
int check_bingo() {
  // Check for horizontal bingos
  for (int i = 0; i < CARD_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card[i][j] != 0) {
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
      if (card[i][j] != 0) {
        count++;
      }
    }
    if (count == CARD_SIZE) {
      return 1;
    }
  }

  // Check for diagonal bingos
  int count1 = 0;
  int count2 = 0;
  for (int i = 0; i < CARD_SIZE; i++) {
    if (card[i][i] != 0) {
      count1++;
    }
    if (card[i][CARD_SIZE - i - 1] != 0) {
      count2++;
    }
  }
  if (count1 == CARD_SIZE || count2 == CARD_SIZE) {
    return 1;
  }

  // No bingo
  return 0;
}

// Play the bingo game
void play_bingo() {

  // Initialize the bingo card
  init_card();

  // Generate a random bingo card
  generate_card();

  // Print the bingo card
  printf("Your bingo card:\n");
  print_card();

  // Draw the bingo balls
  int balls[NUM_BALLS];
  for (int i = 0; i < NUM_BALLS; i++) {
    balls[i] = 0;
  }

  // Draw a random ball
  int ball;
  while (1) {
    ball = rand() % NUM_BALLS + 1;

    // Check if the ball has already been drawn
    if (balls[ball] == 0) {
      // If the ball has not been drawn, mark it as drawn
      balls[ball] = 1;

      // Check if the ball is on the bingo card
      for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
          if (card[i][j] == ball) {
            // If the ball is on the bingo card, mark it as called
            card[i][j] = -1;
          }
        }
      }

      // Check if the card has a bingo
      if (check_bingo()) {
        // If the card has a bingo, print the winning message and exit the game
        printf("You win!\n");
        return;
      }
    }
  }
}

int main() {
  // Play the bingo game
  play_bingo();

  return 0;
}