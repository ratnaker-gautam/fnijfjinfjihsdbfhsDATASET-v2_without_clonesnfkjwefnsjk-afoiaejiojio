//GEMINI-pro DATASET v1.0 Category: Dice Roller ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of sides on the dice.
#define NUM_SIDES 6

// Define the number of dice to roll.
#define NUM_DICE 2

// Define the maximum possible sum of the dice.
#define MAX_SUM (NUM_SIDES * NUM_DICE)

// Function to roll a single die.
int roll_die() {
  // Get a random number between 1 and NUM_SIDES.
  int roll = rand() % NUM_SIDES + 1;

  // Return the random number.
  return roll;
}

// Function to roll multiple dice.
int roll_dice(int num_dice) {
  // Initialize the sum of the dice to 0.
  int sum = 0;

  // Roll each die and add the result to the sum.
  for (int i = 0; i < num_dice; i++) {
    sum += roll_die();
  }

  // Return the sum of the dice.
  return sum;
}

// Function to print the results of the dice roll.
void print_results(int sum) {
  // Print the sum of the dice.
  printf("The sum of the dice is %d.\n", sum);

  // Print the maximum possible sum of the dice.
  printf("The maximum possible sum of the dice is %d.\n", MAX_SUM);
}

// Main function.
int main() {
  // Seed the random number generator.
  srand(time(NULL));

  // Roll the dice.
  int sum = roll_dice(NUM_DICE);

  // Print the results of the dice roll.
  print_results(sum);

  // Return 0 to indicate success.
  return 0;
}