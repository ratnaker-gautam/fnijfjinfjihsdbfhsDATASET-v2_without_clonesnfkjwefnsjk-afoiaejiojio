//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: mathematical
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the bingo card.
const int CARD_SIZE = 5;

// Define the number of balls to draw.
const int NUM_BALLS = 75;

// Print a bingo card.
void print_card(int card[CARD_SIZE][CARD_SIZE]) {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      printf("%d ", card[i][j]);
    }
    printf("\n");
  }
}

// Check if a number is on a bingo card.
int check_card(int card[CARD_SIZE][CARD_SIZE], int num) {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card[i][j] == num) {
        return 1;
      }
    }
  }
  return 0;
}

// Check if a bingo card has won.
int check_win(int card[CARD_SIZE][CARD_SIZE]) {
  // Check if the card has a winning row.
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

  // Check if the card has a winning column.
  for (int j = 0; j < CARD_SIZE; j++) {
    int count = 0;
    for (int i = 0; i < CARD_SIZE; i++) {
      if (card[i][j] == -1) {
        count++;
      }
    }
    if (count == CARD_SIZE) {
      return 1;
    }
  }

  // Check if the card has a winning diagonal.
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

  // The card has not won.
  return 0;
}

// Generate a random bingo card.
void generate_card(int card[CARD_SIZE][CARD_SIZE]) {
  // Initialize the card with zeros.
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      card[i][j] = 0;
    }
  }

  // Generate a random number for each cell in the card.
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      int num = rand() % (NUM_BALLS + 1);
      while (card[i][j] == num) {
        num = rand() % (NUM_BALLS + 1);
      }
      card[i][j] = num;
    }
  }
}

// Play a game of bingo.
void play_bingo() {
  // Create a bingo card.
  int card[CARD_SIZE][CARD_SIZE];
  generate_card(card);

  // Draw balls until someone wins.
  int balls[NUM_BALLS];
  for (int i = 0; i < NUM_BALLS; i++) {
    balls[i] = 0;
  }
  int num_drawn = 0;
  while (1) {
    // Draw a ball.
    int num = rand() % (NUM_BALLS + 1);
    while (balls[num] == 1) {
      num = rand() % (NUM_BALLS + 1);
    }
    balls[num] = 1;

    // Check if the number is on the card.
    if (check_card(card, num)) {
      // Mark the number as drawn.
      for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
          if (card[i][j] == num) {
            card[i][j] = -1;
          }
        }
      }

      // Check if the card has won.
      if (check_win(card)) {
        // Print the winning card.
        print_card(card);

        // Exit the game.
        break;
      }
    }

    // Increment the number of balls drawn.
    num_drawn++;
  }

  // Print the number of balls drawn.
  printf("Number of balls drawn: %d\n", num_drawn);
}

// Main function.
int main() {
  // Initialize the random number generator.
  srand(time(NULL));

  // Play a game of bingo.
  play_bingo();

  return 0;
}