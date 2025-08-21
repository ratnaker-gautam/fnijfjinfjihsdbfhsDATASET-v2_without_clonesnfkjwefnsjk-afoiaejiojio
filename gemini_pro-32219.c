//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of balls to draw
#define NUM_BALLS 75

// Create a bingo card
int card[CARD_SIZE][CARD_SIZE];

// Create an array to store the drawn balls
int drawn_balls[NUM_BALLS];

// Create a function to generate a random bingo card
void generate_card() {
  // Loop through each row and column of the card
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      // Generate a random number between 1 and 75
      int num = rand() % 75 + 1;

      // Check if the number is already on the card
      while (card[i][j] == num) {
        // If the number is already on the card, generate a new number
        num = rand() % 75 + 1;
      }

      // Set the number on the card
      card[i][j] = num;
    }
  }
}

// Create a function to draw a ball
int draw_ball() {
  // Generate a random number between 1 and 75
  int ball = rand() % 75 + 1;

  // Check if the ball has already been drawn
  while (drawn_balls[ball] == 1) {
    // If the ball has already been drawn, generate a new ball
    ball = rand() % 75 + 1;
  }

  // Set the ball as drawn
  drawn_balls[ball] = 1;

  // Return the ball
  return ball;
}

// Create a function to check if a card has won
int check_card(int card[CARD_SIZE][CARD_SIZE]) {
  // Loop through each row and column of the card
  for (int i = 0; i < CARD_SIZE; i++) {
    // Check if the row or column is all marked
    if (card[i][0] == -1 && card[i][1] == -1 && card[i][2] == -1 && card[i][3] == -1 && card[i][4] == -1) {
      return 1;
    }
    if (card[0][i] == -1 && card[1][i] == -1 && card[2][i] == -1 && card[3][i] == -1 && card[4][i] == -1) {
      return 1;
    }
  }

  // Check if the diagonals are all marked
  if (card[0][0] == -1 && card[1][1] == -1 && card[2][2] == -1 && card[3][3] == -1 && card[4][4] == -1) {
    return 1;
  }
  if (card[0][4] == -1 && card[1][3] == -1 && card[2][2] == -1 && card[3][1] == -1 && card[4][0] == -1) {
    return 1;
  }

  // Return 0 if the card has not won
  return 0;
}

// Create a function to play the bingo game
void play_bingo() {
  // Generate a bingo card
  generate_card();

  // Draw balls until a card wins
  int ball_count = 0;
  while (1) {
    // Draw a ball
    int ball = draw_ball();

    // Print the ball
    printf("Ball %d: %d\n", ball_count + 1, ball);

    // Mark the ball on the card
    for (int i = 0; i < CARD_SIZE; i++) {
      for (int j = 0; j < CARD_SIZE; j++) {
        if (card[i][j] == ball) {
          card[i][j] = -1;
        }
      }
    }

    // Check if a card has won
    if (check_card(card)) {
      // Print the winning card
      printf("Winning card:\n");
      for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
          printf("%d  ", card[i][j]);
        }
        printf("\n");
      }

      // Print the number of balls drawn
      printf("Number of balls drawn: %d\n", ball_count);

      // Exit the game
      break;
    }

    // Increment the ball count
    ball_count++;
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play the bingo game
  play_bingo();

  return 0;
}