//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of balls to draw
#define NUM_BALLS 75

// Declare the bingo card
int card[CARD_SIZE][CARD_SIZE];

// Declare the array of balls
int balls[NUM_BALLS];

// Declare the array of drawn balls
int drawn_balls[NUM_BALLS];

// Function to generate a random number between 1 and 75
int get_random_number() {
  return (rand() % 75) + 1;
}

// Function to generate the bingo card
void generate_card() {
  int i, j, k, l;

  // Loop through each row of the card
  for (i = 0; i < CARD_SIZE; i++) {
    // Loop through each column of the card
    for (j = 0; j < CARD_SIZE; j++) {
      // Generate a random number between 1 and 75
      k = get_random_number();

      // Check if the number is already on the card
      while (card[i][j] == k) {
        k = get_random_number();
      }

      // Assign the number to the card
      card[i][j] = k;
    }
  }
}

// Function to print the bingo card
void print_card() {
  int i, j;

  // Loop through each row of the card
  for (i = 0; i < CARD_SIZE; i++) {
    // Loop through each column of the card
    for (j = 0; j < CARD_SIZE; j++) {
      // Print the number
      printf("%2d ", card[i][j]);
    }

    // Print a newline
    printf("\n");
  }
}

// Function to load the balls into the array
void load_balls() {
  int i;

  // Loop through each ball
  for (i = 0; i < NUM_BALLS; i++) {
    // Assign the ball to the array
    balls[i] = i + 1;
  }
}

// Function to draw a ball
int draw_ball() {
  int i, j;

  // Generate a random number between 0 and 74
  i = rand() % 75;

  // Swap the ball with the last ball in the array
  j = balls[i];
  balls[i] = balls[NUM_BALLS - 1];
  balls[NUM_BALLS - 1] = j;

  // Return the ball
  return balls[NUM_BALLS - 1];
}

// Function to check if a card has won
int check_card() {
  int i, j, k, l;

  // Loop through each row of the card
  for (i = 0; i < CARD_SIZE; i++) {
    // Check if all the numbers in the row have been drawn
    for (j = 0; j < CARD_SIZE; j++) {
      k = card[i][j];

      // Check if the number has been drawn
      for (l = 0; l < NUM_BALLS; l++) {
        if (drawn_balls[l] == k) {
          break;
        }
      }

      // If the number has not been drawn, break out of the loop
      if (l == NUM_BALLS) {
        break;
      }
    }

    // If all the numbers in the row have been drawn, return true
    if (j == CARD_SIZE) {
      return 1;
    }
  }

  // Loop through each column of the card
  for (i = 0; i < CARD_SIZE; i++) {
    // Check if all the numbers in the column have been drawn
    for (j = 0; j < CARD_SIZE; j++) {
      k = card[j][i];

      // Check if the number has been drawn
      for (l = 0; l < NUM_BALLS; l++) {
        if (drawn_balls[l] == k) {
          break;
        }
      }

      // If the number has not been drawn, break out of the loop
      if (l == NUM_BALLS) {
        break;
      }
    }

    // If all the numbers in the column have been drawn, return true
    if (j == CARD_SIZE) {
      return 1;
    }
  }

  // Loop through each diagonal of the card
  for (i = 0; i < CARD_SIZE; i++) {
    // Check if all the numbers in the diagonal have been drawn
    for (j = 0; j < CARD_SIZE; j++) {
      k = card[i][j];

      // Check if the number has been drawn
      for (l = 0; l < NUM_BALLS; l++) {
        if (drawn_balls[l] == k) {
          break;
        }
      }

      // If the number has not been drawn, break out of the loop
      if (l == NUM_BALLS) {
        break;
      }
    }

    // If all the numbers in the diagonal have been drawn, return true
    if (j == CARD_SIZE) {
      return 1;
    }
  }

  // Return false if no winning combination has been found
  return 0;
}

// Main function
int main() {
  int i, j, k, l;

  // Initialize the random seed
  srand(time(NULL));

  // Generate the bingo card
  generate_card();

  // Print the bingo card
  printf("Bingo Card:\n");
  print_card();

  // Load the balls into the array
  load_balls();

  // Draw balls until a winner is found
  while (1) {
    // Draw a ball
    i = draw_ball();

    // Add the ball to the array of drawn balls
    drawn_balls[k++] = i;

    // Check if a card has won
    j = check_card();

    // If a card has won, print the winning card and exit the loop
    if (j) {
      printf("Winning Card:\n");
      print_card();
      break;
    }

    // Print the balls that have been drawn
    printf("Drawn Balls: ");
    for (l = 0; l < k; l++) {
      printf("%2d ", drawn_balls[l]);
    }

    // Print a newline
    printf("\n");
  }

  return 0;
}