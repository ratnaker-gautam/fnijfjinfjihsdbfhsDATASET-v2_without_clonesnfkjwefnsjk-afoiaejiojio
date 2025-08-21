//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the probability of an alien invasion in the next year
#define ALIEN_INVASION_PROBABILITY 0.000000001

// Define the number of years to simulate
#define NUM_YEARS 1000000

// Simulate an alien invasion for a given number of years
int simulate_alien_invasion(int num_years) {
  // Initialize the random number generator
  srand(time(NULL));

  // Simulate the alien invasion for each year
  int num_invasions = 0;
  for (int i = 0; i < num_years; i++) {
    // Generate a random number between 0 and 1
    double random_number = (double)rand() / (double)RAND_MAX;

    // If the random number is less than the alien invasion probability, then an invasion occurs
    if (random_number < ALIEN_INVASION_PROBABILITY) {
      num_invasions++;
    }
  }

  // Return the number of alien invasions
  return num_invasions;
}

// Print the results of the simulation
void print_results(int num_years, int num_invasions) {
  // Calculate the average number of alien invasions per year
  double average_num_invasions_per_year = (double)num_invasions / (double)num_years;

  // Print the results
  printf("Simulated %d years\n", num_years);
  printf("Number of alien invasions: %d\n", num_invasions);
  printf("Average number of alien invasions per year: %f\n", average_num_invasions_per_year);
}

// Main function
int main() {
  // Simulate an alien invasion for a given number of years
  int num_invasions = simulate_alien_invasion(NUM_YEARS);

  // Print the results of the simulation
  print_results(NUM_YEARS, num_invasions);

  return 0;
}