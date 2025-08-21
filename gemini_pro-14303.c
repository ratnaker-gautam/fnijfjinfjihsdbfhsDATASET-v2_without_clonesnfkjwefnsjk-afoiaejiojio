//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of rows and columns in the bingo card
#define NUM_ROWS 5
#define NUM_COLS 5

// Define the maximum number of balls to draw
#define MAX_BALLS 75

// Create a bingo card
int card[CARD_SIZE][CARD_SIZE];

// Create an array to store the balls drawn
int balls[MAX_BALLS];

// Create a function to generate a random bingo card
void generate_card() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random number for each cell in the bingo card
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      card[i][j] = rand() % 75 + 1;
    }
  }
}

// Create a function to draw a random ball
int draw_ball() {
  // Generate a random number between 1 and 75
  int ball = rand() % 75 + 1;

  // Return the ball
  return ball;
}

// Create a function to check if a ball is on the bingo card
int check_ball(int ball) {
  // Loop through each cell in the bingo card
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      // If the ball is found on the bingo card, return 1
      if (card[i][j] == ball) {
        return 1;
      }
    }
  }

  // If the ball is not found on the bingo card, return 0
  return 0;
}

// Create a function to play a game of bingo
void play_bingo() {
  // Generate a bingo card
  generate_card();

  // Loop until a winner is found
  while (1) {
    // Draw a ball
    int ball = draw_ball();

    // Check if the ball is on the bingo card
    int found = check_ball(ball);

    // If the ball is on the bingo card, print the ball and the bingo card
    if (found) {
      printf("Ball: %d\n", ball);
      for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
          printf("%d ", card[i][j]);
        }
        printf("\n");
      }
    }

    // Check if the player has won
    int won = check_win();

    // If the player has won, print a message and exit the loop
    if (won) {
      printf("You won!\n");
      break;
    }
  }
}

// Create a function to check if a player has won
int check_win() {
  // Loop through each row in the bingo card
  for (int i = 0; i < CARD_SIZE; i++) {
    // If all the cells in a row are marked, the player has won
    int all_marked = 1;
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card[i][j] != -1) {
        all_marked = 0;
      }
    }
    if (all_marked) {
      return 1;
    }
  }

  // Loop through each column in the bingo card
  for (int j = 0; j < CARD_SIZE; j++) {
    // If all the cells in a column are marked, the player has won
    int all_marked = 1;
    for (int i = 0; i < CARD_SIZE; i++) {
      if (card[i][j] != -1) {
        all_marked = 0;
      }
    }
    if (all_marked) {
      return 1;
    }
  }

  // Loop through each diagonal in the bingo card
  int all_marked = 1;
  for (int i = 0; i < CARD_SIZE; i++) {
    if (card[i][i] != -1) {
      all_marked = 0;
    }
  }
  if (all_marked) {
    return 1;
  }

  all_marked = 1;
  for (int i = 0, j = CARD_SIZE - 1; i < CARD_SIZE, j >= 0; i++, j--) {
    if (card[i][j] != -1) {
      all_marked = 0;
    }
  }
  if (all_marked) {
    return 1;
  }

  // If the player has not won, return 0
  return 0;
}

// Main function
int main() {
  // Play a game of bingo
  play_bingo();

  return 0;
}