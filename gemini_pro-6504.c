//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Define the bingo card size
  const int cardSize = 5;

  // Create a 2D array to represent the bingo card
  int card[cardSize][cardSize];

  // Fill the bingo card with random numbers
  for (int i = 0; i < cardSize; i++) {
    for (int j = 0; j < cardSize; j++) {
      card[i][j] = rand() % 100 + 1;
    }
  }

  // Print the bingo card
  printf("Bingo Card:\n");
  for (int i = 0; i < cardSize; i++) {
    for (int j = 0; j < cardSize; j++) {
      printf("%d ", card[i][j]);
    }
    printf("\n");
  }

  // Generate a random number for the called number
  int calledNumber = rand() % 100 + 1;

  // Check if the called number is on the bingo card
  int found = 0;
  for (int i = 0; i < cardSize; i++) {
    for (int j = 0; j < cardSize; j++) {
      if (card[i][j] == calledNumber) {
        found = 1;
        break;
      }
    }
  }

  // Print the called number and whether it was found on the bingo card
  printf("Called Number: %d\n", calledNumber);
  if (found) {
    printf("Found on Bingo Card!\n");
  } else {
    printf("Not Found on Bingo Card!\n");
  }

  return 0;
}