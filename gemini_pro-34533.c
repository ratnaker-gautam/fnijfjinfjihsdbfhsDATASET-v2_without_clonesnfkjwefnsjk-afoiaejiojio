//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: standalone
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

// Define the array of marked balls
int marked[NUM_BALLS];

// Function to initialize the bingo card
void init_card() {
  // Loop through the rows and columns of the card
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      // Generate a random number between 1 and 75
      int num = rand() % 75 + 1;

      // Check if the number is already on the card
      while (card[i][j] == num) {
        num = rand() % 75 + 1;
      }

      // Set the card number
      card[i][j] = num;
    }
  }
}

// Function to initialize the array of balls
void init_balls() {
  // Loop through the balls
  for (int i = 0; i < NUM_BALLS; i++) {
    // Set the ball number
    balls[i] = i + 1;
  }
}

// Function to mark a ball
void mark_ball(int ball) {
  // Set the marked ball to true
  marked[ball] = 1;
}

// Function to check if a card has won
int check_card() {
  // Loop through the rows and columns of the card
  for (int i = 0; i < CARD_SIZE; i++) {
    // Check if the row has won
    int row_win = 1;
    for (int j = 0; j < CARD_SIZE; j++) {
      if (!marked[card[i][j]]) {
        row_win = 0;
        break;
      }
    }

    // Check if the column has won
    int col_win = 1;
    for (int j = 0; j < CARD_SIZE; j++) {
      if (!marked[card[j][i]]) {
        col_win = 0;
        break;
      }
    }

    // Check if the diagonal has won
    int diag_win = 1;
    for (int j = 0; j < CARD_SIZE; j++) {
      if (!marked[card[j][j]]) {
        diag_win = 0;
        break;
      }
    }

    // Check if the anti-diagonal has won
    int anti_diag_win = 1;
    for (int j = 0; j < CARD_SIZE; j++) {
      if (!marked[card[j][CARD_SIZE - j - 1]]) {
        anti_diag_win = 0;
        break;
      }
    }

    // If any of the rows, columns, diagonals, or anti-diagonals have won, return true
    if (row_win || col_win || diag_win || anti_diag_win) {
      return 1;
    }
  }

  // If none of the rows, columns, diagonals, or anti-diagonals have won, return false
  return 0;
}

// Function to play the bingo game
void play_bingo() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the bingo card and the array of balls
  init_card();
  init_balls();

  // Loop until a card has won
  while (!check_card()) {
    // Draw a ball
    int ball = rand() % NUM_BALLS;

    // Mark the ball
    mark_ball(ball);

    // Print the ball
    printf("Ball: %d\n", ball);
  }

  // Print the winning card
  printf("Winning card:\n");
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      printf("%d ", card[i][j]);
    }
    printf("\n");
  }
}

// Main function
int main() {
  // Play the bingo game
  play_bingo();

  return 0;
}