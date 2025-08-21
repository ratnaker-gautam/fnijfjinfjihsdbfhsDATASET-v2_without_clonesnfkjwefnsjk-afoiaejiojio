//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the bingo card
#define CARD_SIZE 5

// Define the number of numbers to draw
#define NUM_DRAWS 75

// Define the bingo card
int card[CARD_SIZE][CARD_SIZE];

// Function to generate a random number
int get_random_number(int min, int max) {
  return rand() % (max - min + 1) + min;
}

// Function to fill the bingo card with random numbers
void fill_card() {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      card[i][j] = get_random_number(1, NUM_DRAWS);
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

// Function to check if the bingo card has won
int check_win() {
  // Check rows
  for (int i = 0; i < CARD_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card[i][j] == 0) {
        count++;
      }
    }
    if (count == CARD_SIZE) {
      return 1;
    }
  }

  // Check columns
  for (int j = 0; j < CARD_SIZE; j++) {
    int count = 0;
    for (int i = 0; i < CARD_SIZE; i++) {
      if (card[i][j] == 0) {
        count++;
      }
    }
    if (count == CARD_SIZE) {
      return 1;
    }
  }

  // Check diagonals
  int count1 = 0;
  int count2 = 0;
  for (int i = 0; i < CARD_SIZE; i++) {
    if (card[i][i] == 0) {
      count1++;
    }
    if (card[i][CARD_SIZE - i - 1] == 0) {
      count2++;
    }
  }
  if (count1 == CARD_SIZE || count2 == CARD_SIZE) {
    return 1;
  }

  // No win
  return 0;
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a bingo card
  fill_card();

  // Print the bingo card
  print_card();

  // Draw numbers until the bingo card wins
  int draws = 0;
  while (!check_win()) {
    // Draw a random number
    int number = get_random_number(1, NUM_DRAWS);

    // Mark the number on the bingo card
    for (int i = 0; i < CARD_SIZE; i++) {
      for (int j = 0; j < CARD_SIZE; j++) {
        if (card[i][j] == number) {
          card[i][j] = 0;
        }
      }
    }

    // Print the bingo card
    print_card();

    // Increment the number of draws
    draws++;
  }

  // Print the number of draws it took to win
  printf("You won in %d draws!\n", draws);

  return 0;
}