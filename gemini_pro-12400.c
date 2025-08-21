//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of rows and columns
#define NUM_ROWS 5
#define NUM_COLS 5

// Define the bingo card
int card[CARD_SIZE][CARD_SIZE];

// Define the bingo numbers
int numbers[75];

// Define the bingo caller
int caller;

// Define the bingo winner
int winner;

// Initialize the bingo card
void init_card() {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      card[i][j] = 0;
    }
  }
}

// Initialize the bingo numbers
void init_numbers() {
  for (int i = 0; i < 75; i++) {
    numbers[i] = i + 1;
  }
}

// Shuffle the bingo numbers
void shuffle_numbers() {
  for (int i = 0; i < 75; i++) {
    int j = rand() % 75;
    int temp = numbers[i];
    numbers[i] = numbers[j];
    numbers[j] = temp;
  }
}

// Call the next bingo number
int call_number() {
  caller = numbers[rand() % 75];
  return caller;
}

// Check if a number is on the card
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

// Mark a number on the card
void mark_card(int number) {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card[i][j] == number) {
        card[i][j] = -1;
      }
    }
  }
}

// Check if the card is a winner
int check_winner() {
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
    if (card[i][CARD_SIZE - 1 - i] == -1) {
      count2++;
    }
  }
  if (count2 == CARD_SIZE) {
    return 1;
  }

  return 0;
}

// Print the bingo card
void print_card() {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card[i][j] == -1) {
        printf(" X ");
      } else {
        printf(" %2d ", card[i][j]);
      }
    }
    printf("\n");
  }
}

// Play the bingo game
void play_bingo() {
  // Initialize the game
  init_card();
  init_numbers();
  shuffle_numbers();

  // Start the game
  while (!winner) {
    // Call the next number
    caller = call_number();

    // Check if the number is on the card
    if (check_card(caller)) {
      // Mark the number on the card
      mark_card(caller);

      // Check if the card is a winner
      winner = check_winner();
    }

    // Print the card
    print_card();

    // Sleep for 1 second
    sleep(1);
  }

  // Announce the winner
  printf("Congratulations! Player %d has won!\n", winner);
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play the bingo game
  play_bingo();

  return 0;
}