//GEMINI-pro DATASET v1.0 Category: Game ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of simulations
#define SIMULATIONS 1000000

// Define the number of sides on the die
#define SIDES 6

// Function to roll a die
int roll_die() {
  return (rand() % SIDES) + 1;
}

// Function to simulate rolling two dice
int *roll_two_dice() {
  static int rolls[2];
  rolls[0] = roll_die();
  rolls[1] = roll_die();
  return rolls;
}

// Function to calculate the sum of two dice
int sum_of_two_dice(int *rolls) {
  return rolls[0] + rolls[1];
}

// Function to print the results of a simulation
void print_results(int *results) {
  for (int i = 2; i <= 12; i++) {
    printf("%d: %d\n", i, results[i]);
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create an array to store the results of the simulations
  int results[13] = {0};

  // Run the simulations
  for (int i = 0; i < SIMULATIONS; i++) {
    int *rolls = roll_two_dice();
    int sum = sum_of_two_dice(rolls);
    results[sum]++;
  }

  // Print the results of the simulations
  print_results(results);

  return 0;
}