//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the probability of an alien invasion
#define PROBABILITY_OF_INVASION 0.000001

// Define the number of days to simulate
#define DAYS_TO_SIMULATE 365

// Define the maximum number of invasions to simulate
#define MAX_INVASIONS 10

// Function to simulate an alien invasion
int simulate_invasion() {
  // Generate a random number between 0 and 1
  double random_number = (double)rand() / (double)RAND_MAX;

  // If the random number is less than the probability of invasion, then an invasion occurs
  if (random_number < PROBABILITY_OF_INVASION) {
    return 1;
  } else {
    return 0;
  }
}

// Function to simulate multiple alien invasions
int simulate_multiple_invasions(int days_to_simulate, int max_invasions) {
  // Initialize the number of invasions to 0
  int num_invasions = 0;

  // Simulate the specified number of days
  for (int i = 0; i < days_to_simulate; i++) {
    // Simulate an alien invasion
    int invasion_occurred = simulate_invasion();

    // If an invasion occurred, increment the number of invasions
    if (invasion_occurred) {
      num_invasions++;

      // If the number of invasions has reached the maximum, stop simulating
      if (num_invasions >= max_invasions) {
        break;
      }
    }
  }

  // Return the number of invasions
  return num_invasions;
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Simulate multiple alien invasions
  int num_invasions = simulate_multiple_invasions(DAYS_TO_SIMULATE, MAX_INVASIONS);

  // Print the number of invasions
  printf("The number of alien invasions simulated was: %d\n", num_invasions);

  return 0;
}