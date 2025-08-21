//GEMINI-pro DATASET v1.0 Category: Dice Roller ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of sides for each die
#define NUM_SIDES 6

// Define the number of dice to roll
#define NUM_DICE 5

// Define the maximum possible sum of the dice
#define MAX_SUM (NUM_DICE * NUM_SIDES)

// Function to roll a single die
int roll_die() {
  // Generate a random number between 1 and NUM_SIDES
  int roll = rand() % NUM_SIDES + 1;

  // Return the roll
  return roll;
}

// Function to roll multiple dice
int roll_dice(int num_dice) {
  // Initialize the sum of the dice
  int sum = 0;

  // Roll each die and add the result to the sum
  for (int i = 0; i < num_dice; i++) {
    sum += roll_die();
  }

  // Return the sum of the dice
  return sum;
}

// Function to print the results of a dice roll
void print_results(int num_dice, int sum) {
  // Print the number of dice rolled and the sum of the dice
  printf("Rolled %d dice and got a sum of %d\n", num_dice, sum);
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Roll the dice and print the results
  for (int i = 1; i <= 5; i++) {
    int sum = roll_dice(i);
    print_results(i, sum);
  }

  // Exit the program
  return 0;
}