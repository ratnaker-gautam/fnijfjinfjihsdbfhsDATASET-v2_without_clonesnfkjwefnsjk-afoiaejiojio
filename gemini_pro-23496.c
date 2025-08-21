//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: Donald Knuth
/* A Donald Knuth-style C Bingo Simulator */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* The bingo card */
int card[5][5];

/* The bingo numbers */
int numbers[75];

/* The current number */
int current_number;

/* The number of matches */
int matches;

/* Print the bingo card */
void print_card() {
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      printf("%2d ", card[i][j]);
    }
    printf("\n");
  }
}

/* Check if the current number is on the bingo card */
int check_card() {
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (card[i][j] == current_number) {
        return 1;
      }
    }
  }
  return 0;
}

/* Play a game of bingo */
void play_bingo() {
  /* Initialize the random number generator */
  srand(time(NULL));

  /* Initialize the bingo card */
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      card[i][j] = rand() % 75 + 1;
    }
  }

  /* Initialize the bingo numbers */
  for (int i = 0; i < 75; i++) {
    numbers[i] = i + 1;
  }

  /* Shuffle the bingo numbers */
  for (int i = 0; i < 75; i++) {
    int j = rand() % 75;
    int temp = numbers[i];
    numbers[i] = numbers[j];
    numbers[j] = temp;
  }

  /* Play the game */
  while (matches < 25) {
    /* Draw a number */
    current_number = numbers[rand() % 75];

    /* Check if the number is on the bingo card */
    if (check_card()) {
      matches++;
    }

    /* Print the current number */
    printf("Number: %d\n", current_number);

    /* Print the bingo card */
    print_card();

    /* Check if the player has won */
    if (matches == 25) {
      printf("Bingo!\n");
      break;
    }
  }
}

/* Main function */
int main() {
  /* Play a game of bingo */
  play_bingo();

  return 0;
}