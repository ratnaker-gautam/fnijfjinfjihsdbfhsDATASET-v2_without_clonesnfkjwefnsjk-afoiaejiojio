//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the probability of an alien invasion happening in a given year.
#define ALIEN_INVASION_PROBABILITY 0.0001

// Function to calculate the probability of an alien invasion happening in a given number of years.
double calculate_alien_invasion_probability(int num_years) {
  // Calculate the probability of an alien invasion happening in one year.
  double probability_per_year = ALIEN_INVASION_PROBABILITY;

  // Calculate the probability of an alien invasion happening in num_years.
  double probability = 1 - pow((1 - probability_per_year), num_years);

  return probability;
}

// Function to generate a random number between 0 and 1.
double generate_random_number() {
  return (double)rand() / RAND_MAX;
}

// Function to simulate an alien invasion.
int simulate_alien_invasion(int num_years) {
  // Calculate the probability of an alien invasion happening in num_years.
  double probability = calculate_alien_invasion_probability(num_years);

  // Generate a random number between 0 and 1.
  double random_number = generate_random_number();

  // If the random number is less than the probability, then an alien invasion has occurred.
  if (random_number < probability) {
    return 1;
  } else {
    return 0;
  }
}

// Main function.
int main() {
  // Initialize the random number generator.
  srand(time(NULL));

  // Get the number of years to simulate from the user.
  int num_years;
  printf("Enter the number of years to simulate: ");
  scanf("%d", &num_years);

  // Simulate an alien invasion for the specified number of years.
  int invasion_occurred = simulate_alien_invasion(num_years);

  // Print the results of the simulation.
  if (invasion_occurred) {
    printf("An alien invasion has occurred!\n");
  } else {
    printf("No alien invasion has occurred.\n");
  }

  return 0;
}