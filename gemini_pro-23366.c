//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the bingo card
#define CARD_SIZE 5

// Define the number of rows and columns in the bingo card
#define ROWS 5
#define COLS 5

// Define the number of balls to draw
#define NUM_BALLS 75

// Define the bingo card
int card[CARD_SIZE][CARD_SIZE];

// Define the drawn balls
int balls[NUM_BALLS];

// Function to initialize the bingo card
void init_card() {
  // Initialize the bingo card to 0
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      card[i][j] = 0;
    }
  }

  // Fill the bingo card with random numbers
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      int num = (rand() % 15) + 1;
      card[i][j] = num;
    }
  }
}

// Function to draw a ball
int draw_ball() {
  // Generate a random number between 1 and 75
  int num = (rand() % NUM_BALLS) + 1;

  // Return the drawn ball
  return num;
}

// Function to check if a ball is on the bingo card
int check_ball(int ball) {
  // Iterate over the bingo card
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      // If the ball is on the bingo card, return 1
      if (card[i][j] == ball) {
        return 1;
      }
    }
  }

  // If the ball is not on the bingo card, return 0
  return 0;
}

// Function to check if the bingo card has won
int check_win() {
  // Check if any of the rows have won
  for (int i = 0; i < CARD_SIZE; i++) {
    int sum = 0;
    for (int j = 0; j < CARD_SIZE; j++) {
      sum += card[i][j];
    }
    if (sum == NUM_BALLS) {
      return 1;
    }
  }

  // Check if any of the columns have won
  for (int i = 0; i < CARD_SIZE; i++) {
    int sum = 0;
    for (int j = 0; j < CARD_SIZE; j++) {
      sum += card[j][i];
    }
    if (sum == NUM_BALLS) {
      return 1;
    }
  }

  // Check if any of the diagonals have won
  int sum1 = 0;
  for (int i = 0; i < CARD_SIZE; i++) {
    sum1 += card[i][i];
  }
  if (sum1 == NUM_BALLS) {
    return 1;
  }

  int sum2 = 0;
  for (int i = 0; i < CARD_SIZE; i++) {
    sum2 += card[i][CARD_SIZE - 1 - i];
  }
  if (sum2 == NUM_BALLS) {
    return 1;
  }

  // If none of the rows, columns, or diagonals have won, return 0
  return 0;
}

// Function to print the bingo card
void print_card() {
  // Iterate over the bingo card
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      // Print the number on the bingo card
      printf("%d ", card[i][j]);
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

  // Draw balls until the bingo card has won
  int num_balls = 0;
  while (!check_win()) {
    // Draw a ball
    int ball = draw_ball();

    // Check if the ball is on the bingo card
    if (check_ball(ball)) {
      // Mark the ball on the bingo card
      for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
          if (card[i][j] == ball) {
            card[i][j] = -1;
          }
        }
      }

      // Print the drawn ball
      printf("Drawn ball: %d\n", ball);

      // Print the bingo card
      print_card();

      // Increment the number of balls drawn
      num_balls++;
    }
  }

  // Print the winning message
  printf("BINGO! You won in %d balls!\n", num_balls);
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play the bingo game
  play_bingo();

  return 0;
}