//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of bingo balls
#define NUM_BALLS 75

// Create a bingo card
int card[CARD_SIZE][CARD_SIZE];

// Create an array to store the bingo balls
int balls[NUM_BALLS];

// Create a function to generate a random bingo card
void generate_card() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random number for each cell in the card
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      card[i][j] = rand() % NUM_BALLS + 1;
    }
  }
}

// Create a function to generate a random bingo ball
int generate_ball() {
  // Generate a random number between 1 and NUM_BALLS
  return rand() % NUM_BALLS + 1;
}

// Create a function to check if a bingo card has won
int check_card(int ball) {
  // Check each row and column for a winning combination
  for (int i = 0; i < CARD_SIZE; i++) {
    int row_count = 0;
    int column_count = 0;
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card[i][j] == ball) {
        row_count++;
      }
      if (card[j][i] == ball) {
        column_count++;
      }
    }
    if (row_count == CARD_SIZE || column_count == CARD_SIZE) {
      return 1;
    }
  }

  // Check the diagonals for a winning combination
  int diagonal1_count = 0;
  int diagonal2_count = 0;
  for (int i = 0; i < CARD_SIZE; i++) {
    if (card[i][i] == ball) {
      diagonal1_count++;
    }
    if (card[i][CARD_SIZE - i - 1] == ball) {
      diagonal2_count++;
    }
  }
  if (diagonal1_count == CARD_SIZE || diagonal2_count == CARD_SIZE) {
    return 1;
  }

  // No winning combination found
  return 0;
}

// Create a function to play a game of bingo
void play_bingo() {
  // Generate a bingo card
  generate_card();

  // Print the bingo card
  printf("Your bingo card:\n");
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      printf("%d ", card[i][j]);
    }
    printf("\n");
  }

  // Generate bingo balls until a winner is found
  int ball;
  int winner = 0;
  while (!winner) {
    // Generate a random bingo ball
    ball = generate_ball();

    // Print the bingo ball
    printf("Bingo ball: %d\n", ball);

    // Check each bingo card for a winning combination
    for (int i = 0; i < CARD_SIZE; i++) {
      if (check_card(ball)) {
        winner = 1;
        break;
      }
    }
  }

  // Print the winning message
  printf("Bingo! You won!\n");
}

// Main function
int main() {
  // Play a game of bingo
  play_bingo();

  return 0;
}