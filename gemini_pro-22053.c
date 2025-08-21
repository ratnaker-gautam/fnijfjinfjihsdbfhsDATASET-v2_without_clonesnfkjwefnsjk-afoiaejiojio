//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of bingo balls
#define BALL_COUNT 75

// Define the bingo card
int card[CARD_SIZE][CARD_SIZE];

// Define the bingo balls
int balls[BALL_COUNT];

// Define the bingo caller
int caller;

// Initialize the bingo card
void init_card() {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      card[i][j] = 0;
    }
  }
}

// Initialize the bingo balls
void init_balls() {
  for (int i = 0; i < BALL_COUNT; i++) {
    balls[i] = i + 1;
  }
}

// Shuffle the bingo balls
void shuffle_balls() {
  for (int i = 0; i < BALL_COUNT; i++) {
    int j = rand() % BALL_COUNT;
    int temp = balls[i];
    balls[i] = balls[j];
    balls[j] = temp;
  }
}

// Call the next bingo ball
int call_ball() {
  caller++;
  return balls[caller - 1];
}

// Check if the number is on the card
int check_card(int number) {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card[i][j] == number) {
        return 1;
      }
    }
  }
  return 0;
}

// Mark the number on the card
void mark_card(int number) {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card[i][j] == number) {
        card[i][j] = -1;
      }
    }
  }
}

// Check if the card has a bingo
int check_bingo() {
  // Check rows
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

  // Check columns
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

  // Check diagonals
  int count = 0;
  for (int i = 0; i < CARD_SIZE; i++) {
    if (card[i][i] == -1) {
      count++;
    }
  }
  if (count == CARD_SIZE) {
    return 1;
  }

  count = 0;
  for (int i = 0; i < CARD_SIZE; i++) {
    if (card[i][CARD_SIZE - i - 1] == -1) {
      count++;
    }
  }
  if (count == CARD_SIZE) {
    return 1;
  }

  return 0;
}

// Print the bingo card
void print_card() {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card[i][j] == -1) {
        printf("X ");
      } else {
        printf("%2d ", card[i][j]);
      }
    }
    printf("\n");
  }
}

// Play the bingo game
void play_bingo() {
  // Initialize the game
  init_card();
  init_balls();
  shuffle_balls();
  caller = 0;

  // Play the game
  while (!check_bingo()) {
    // Call the next bingo ball
    int number = call_ball();

    // Check if the number is on the card
    if (check_card(number)) {
      // Mark the number on the card
      mark_card(number);

      // Print the updated card
      print_card();
    }
  }

  // Print the winning card
  print_card();

  // Print the winning message
  printf("Bingo!\n");
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play the bingo game
  play_bingo();

  return 0;
}