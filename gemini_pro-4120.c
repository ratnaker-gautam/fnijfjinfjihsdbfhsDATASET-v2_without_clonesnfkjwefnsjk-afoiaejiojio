//GEMINI-pro DATASET v1.0 Category: Dice Roller ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of sides for the dice
#define NUM_SIDES 6

// Define the number of dice to roll
#define NUM_DICE 3

// Define the seed for the random number generator
#define SEED time(NULL)

// Function to roll a single die
int roll_die() {
  // Generate a random number between 1 and NUM_SIDES
  return rand() % NUM_SIDES + 1;
}

// Function to roll multiple dice
int roll_dice(int num_dice) {
  // Initialize the total to 0
  int total = 0;

  // Roll each die and add the result to the total
  for (int i = 0; i < num_dice; i++) {
    total += roll_die();
  }

  // Return the total
  return total;
}

// Function to print the results of the dice roll
void print_results(int total) {
  // Print the total
  printf("The total is: %d\n", total);

  // Print a message based on the total
  if (total == 3) {
    printf("You rolled a lucky number!\n");
  } else if (total == 7) {
    printf("You rolled a natural!\n");
  } else if (total == 11) {
    printf("You rolled a yo-leven!\n");
  } else {
    printf("Good luck next time!\n");
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(SEED);

  // Roll the dice
  int total = roll_dice(NUM_DICE);

  // Print the results
  print_results(total);

  return 0;
}