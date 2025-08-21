//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BINGO_NUMS 75
#define NUM_BINGO_NUMS_PER_ROW 5

// Function to generate a random bingo number
int generate_bingo_number() {
  return rand() % NUM_BINGO_NUMS + 1;
}

// Function to print a bingo card
void print_bingo_card(int *card) {
  for (int i = 0; i < NUM_BINGO_NUMS_PER_ROW; i++) {
    for (int j = 0; j < NUM_BINGO_NUMS_PER_ROW; j++) {
      printf("%2d ", card[i * NUM_BINGO_NUMS_PER_ROW + j]);
    }
    printf("\n");
  }
}

// Function to check if a bingo card has won
int check_bingo_card(int *card, int *called_numbers) {
  // Check rows
  for (int i = 0; i < NUM_BINGO_NUMS_PER_ROW; i++) {
    int count = 0;
    for (int j = 0; j < NUM_BINGO_NUMS_PER_ROW; j++) {
      if (called_numbers[card[i * NUM_BINGO_NUMS_PER_ROW + j] - 1]) {
        count++;
      }
    }
    if (count == NUM_BINGO_NUMS_PER_ROW) {
      return 1;
    }
  }

  // Check columns
  for (int i = 0; i < NUM_BINGO_NUMS_PER_ROW; i++) {
    int count = 0;
    for (int j = 0; j < NUM_BINGO_NUMS_PER_ROW; j++) {
      if (called_numbers[card[j * NUM_BINGO_NUMS_PER_ROW + i] - 1]) {
        count++;
      }
    }
    if (count == NUM_BINGO_NUMS_PER_ROW) {
      return 1;
    }
  }

  // Check diagonals
  int count1 = 0;
  int count2 = 0;
  for (int i = 0; i < NUM_BINGO_NUMS_PER_ROW; i++) {
    if (called_numbers[card[i * NUM_BINGO_NUMS_PER_ROW + i] - 1]) {
      count1++;
    }
    if (called_numbers[card[i * NUM_BINGO_NUMS_PER_ROW + (NUM_BINGO_NUMS_PER_ROW - 1 - i)] - 1]) {
      count2++;
    }
  }
  if (count1 == NUM_BINGO_NUMS_PER_ROW || count2 == NUM_BINGO_NUMS_PER_ROW) {
    return 1;
  }

  return 0;
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create a bingo card
  int card[NUM_BINGO_NUMS];
  for (int i = 0; i < NUM_BINGO_NUMS; i++) {
    card[i] = generate_bingo_number();
  }

  // Print the bingo card
  printf("Your bingo card:\n");
  print_bingo_card(card);

  // Create an array to store the called bingo numbers
  int called_numbers[NUM_BINGO_NUMS];
  for (int i = 0; i < NUM_BINGO_NUMS; i++) {
    called_numbers[i] = 0;
  }

  // Call bingo numbers until someone wins
  int winning_card = -1;
  int num_calls = 0;
  while (winning_card == -1) {
    // Generate a random bingo number
    int number = generate_bingo_number();

    // Mark the number as called
    called_numbers[number - 1] = 1;

    // Check if any bingo cards have won
    for (int i = 0; i < NUM_BINGO_NUMS; i++) {
      if (check_bingo_card(card, called_numbers)) {
        winning_card = i;
        break;
      }
    }

    // Increment the number of calls
    num_calls++;
  }

  // Print the winning bingo card
  printf("\nWinning bingo card:\n");
  print_bingo_card(card);

  // Print the number of calls it took to win
  printf("It took %d calls to win.\n", num_calls);

  return 0;
}