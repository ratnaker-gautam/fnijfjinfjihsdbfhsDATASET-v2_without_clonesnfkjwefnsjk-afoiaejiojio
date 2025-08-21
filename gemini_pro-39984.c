//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the probability of an alien invasion happening in the next year
#define PROBABILITY_OF_INVASION 0.0000000001

// Define the number of years to simulate
#define YEARS_TO_SIMULATE 1000000

// Simulate the alien invasion for the specified number of years
int simulate_alien_invasion(int years) {
  // Initialize the number of invasions to 0
  int num_invasions = 0;

  // Simulate the alien invasion for each year
  for (int i = 0; i < years; i++) {
    // Generate a random number between 0 and 1
    double random_number = (double)rand() / (double)RAND_MAX;

    // Check if the random number is less than the probability of invasion
    if (random_number < PROBABILITY_OF_INVASION) {
      // If the random number is less than the probability of invasion, then an invasion has occurred
      num_invasions++;
    }
  }

  // Return the number of invasions that occurred
  return num_invasions;
}

// Calculate the average number of invasions per year
double calculate_average_num_invasions(int num_invasions, int years) {
  // Calculate the average number of invasions per year
  double average_num_invasions = (double)num_invasions / (double)years;

  // Return the average number of invasions per year
  return average_num_invasions;
}

// Print the results of the simulation
void print_results(int num_invasions, double average_num_invasions) {
  // Print the number of invasions that occurred
  printf("The number of invasions that occurred: %d\n", num_invasions);

  // Print the average number of invasions per year
  printf("The average number of invasions per year: %.10f\n", average_num_invasions);
}

// Main function
int main() {
  // Simulate the alien invasion for the specified number of years
  int num_invasions = simulate_alien_invasion(YEARS_TO_SIMULATE);

  // Calculate the average number of invasions per year
  double average_num_invasions = calculate_average_num_invasions(num_invasions, YEARS_TO_SIMULATE);

  // Print the results of the simulation
  print_results(num_invasions, average_num_invasions);

  return 0;
}