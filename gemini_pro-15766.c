//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of rows and columns in the bingo card
#define ROWS 5
#define COLS 5

// Define the number of balls to draw
#define NUM_BALLS 75

// Define the bingo card
int card[ROWS][COLS];

// Define the drawn balls
int drawn_balls[NUM_BALLS];

// Initialize the random number generator
void init_rng() {
  srand(time(NULL));
}

// Generate a random number between min and max
int rand_range(int min, int max) {
  return rand() % (max - min + 1) + min;
}

// Mark the number on the bingo card
void mark_number(int num) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (card[i][j] == num) {
        card[i][j] = -1;
      }
    }
  }
}

// Check if the bingo card has won
int check_win() {
  // Check rows
  for (int i = 0; i < ROWS; i++) {
    int count = 0;
    for (int j = 0; j < COLS; j++) {
      if (card[i][j] == -1) {
        count++;
      }
    }
    if (count == COLS) {
      return 1;
    }
  }

  // Check columns
  for (int j = 0; j < COLS; j++) {
    int count = 0;
    for (int i = 0; i < ROWS; i++) {
      if (card[i][j] == -1) {
        count++;
      }
    }
    if (count == ROWS) {
      return 1;
    }
  }

  // Check diagonals
  int count1 = 0;
  int count2 = 0;
  for (int i = 0; i < ROWS; i++) {
    if (card[i][i] == -1) {
      count1++;
    }
    if (card[i][ROWS - i - 1] == -1) {
      count2++;
    }
  }
  if (count1 == ROWS || count2 == ROWS) {
    return 1;
  }

  // No win
  return 0;
}

// Draw a ball and update the bingo card
void draw_ball(int *num) {
  // Generate a random number
  *num = rand_range(1, NUM_BALLS);

  // Mark the number on the bingo card
  mark_number(*num);

  // Check if the bingo card has won
  if (check_win()) {
    // Print the winning card
    printf("Winning card:\n");
    for (int i = 0; i < ROWS; i++) {
      for (int j = 0; j < COLS; j++) {
        printf("%d ", card[i][j]);
      }
      printf("\n");
    }

    // Print the drawn balls
    printf("Drawn balls:\n");
    for (int i = 0; i < NUM_BALLS; i++) {
      printf("%d ", drawn_balls[i]);
    }
    printf("\n");

    // Exit the program
    exit(0);
  }

  // Draw the next ball
  draw_ball(num);
}

// Initialize the bingo card
void init_card() {
  // Generate random numbers for the bingo card
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      card[i][j] = rand_range(1, NUM_BALLS);
    }
  }
}

// Print the bingo card
void print_card() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%d ", card[i][j]);
    }
    printf("\n");
  }
}

// Main function
int main() {
  // Initialize the random number generator
  init_rng();

  // Initialize the bingo card
  init_card();

  // Print the bingo card
  printf("Bingo card:\n");
  print_card();

  // Draw the first ball
  int num;
  draw_ball(&num);

  return 0;
}