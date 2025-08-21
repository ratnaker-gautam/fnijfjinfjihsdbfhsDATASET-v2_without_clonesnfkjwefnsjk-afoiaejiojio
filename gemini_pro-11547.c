//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define BINGO_NUMS 75

int main(void) {
  int bingo_card[BINGO_SIZE][BINGO_SIZE];
  int bingo_nums[BINGO_NUMS];
  int i, j, k, l, m, n;
  srand(time(NULL));

  // Initialize the bingo card
  for (i = 0; i < BINGO_SIZE; i++) {
    for (j = 0; j < BINGO_SIZE; j++) {
      bingo_card[i][j] = 0;
    }
  }

  // Initialize the bingo numbers
  for (i = 0; i < BINGO_NUMS; i++) {
    bingo_nums[i] = i + 1;
  }

  // Shuffle the bingo numbers
  for (i = 0; i < BINGO_NUMS; i++) {
    j = rand() % BINGO_NUMS;
    k = bingo_nums[i];
    bingo_nums[i] = bingo_nums[j];
    bingo_nums[j] = k;
  }

  // Print the bingo card
  printf("Your bingo card:\n");
  for (i = 0; i < BINGO_SIZE; i++) {
    for (j = 0; j < BINGO_SIZE; j++) {
      printf("%2d ", bingo_card[i][j]);
    }
    printf("\n");
  }

  // Play the bingo game
  while (1) {
    // Get a random bingo number
    n = rand() % BINGO_NUMS;

    // Print the bingo number
    printf("Bingo number: %d\n", bingo_nums[n]);

    // Mark the bingo number on the bingo card
    for (i = 0; i < BINGO_SIZE; i++) {
      for (j = 0; j < BINGO_SIZE; j++) {
        if (bingo_card[i][j] == bingo_nums[n]) {
          bingo_card[i][j] = -1;
        }
      }
    }

    // Check if there is a winner
    for (i = 0; i < BINGO_SIZE; i++) {
      // Check for a horizontal win
      for (j = 0; j < BINGO_SIZE; j++) {
        if (bingo_card[i][j] != -1) {
          break;
        }
      }
      if (j == BINGO_SIZE) {
        printf("Horizontal win!\n");
        return 0;
      }

      // Check for a vertical win
      for (j = 0; j < BINGO_SIZE; j++) {
        if (bingo_card[j][i] != -1) {
          break;
        }
      }
      if (j == BINGO_SIZE) {
        printf("Vertical win!\n");
        return 0;
      }

      // Check for a diagonal win
      for (j = 0; j < BINGO_SIZE; j++) {
        if (bingo_card[j][j] != -1) {
          break;
        }
      }
      if (j == BINGO_SIZE) {
        printf("Diagonal win!\n");
        return 0;
      }

      for (j = 0; j < BINGO_SIZE; j++) {
        if (bingo_card[j][BINGO_SIZE - 1 - j] != -1) {
          break;
        }
      }
      if (j == BINGO_SIZE) {
        printf("Diagonal win!\n");
        return 0;
      }
    }
  }

  return 0;
}