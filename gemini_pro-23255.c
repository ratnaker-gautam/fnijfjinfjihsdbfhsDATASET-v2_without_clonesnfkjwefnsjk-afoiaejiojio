//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define BINGO_NUMBERS 75
#define BINGO_CALLS 50

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create a bingo card
  int bingo_card[BINGO_SIZE][BINGO_SIZE];
  for (int i = 0; i < BINGO_SIZE; i++) {
    for (int j = 0; j < BINGO_SIZE; j++) {
      bingo_card[i][j] = 0;
    }
  }

  // Generate random numbers for the bingo card
  for (int i = 0; i < BINGO_SIZE; i++) {
    for (int j = 0; j < BINGO_SIZE; j++) {
      int number;
      do {
        number = rand() % BINGO_NUMBERS + 1;
      } while (bingo_card[i][j] == number);
      bingo_card[i][j] = number;
    }
  }

  // Print the bingo card
  printf("Your bingo card:\n");
  for (int i = 0; i < BINGO_SIZE; i++) {
    for (int j = 0; j < BINGO_SIZE; j++) {
      printf("%2d ", bingo_card[i][j]);
    }
    printf("\n");
  }

  // Generate random numbers for the bingo calls
  int bingo_calls[BINGO_CALLS];
  for (int i = 0; i < BINGO_CALLS; i++) {
    bingo_calls[i] = rand() % BINGO_NUMBERS + 1;
  }

  // Play the bingo game
  int bingo = 0;
  for (int i = 0; i < BINGO_CALLS; i++) {
    printf("Number %d called!\n", bingo_calls[i]);

    // Check if the number is on the bingo card
    for (int j = 0; j < BINGO_SIZE; j++) {
      for (int k = 0; k < BINGO_SIZE; k++) {
        if (bingo_card[j][k] == bingo_calls[i]) {
          bingo_card[j][k] = -1;  // Mark the number as called
        }
      }
    }

    // Check if there is a bingo
    int bingo_rows = 0;
    int bingo_cols = 0;
    int bingo_diags = 0;
    for (int j = 0; j < BINGO_SIZE; j++) {
      // Check rows
      int row_count = 0;
      for (int k = 0; k < BINGO_SIZE; k++) {
        if (bingo_card[j][k] == -1) {
          row_count++;
        }
      }
      if (row_count == BINGO_SIZE) {
        bingo_rows++;
      }

      // Check columns
      int col_count = 0;
      for (int k = 0; k < BINGO_SIZE; k++) {
        if (bingo_card[k][j] == -1) {
          col_count++;
        }
      }
      if (col_count == BINGO_SIZE) {
        bingo_cols++;
      }
    }

    // Check diagonals
    int diag1_count = 0;
    for (int j = 0; j < BINGO_SIZE; j++) {
      if (bingo_card[j][j] == -1) {
        diag1_count++;
      }
    }
    if (diag1_count == BINGO_SIZE) {
      bingo_diags++;
    }

    int diag2_count = 0;
    for (int j = 0; j < BINGO_SIZE; j++) {
      if (bingo_card[j][BINGO_SIZE - j - 1] == -1) {
        diag2_count++;
      }
    }
    if (diag2_count == BINGO_SIZE) {
      bingo_diags++;
    }

    if (bingo_rows + bingo_cols + bingo_diags >= 1) {
      bingo = 1;
      break;
    }
  }

  // Print the result
  if (bingo) {
    printf("Bingo!\n");
  } else {
    printf("No bingo.\n");
  }

  return 0;
}