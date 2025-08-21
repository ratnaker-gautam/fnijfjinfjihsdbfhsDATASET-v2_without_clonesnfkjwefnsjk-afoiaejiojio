//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: interoperable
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
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      card[i][j] = 0;
    }
  }
}

// Function to generate a random number
int get_random_number(int min, int max) {
  return rand() % (max - min + 1) + min;
}

// Function to generate the bingo balls
void generate_balls() {
  for (int i = 0; i < NUM_BALLS; i++) {
    balls[i] = get_random_number(1, NUM_BALLS);
  }
}

// Function to mark the bingo card
void mark_card(int ball) {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card[i][j] == ball) {
        card[i][j] = -1;
      }
    }
  }
}

// Function to check if the bingo card has won
int check_card() {
  // Check rows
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

  // Check columns
  for (int i = 0; i < CARD_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card[j][i] == -1) {
        count++;
      }
    }
    if (count == CARD_SIZE) {
      return 1;
    }
  }

  // Check diagonals
  int count1 = 0;
  for (int i = 0; i < CARD_SIZE; i++) {
    if (card[i][i] == -1) {
      count1++;
    }
  }
  if (count1 == CARD_SIZE) {
    return 1;
  }

  int count2 = 0;
  for (int i = 0; i < CARD_SIZE; i++) {
    if (card[i][CARD_SIZE - 1 - i] == -1) {
      count2++;
    }
  }
  if (count2 == CARD_SIZE) {
    return 1;
  }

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

  // Generate the bingo balls
  generate_balls();

  // Draw the bingo balls
  for (int i = 0; i < NUM_BALLS; i++) {
    // Get the next ball
    int ball = balls[i];

    // Mark the bingo card
    mark_card(ball);

    // Print the bingo card
    print_card();

    // Check if the bingo card has won
    if (check_card()) {
      printf("Bingo!\n");
      break;
    }
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play the bingo game
  play_bingo();

  return 0;
}