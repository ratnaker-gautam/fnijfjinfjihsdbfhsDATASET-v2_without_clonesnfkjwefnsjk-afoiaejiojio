//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BINGO_NUMBERS 75
#define NUM_BINGO_ROWS 5
#define NUM_BINGO_COLUMNS 5

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create a 2D array to store the bingo numbers
  int bingo_numbers[NUM_BINGO_ROWS][NUM_BINGO_COLUMNS];

  // Initialize the bingo numbers to 0
  for (int i = 0; i < NUM_BINGO_ROWS; i++) {
    for (int j = 0; j < NUM_BINGO_COLUMNS; j++) {
      bingo_numbers[i][j] = 0;
    }
  }

  // Generate the bingo numbers
  for (int i = 0; i < NUM_BINGO_NUMBERS; i++) {
    int random_number = rand() % NUM_BINGO_NUMBERS + 1;

    // Check if the random number is already in the bingo numbers array
    int found = 0;
    for (int j = 0; j < NUM_BINGO_ROWS; j++) {
      for (int k = 0; k < NUM_BINGO_COLUMNS; k++) {
        if (bingo_numbers[j][k] == random_number) {
          found = 1;
          break;
        }
      }
    }

    // If the random number is not already in the bingo numbers array, add it to the array
    if (!found) {
      int row = rand() % NUM_BINGO_ROWS;
      int column = rand() % NUM_BINGO_COLUMNS;
      bingo_numbers[row][column] = random_number;
    }
  }

  // Print the bingo numbers
  for (int i = 0; i < NUM_BINGO_ROWS; i++) {
    for (int j = 0; j < NUM_BINGO_COLUMNS; j++) {
      printf("%2d ", bingo_numbers[i][j]);
    }
    printf("\n");
  }

  return 0;
}