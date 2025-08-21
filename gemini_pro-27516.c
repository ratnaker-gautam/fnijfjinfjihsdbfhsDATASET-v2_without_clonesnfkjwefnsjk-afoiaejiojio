//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the probability of an alien invasion
#define ALIEN_INVASION_PROBABILITY 0.000001

// Define the number of years to simulate
#define YEARS_TO_SIMULATE 1000000

// Simulate an alien invasion
int simulate_alien_invasion() {
  // Generate a random number between 0 and 1
  double random_number = (double)rand() / (double)RAND_MAX;

  // Return 1 if the random number is less than the probability of an alien invasion, otherwise return 0
  return random_number < ALIEN_INVASION_PROBABILITY;
}

// Calculate the probability of an alien invasion over a given number of years
double calculate_alien_invasion_probability(int years) {
  // Initialize the probability to 0
  double probability = 0;

  // Simulate an alien invasion for each year
  for (int i = 0; i < years; i++) {
    // If an alien invasion occurs, increment the probability
    if (simulate_alien_invasion()) {
      probability += 1;
    }
  }

  // Divide the probability by the number of years to get the average probability
  probability /= years;

  // Return the probability
  return probability;
}

// Print the probability of an alien invasion over a given number of years
void print_alien_invasion_probability(int years) {
  // Calculate the probability
  double probability = calculate_alien_invasion_probability(years);

  // Print the probability
  printf("The probability of an alien invasion over %d years is %f\n", years, probability);
}

// Main function
int main() {
  // Print the probability of an alien invasion over 100,000 years
  print_alien_invasion_probability(100000);

  // Print the probability of an alien invasion over 1,000,000 years
  print_alien_invasion_probability(1000000);

  // Print the probability of an alien invasion over 10,000,000 years
  print_alien_invasion_probability(10000000);

  return 0;
}