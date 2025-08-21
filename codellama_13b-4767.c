//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: introspective
// Bingo Simulator

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 3
#define NUM_BALL_RANGE 90

// Function to generate a random number
int getRandomNumber(int min, int max) {
  return min + rand() % (max - min + 1);
}

// Function to check if a number is on the card
int checkNumber(int num, int *card) {
  for (int i = 0; i < 9; i++) {
    if (card[i] == num) {
      return 1;
    }
  }
  return 0;
}

// Function to print the card
void printCard(int *card) {
  for (int i = 0; i < 9; i++) {
    printf("%d ", card[i]);
    if ((i + 1) % 3 == 0) {
      printf("\n");
    }
  }
  printf("\n");
}

// Function to print the bingo card
void printBingoCard(int *card, int *nums) {
  for (int i = 0; i < 9; i++) {
    if (checkNumber(nums[i], card)) {
      printf(" %d ", nums[i]);
    } else {
      printf(" %d ", card[i]);
    }
    if ((i + 1) % 3 == 0) {
      printf("\n");
    }
  }
  printf("\n");
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Generate the bingo cards
  int cards[NUM_CARDS][9];
  for (int i = 0; i < NUM_CARDS; i++) {
    for (int j = 0; j < 9; j++) {
      cards[i][j] = getRandomNumber(1, NUM_BALL_RANGE);
    }
  }

  // Generate the bingo numbers
  int nums[NUM_BALL_RANGE];
  for (int i = 0; i < NUM_BALL_RANGE; i++) {
    nums[i] = getRandomNumber(1, NUM_BALL_RANGE);
  }

  // Print the bingo cards
  printf("Bingo Cards:\n");
  for (int i = 0; i < NUM_CARDS; i++) {
    printCard(cards[i]);
  }

  // Print the bingo numbers
  printf("Bingo Numbers:\n");
  for (int i = 0; i < NUM_BALL_RANGE; i++) {
    printf("%d ", nums[i]);
    if ((i + 1) % 5 == 0) {
      printf("\n");
    }
  }

  // Print the bingo cards with numbers marked
  printf("Bingo Cards with Numbers Marked:\n");
  for (int i = 0; i < NUM_CARDS; i++) {
    printBingoCard(cards[i], nums);
  }

  return 0;
}