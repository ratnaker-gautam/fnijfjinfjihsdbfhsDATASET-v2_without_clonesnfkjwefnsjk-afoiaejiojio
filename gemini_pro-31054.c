//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the possible outcomes of an alien invasion
#define INVADE 1
#define DO_NOT_INVADE 0

// Define the probability of an alien invasion
#define P_INVADE 0.001

// Generate a random number between 0 and 1
double rand_double() {
  return (double)rand() / (double)RAND_MAX;
}

// Simulate an alien invasion
int simulate_invasion() {
  // Generate a random number to determine if the aliens will invade
  double r = rand_double();

  // Return INVADE if the random number is less than the probability of invasion, otherwise return DO_NOT_INVADE
  return r < P_INVADE ? INVADE : DO_NOT_INVADE;
}

// Calculate the probability of an alien invasion over a given number of years
double calculate_invasion_probability(int years) {
  // Initialize the probability to 0
  double probability = 0.0;

  // Simulate an alien invasion for each year
  for (int i = 0; i < years; i++) {
    // Increment the probability if the aliens invade
    if (simulate_invasion() == INVADE) {
      probability += 1.0 / years;
    }
  }

  // Return the probability
  return probability;
}

// Print the probability of an alien invasion over a given number of years
void print_invasion_probability(int years) {
  // Calculate the probability of an alien invasion
  double probability = calculate_invasion_probability(years);

  // Print the probability
  printf("The probability of an alien invasion over %d years is %.2f%%\n", years, probability * 100.0);
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Print the probability of an alien invasion over 100 years
  print_invasion_probability(100);

  // Print the probability of an alien invasion over 1000 years
  print_invasion_probability(1000);

  // Print the probability of an alien invasion over 10000 years
  print_invasion_probability(10000);

  return 0;
}