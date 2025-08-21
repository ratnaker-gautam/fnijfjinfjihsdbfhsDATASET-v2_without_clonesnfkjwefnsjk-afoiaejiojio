//GEMINI-pro DATASET v1.0 Category: Dice Roller ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  // Seed the random number generator with the current time
  srand(time(NULL));

  // Create a function to roll a six-sided die
  int roll_die() {
    return rand() % 6 + 1;
  }

  // Create a function to roll a four-sided die
  int roll_d4() {
    return rand() % 4 + 1;
  }

  // Create a function to roll a twelve-sided die
  int roll_d12() {
    return rand() % 12 + 1;
  }

  // Create a function to roll a twenty-sided die
  int roll_d20() {
    return rand() % 20 + 1;
  }

  // Get the number of dice to roll from the user
  int num_dice;
  printf("How many dice do you want to roll? ");
  scanf("%d", &num_dice);

  // Get the type of dice to roll from the user
  int die_type;
  printf("What type of dice do you want to roll? (6, 4, 12, 20) ");
  scanf("%d", &die_type);

  // Roll the dice and print the results
  for (int i = 0; i < num_dice; i++) {
    switch (die_type) {
      case 6:
        printf("%d ", roll_die());
        break;
      case 4:
        printf("%d ", roll_d4());
        break;
      case 12:
        printf("%d ", roll_d12());
        break;
      case 20:
        printf("%d ", roll_d20());
        break;
    }
  }

  printf("\n");

  return 0;
}