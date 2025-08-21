//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DICE 5
#define MAX_DICE_VALUE 6

// Dice rolling function
int roll_dice(void) {
  return rand() % MAX_DICE_VALUE + 1;
}

// Check if the player has won
int check_win(int *dice) {
  int i;
  int winning_combo[5] = {1, 2, 3, 4, 5};

  for (i = 0; i < NUM_DICE; i++) {
    if (dice[i] != winning_combo[i]) {
      return 0;
    }
  }

  return 1;
}

// Print the dice
void print_dice(int *dice) {
  int i;

  for (i = 0; i < NUM_DICE; i++) {
    printf("%d ", dice[i]);
  }

  printf("\n");
}

// Main game loop
int main(void) {
  int dice[NUM_DICE];
  int rolls = 0;
  int won = 0;

  // Seed the random number generator
  srand(time(NULL));

  // Roll the dice until the player wins or runs out of rolls
  while (!won && rolls < 10) {
    // Roll the dice
    for (int i = 0; i < NUM_DICE; i++) {
      dice[i] = roll_dice();
    }

    // Print the dice
    print_dice(dice);

    // Check if the player has won
    won = check_win(dice);

    rolls++;
  }

  // Print the result
  if (won) {
    printf("You won!\n");
  } else {
    printf("You lost!\n");
  }

  return 0;
}