//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: thoughtful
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

// Define the function to initialize the bingo card
void initialize_card() {
  // Loop through each row of the card
  for (int i = 0; i < CARD_SIZE; i++) {
    // Loop through each column of the card
    for (int j = 0; j < CARD_SIZE; j++) {
      // Generate a random number between 1 and 75
      int number = rand() % 75 + 1;

      // Check if the number is already on the card
      while (card[i][j] == number) {
        // If the number is already on the card, generate a new number
        number = rand() % 75 + 1;
      }

      // Set the number on the card
      card[i][j] = number;
    }
  }
}

// Define the function to initialize the array of balls
void initialize_balls() {
  // Loop through each ball
  for (int i = 0; i < NUM_BALLS; i++) {
    // Set the ball to the value of i + 1
    balls[i] = i + 1;
  }
}

// Define the function to shuffle the array of balls
void shuffle_balls() {
  // Loop through each ball
  for (int i = 0; i < NUM_BALLS; i++) {
    // Generate a random index
    int index = rand() % NUM_BALLS;

    // Swap the ball at the current index with the ball at the random index
    int temp = balls[i];
    balls[i] = balls[index];
    balls[index] = temp;
  }
}

// Define the function to draw a ball
int draw_ball() {
  // Get the first ball in the array
  int ball = balls[0];

  // Shift the array of balls to the left
  for (int i = 0; i < NUM_BALLS - 1; i++) {
    balls[i] = balls[i + 1];
  }

  // Return the ball
  return ball;
}

// Define the function to check if the card has a winning pattern
int check_card_for_win() {
  // Check for horizontal wins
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

  // Check for vertical wins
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

  // Check for diagonal wins
  int count1 = 0;
  for (int i = 0; i < CARD_SIZE; i++) {
    if (card[i][i] == -1) {
      count1++;
    }
  }

  int count2 = 0;
  for (int i = 0; i < CARD_SIZE; i++) {
    if (card[i][CARD_SIZE - 1 - i] == -1) {
      count2++;
    }
  }

  if (count1 == CARD_SIZE || count2 == CARD_SIZE) {
    return 1;
  }

  // No winning pattern found
  return 0;
}

// Define the function to play the game
void play_game() {
  // Initialize the bingo card
  initialize_card();

  // Initialize the array of balls
  initialize_balls();

  // Shuffle the array of balls
  shuffle_balls();

  // Draw balls until a winning pattern is found
  int winning_ball = -1;
  while (!check_card_for_win()) {
    // Draw a ball
    winning_ball = draw_ball();

    // Mark the ball on the card
    for (int i = 0; i < CARD_SIZE; i++) {
      for (int j = 0; j < CARD_SIZE; j++) {
        if (card[i][j] == winning_ball) {
          card[i][j] = -1;
        }
      }
    }
  }

  // Print the winning ball
  printf("Winning ball: %d\n", winning_ball);

  // Print the winning card
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      printf("%d ", card[i][j]);
    }
    printf("\n");
  }
}

// Define the main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play the game
  play_game();

  return 0;
}