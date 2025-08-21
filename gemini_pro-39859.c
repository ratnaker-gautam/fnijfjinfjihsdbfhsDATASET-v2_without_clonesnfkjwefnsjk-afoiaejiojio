//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of balls in the bingo game
#define NUM_BALLS 75

// Create a bingo card
int card[CARD_SIZE][CARD_SIZE];

// Create an array to store the balls that have been drawn
int drawn_balls[NUM_BALLS];

// Create a function to initialize the bingo card
void init_card() {
  // Set all the values in the card to 0
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      card[i][j] = 0;
    }
  }

  // Generate a random number for each cell in the card
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      card[i][j] = rand() % NUM_BALLS + 1;
    }
  }
}

// Create a function to draw a ball
int draw_ball() {
  // Generate a random number between 1 and NUM_BALLS
  int ball = rand() % NUM_BALLS + 1;

  // Check if the ball has already been drawn
  for (int i = 0; i < NUM_BALLS; i++) {
    if (drawn_balls[i] == ball) {
      // The ball has already been drawn, so draw a new ball
      return draw_ball();
    }
  }

  // The ball has not been drawn, so add it to the array of drawn balls and return it
  drawn_balls[NUM_BALLS] = ball;
  return ball;
}

// Create a function to check if a card has won
int check_card(int card[CARD_SIZE][CARD_SIZE], int drawn_balls[NUM_BALLS]) {
  // Check if all the numbers in a row have been drawn
  for (int i = 0; i < CARD_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < CARD_SIZE; j++) {
      for (int k = 0; k < NUM_BALLS; k++) {
        if (card[i][j] == drawn_balls[k]) {
          count++;
        }
      }
    }
    if (count == CARD_SIZE) {
      return 1;
    }
  }

  // Check if all the numbers in a column have been drawn
  for (int i = 0; i < CARD_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < CARD_SIZE; j++) {
      for (int k = 0; k < NUM_BALLS; k++) {
        if (card[j][i] == drawn_balls[k]) {
          count++;
        }
      }
    }
    if (count == CARD_SIZE) {
      return 1;
    }
  }

  // Check if all the numbers in the diagonal have been drawn
  int count = 0;
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int k = 0; k < NUM_BALLS; k++) {
      if (card[i][i] == drawn_balls[k]) {
        count++;
      }
    }
  }
  if (count == CARD_SIZE) {
    return 1;
  }

  // Check if all the numbers in the reverse diagonal have been drawn
  count = 0;
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int k = 0; k < NUM_BALLS; k++) {
      if (card[i][CARD_SIZE - i - 1] == drawn_balls[k]) {
        count++;
      }
    }
  }
  if (count == CARD_SIZE) {
    return 1;
  }

  // No winning combination has been found
  return 0;
}

// Create a function to print the bingo card
void print_card(int card[CARD_SIZE][CARD_SIZE]) {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      printf("%d ", card[i][j]);
    }
    printf("\n");
  }
}

// Create a function to play the bingo game
void play_bingo() {
  // Initialize the bingo card
  init_card();

  // Print the bingo card
  printf("Your bingo card:\n");
  print_card(card);

  // Draw balls until someone wins
  int winner = 0;
  while (!winner) {
    // Draw a ball
    int ball = draw_ball();

    // Print the ball that was drawn
    printf("Ball drawn: %d\n", ball);

    // Check if the card has won
    winner = check_card(card, drawn_balls);
  }

  // Print the winning card
  printf("Winning card:\n");
  print_card(card);
}

int main() {
  // Set the random seed
  srand(time(NULL));

  // Play the bingo game
  play_bingo();

  return 0;
}