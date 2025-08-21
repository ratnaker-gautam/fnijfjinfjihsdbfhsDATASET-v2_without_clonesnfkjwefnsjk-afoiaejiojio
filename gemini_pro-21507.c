//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

// Define the parameters of the simulation
#define NUM_SIMULATIONS 1000000
#define PROB_INVASION_PER_YEAR 0.000001

// Function to simulate an alien invasion
int simulate_invasion() {
  // Initialize the simulation
  int year = 0;
  int invasion_occurred = 0;

  // Run the simulation for a specified number of years
  while (year < 1000 && !invasion_occurred) {
    // Generate a random number to determine if an invasion occurs
    double random_number = (double)rand() / (double)RAND_MAX;

    // Check if the random number is less than the probability of invasion
    if (random_number < PROB_INVASION_PER_YEAR) {
      invasion_occurred = 1;
    }

    // Increment the year
    year++;
  }

  // Return whether an invasion occurred
  return invasion_occurred;
}

// Function to calculate the probability of an alien invasion
double calculate_invasion_probability() {
  // Initialize the probability to 0
  double probability = 0.0;

  // Run the simulation multiple times
  for (int i = 0; i < NUM_SIMULATIONS; i++) {
    // Simulate an invasion
    int invasion_occurred = simulate_invasion();

    // Increment the probability if an invasion occurred
    if (invasion_occurred) {
      probability += 1.0 / NUM_SIMULATIONS;
    }
  }

  // Return the probability
  return probability;
}

// Main function
int main() {
  // Calculate the probability of an alien invasion
  double probability = calculate_invasion_probability();

  // Print the probability to the console
  printf("The probability of an alien invasion is: %.10f\n", probability);

  return 0;
}