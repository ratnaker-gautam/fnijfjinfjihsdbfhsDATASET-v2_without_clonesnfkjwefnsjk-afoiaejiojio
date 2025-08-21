//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the possible outcomes of an alien invasion.
enum invasion_outcome {
  INVASION_SUCCESS,
  INVASION_FAILURE,
  INVASION_STALEMATE
};

// Define the factors that will affect the probability of an alien invasion.
struct invasion_factors {
  double distance_to_earth;
  double alien_technology_level;
  double human_defense_level;
};

// Calculate the probability of an alien invasion based on the given factors.
double calculate_invasion_probability(struct invasion_factors factors) {
  // The probability of an invasion is directly proportional to the distance to Earth and the alien technology level, and inversely proportional to the human defense level.
  double probability = factors.distance_to_earth * factors.alien_technology_level / factors.human_defense_level;

  // The probability is capped at 1.0 to ensure that it never exceeds 100%.
  if (probability > 1.0) {
    probability = 1.0;
  }

  return probability;
}

// Simulate an alien invasion based on the given probability.
enum invasion_outcome simulate_invasion(double probability) {
  // Generate a random number between 0 and 1.
  double random_number = (double)rand() / RAND_MAX;

  // If the random number is less than the probability of invasion, then the invasion succeeds.
  if (random_number < probability) {
    return INVASION_SUCCESS;
  }

  // If the random number is greater than or equal to the probability of invasion, then the invasion fails.
  else {
    return INVASION_FAILURE;
  }
}

// Print the outcome of the alien invasion.
void print_invasion_outcome(enum invasion_outcome outcome) {
  switch (outcome) {
    case INVASION_SUCCESS:
      printf("The aliens have successfully invaded Earth.\n");
      break;
    case INVASION_FAILURE:
      printf("The aliens have failed to invade Earth.\n");
      break;
    case INVASION_STALEMATE:
      printf("The aliens and humans are in a stalemate.\n");
      break;
  }
}

// Main function.
int main() {
  // Initialize the random number generator.
  srand(time(NULL));

  // Define the invasion factors.
  struct invasion_factors factors;
  factors.distance_to_earth = 1000000;  // Light-years
  factors.alien_technology_level = 10;    // On a scale of 1 to 10
  factors.human_defense_level = 5;    // On a scale of 1 to 10

  // Calculate the probability of an invasion.
  double probability = calculate_invasion_probability(factors);

  // Simulate the invasion.
  enum invasion_outcome outcome = simulate_invasion(probability);

  // Print the outcome of the invasion.
  print_invasion_outcome(outcome);

  return 0;
}