//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of simulations to run
#define NUM_SIMULATIONS 1000000

// Define the probability of an alien invasion
#define PROBABILITY_OF_INVASION 0.000001

// Define the number of days to simulate
#define NUM_DAYS 365

// Function to generate a random number between 0 and 1
double rand_double() {
  return (double)rand() / (double)RAND_MAX;
}

// Function to simulate an alien invasion
int simulate_invasion() {
  // Initialize the number of days until invasion to 0
  int days_until_invasion = 0;

  // While the number of days until invasion is less than the number of days to simulate
  while (days_until_invasion < NUM_DAYS) {
    // Generate a random number between 0 and 1
    double random_number = rand_double();

    // If the random number is less than the probability of invasion
    if (random_number < PROBABILITY_OF_INVASION) {
      // Return the number of days until invasion
      return days_until_invasion;
    }

    // Increment the number of days until invasion
    days_until_invasion++;
  }

  // If the number of days until invasion is greater than or equal to the number of days to simulate
  // then return -1 to indicate that no invasion occurred
  return -1;
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the number of invasions to 0
  int num_invasions = 0;

  // Run the simulation NUM_SIMULATIONS times
  for (int i = 0; i < NUM_SIMULATIONS; i++) {
    // Simulate an alien invasion
    int days_until_invasion = simulate_invasion();

    // If an invasion occurred
    if (days_until_invasion >= 0) {
      // Increment the number of invasions
      num_invasions++;
    }
  }

  // Calculate the probability of an alien invasion
  double probability_of_invasion = (double)num_invasions / (double)NUM_SIMULATIONS;

  // Print the probability of an alien invasion
  printf("The probability of an alien invasion is %f\n", probability_of_invasion);

  return 0;
}