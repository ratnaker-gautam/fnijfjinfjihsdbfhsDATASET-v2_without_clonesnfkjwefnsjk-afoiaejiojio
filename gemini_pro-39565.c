//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the probability of an alien invasion
#define P_INVASION 0.000001

// Define the number of years to simulate
#define NUM_YEARS 100000

// Define the maximum number of alien invasions
#define MAX_INVASIONS 100

// Define the number of trials to run
#define NUM_TRIALS 1000000

// Function to simulate an alien invasion
int simulate_invasion() {
  // Generate a random number between 0 and 1
  double r = (double)rand() / (double)RAND_MAX;

  // Return 1 if the random number is less than the probability of an invasion, 0 otherwise
  return r < P_INVASION;
}

// Function to run a series of trials and calculate the probability of an alien invasion
double calculate_probability() {
  // Initialize the number of invasions to 0
  int num_invasions = 0;

  // Run the simulation NUM_TRIALS times
  for (int i = 0; i < NUM_TRIALS; i++) {
    // Simulate an alien invasion
    int invasion = simulate_invasion();

    // Increment the number of invasions if an invasion occurred
    if (invasion) {
      num_invasions++;
    }
  }

  // Calculate the probability of an alien invasion
  double probability = (double)num_invasions / (double)NUM_TRIALS;

  // Return the probability
  return probability;
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Calculate the probability of an alien invasion
  double probability = calculate_probability();

  // Print the probability
  printf("The probability of an alien invasion in the next %d years is %f\n", NUM_YEARS, probability);

  return 0;
}