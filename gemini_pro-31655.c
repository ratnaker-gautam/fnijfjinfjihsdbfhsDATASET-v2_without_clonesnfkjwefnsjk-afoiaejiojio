//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: complete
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

  // Fill the card with random numbers
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      card[i][j] = rand() % NUM_BALLS + 1;
    }
  }
}

// Function to print the bingo card
void print_card() {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      printf("%d ", card[i][j]);
    }
    printf("\n");
  }
}

// Function to draw a ball
int draw_ball() {
  // Get a random number between 1 and NUM_BALLS
  int ball = rand() % NUM_BALLS + 1;

  // Return the ball
  return ball;
}

// Function to check if a ball is on the card
int check_card(int ball) {
  // Loop through the card to find the ball
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card[i][j] == ball) {
        // If the ball is found, return the index of the ball
        return i * CARD_SIZE + j;
      }
    }
  }

  // If the ball is not found, return -1
  return -1;
}

// Function to mark a ball on the card
void mark_card(int index) {
  // Get the row and column of the ball
  int row = index / CARD_SIZE;
  int col = index % CARD_SIZE;

  // Mark the ball on the card
  card[row][col] = -1;
}

// Function to check if the card has won
int check_win() {
  // Check if any row has all -1s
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

  // Check if any column has all -1s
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

  // Check if any diagonal has all -1s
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
    if (card[i][CARD_SIZE - i - 1] == -1) {
      count2++;
    }
  }
  if (count2 == CARD_SIZE) {
    return 1;
  }

  // If no winning condition is met, return 0
  return 0;
}

// Main function
int main() {
  // Initialize the bingo card
  init_card();

  // Print the bingo card
  printf("Your bingo card:\n");
  print_card();

  // Draw balls until someone wins
  int winner = 0;
  while (!winner) {
    // Draw a ball
    int ball = draw_ball();

    // Check if the ball is on the card
    int index = check_card(ball);

    // If the ball is on the card, mark it
    if (index != -1) {
      mark_card(index);

      // Print the ball that was drawn
      printf("Ball drawn: %d\n", ball);

      // Check if the card has won
      winner = check_win();
    }
  }

  // Print the winning card
  printf("Winning card:\n");
  print_card();

  return 0;
}