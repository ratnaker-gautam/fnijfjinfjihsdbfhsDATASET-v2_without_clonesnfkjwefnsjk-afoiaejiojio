//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of bingo calls
#define NUM_CALLS 75

// Define the bingo card
int card[CARD_SIZE][CARD_SIZE];

// Define the bingo call history
int calls[NUM_CALLS];

// Initialize the random number generator
void init_rand() {
  srand(time(NULL));
}

// Generate a random bingo card
void generate_card() {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      card[i][j] = rand() % 100;
    }
  }
}

// Print the bingo card
void print_card() {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      printf("%d ", card[i][j]);
    }
    printf("\n");
  }
}

// Generate a random bingo call
int generate_call() {
  return rand() % 100;
}

// Print the bingo call history
void print_calls() {
  for (int i = 0; i < NUM_CALLS; i++) {
    printf("%d ", calls[i]);
  }
  printf("\n");
}

// Check if a number is on the bingo card
int check_card(int num) {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card[i][j] == num) {
        return 1;
      }
    }
  }
  return 0;
}

// Check if the player has won
int check_win() {
  // Check for horizontal wins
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

  // Check for vertical wins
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

  // Check for diagonal wins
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

  // No win
  return 0;
}

// Play the bingo game
void play_bingo() {
  // Initialize the bingo card
  generate_card();

  // Print the bingo card
  printf("Your bingo card:\n");
  print_card();

  // Initialize the bingo call history
  for (int i = 0; i < NUM_CALLS; i++) {
    calls[i] = -1;
  }

  // Play the bingo game
  int call_count = 0;
  while (call_count < NUM_CALLS) {
    // Generate a random bingo call
    int call = generate_call();

    // Check if the number is on the bingo card
    if (check_card(call)) {
      // Mark the number on the bingo card
      for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
          if (card[i][j] == call) {
            card[i][j] = -1;
          }
        }
      }

      // Print the bingo call history
      printf("Bingo call history:\n");
      print_calls();

      // Check if the player has won
      if (check_win()) {
        printf("You won!\n");
        break;
      }
    }

    // Increment the call count
    call_count++;
  }

  // Check if the player lost
  if (call_count == NUM_CALLS) {
    printf("You lost!\n");
  }
}

// Main function
int main() {
  // Initialize the random number generator
  init_rand();

  // Play the bingo game
  play_bingo();

  return 0;
}