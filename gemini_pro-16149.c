//GEMINI-pro DATASET v1.0 Category: Dice Roller ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the dice structure
typedef struct {
  int sides;
  int value;
} Dice;

// Create a new dice with the specified number of sides
Dice *create_dice(int sides) {
  Dice *dice = malloc(sizeof(Dice));
  if (dice == NULL) {
    return NULL;
  }

  dice->sides = sides;
  dice->value = 0;

  return dice;
}

// Roll the dice and return the new value
int roll_dice(Dice *dice) {
  if (dice == NULL) {
    return -1;
  }

  dice->value = rand() % dice->sides + 1;

  return dice->value;
}

// Destroy the dice
void destroy_dice(Dice *dice) {
  if (dice != NULL) {
    free(dice);
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create a dice with 6 sides
  Dice *dice = create_dice(6);
  if (dice == NULL) {
    return -1;
  }

  // Roll the dice 10 times
  for (int i = 0; i < 10; i++) {
    int value = roll_dice(dice);
    if (value == -1) {
      return -1;
    }

    printf("Roll %d: %d\n", i + 1, value);
  }

  // Destroy the dice
  destroy_dice(dice);

  return 0;
}