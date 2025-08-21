//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: puzzling
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define GRID_SIZE 5
#define NUM_NUMBERS 75
#define NUM_DRAWS 24

typedef struct {
  int numbers[GRID_SIZE][GRID_SIZE];
  int drawn[NUM_NUMBERS];
} BingoCard;

void printCard(BingoCard card) {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%2d ", card.numbers[i][j]);
    }
    printf("\n");
  }
}

int checkCard(BingoCard card) {
  // Check rows
  for (int i = 0; i < GRID_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < GRID_SIZE; j++) {
      if (card.drawn[card.numbers[i][j] - 1]) {
        count++;
      }
    }
    if (count == GRID_SIZE) {
      return 1;
    }
  }

  // Check columns
  for (int j = 0; j < GRID_SIZE; j++) {
    int count = 0;
    for (int i = 0; i < GRID_SIZE; i++) {
      if (card.drawn[card.numbers[i][j] - 1]) {
        count++;
      }
    }
    if (count == GRID_SIZE) {
      return 1;
    }
  }

  // Check diagonals
  int count1 = 0;
  for (int i = 0; i < GRID_SIZE; i++) {
    if (card.drawn[card.numbers[i][i] - 1]) {
      count1++;
    }
  }
  if (count1 == GRID_SIZE) {
    return 1;
  }

  int count2 = 0;
  for (int i = 0; i < GRID_SIZE; i++) {
    if (card.drawn[card.numbers[i][GRID_SIZE - 1 - i] - 1]) {
      count2++;
    }
  }
  if (count2 == GRID_SIZE) {
    return 1;
  }

  return 0;
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create a bingo card
  BingoCard card;

  // Initialize the card with random numbers
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      card.numbers[i][j] = rand() % NUM_NUMBERS + 1;
    }
  }

  // Print the card
  printCard(card);

  // Draw numbers
  for (int i = 0; i < NUM_DRAWS; i++) {
    // Generate a random number
    int number = rand() % NUM_NUMBERS + 1;

    // Mark the number as drawn
    card.drawn[number - 1] = 1;

    // Check if the card has won
    if (checkCard(card)) {
      printf("Bingo!\n");
      break;
    }
  }

  return 0;
}