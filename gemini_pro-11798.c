//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5

// Bingo card
int card[BINGO_SIZE][BINGO_SIZE];

// Array of called numbers
int called[BINGO_SIZE * BINGO_SIZE];

// Number of called numbers
int called_count;

// Function to initialize the bingo card
void init_card() {
  // Seed the random number generator
  srand(time(NULL));

  // Fill the card with random numbers
  for (int i = 0; i < BINGO_SIZE; i++) {
    for (int j = 0; j < BINGO_SIZE; j++) {
      card[i][j] = rand() % (BINGO_SIZE * BINGO_SIZE) + 1;
    }
  }
}

// Function to print the bingo card
void print_card() {
  for (int i = 0; i < BINGO_SIZE; i++) {
    for (int j = 0; j < BINGO_SIZE; j++) {
      printf("%2d ", card[i][j]);
    }
    printf("\n");
  }
}

// Function to call a number
int call_number() {
  // Generate a random number
  int number = rand() % (BINGO_SIZE * BINGO_SIZE) + 1;

  // Check if the number has already been called
  for (int i = 0; i < called_count; i++) {
    if (number == called[i]) {
      return call_number();
    }
  }

  // Add the number to the array of called numbers
  called[called_count++] = number;

  // Return the number
  return number;
}

// Function to check if a player has won
int check_win() {
  // Check rows
  for (int i = 0; i < BINGO_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < BINGO_SIZE; j++) {
      for (int k = 0; k < called_count; k++) {
        if (card[i][j] == called[k]) {
          count++;
          break;
        }
      }
    }
    if (count == BINGO_SIZE) {
      return 1;
    }
  }

  // Check columns
  for (int j = 0; j < BINGO_SIZE; j++) {
    int count = 0;
    for (int i = 0; i < BINGO_SIZE; i++) {
      for (int k = 0; k < called_count; k++) {
        if (card[i][j] == called[k]) {
          count++;
          break;
        }
      }
    }
    if (count == BINGO_SIZE) {
      return 1;
    }
  }

  // Check diagonals
  int count1 = 0;
  int count2 = 0;
  for (int i = 0; i < BINGO_SIZE; i++) {
    for (int k = 0; k < called_count; k++) {
      if (card[i][i] == called[k]) {
        count1++;
      }
      if (card[i][BINGO_SIZE - 1 - i] == called[k]) {
        count2++;
      }
    }
  }
  if (count1 == BINGO_SIZE || count2 == BINGO_SIZE) {
    return 1;
  }

  // No winner yet
  return 0;
}

// Main function
int main() {
  // Initialize the bingo card
  init_card();

  // Print the bingo card
  printf("Bingo card:\n");
  print_card();

  // Main game loop
  while (1) {
    // Call a number
    int number = call_number();

    // Print the called number
    printf("Called number: %d\n", number);

    // Check if a player has won
    int win = check_win();

    // If a player has won, print a message and exit the loop
    if (win) {
      printf("BINGO! You win!\n");
      break;
    }
  }

  return 0;
}