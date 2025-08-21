//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 9

void main() {
  int num, i, j, bingo_num[MAX_NUM], bingo_card[MAX_NUM][MAX_NUM] = {{0}}, wins = 0;
  time_t t;

  // Generate random numbers for bingo cards
  srand(time(NULL));
  for (i = 0; i < MAX_NUM; i++) {
    for (j = 0; j < MAX_NUM; j++) {
      bingo_num[i] = rand() % MAX_NUM + 1;
    }
  }

  // Create bingo cards
  for (i = 0; i < MAX_NUM; i++) {
    for (j = 0; j < MAX_NUM; j++) {
      bingo_card[i][j] = bingo_num[i];
    }
  }

  // Draw numbers
  printf("Numbers drawn:\n");
  for (num = 1; wins == 0; num++) {
    printf("%d ", num);
    for (i = 0; i < MAX_NUM; i++) {
      for (j = 0; j < MAX_NUM; j++) {
        if (bingo_card[i][j] == num) {
          bingo_card[i][j] = -1;
        }
      }
    }

    // Check for wins
    for (i = 0; i < MAX_NUM; i++) {
      if (bingo_card[i][0] == -1 && bingo_card[i][1] == -1 && bingo_card[i][2] == -1) {
        wins++;
      }
    }

    // Pause
    printf("\n");
  }

  // Print winner
  printf("Congratulations! You won!");

  return;
}