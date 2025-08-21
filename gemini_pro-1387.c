//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the probability of an alien invasion
#define PROBABILITY_OF_INVASION 0.000001

// Define the number of years to simulate
#define NUMBER_OF_YEARS 1000000

// Define the maximum number of aliens that can invade in a single year
#define MAXIMUM_NUMBER_OF_ALIENS 1000000

// Define the minimum number of aliens that can invade in a single year
#define MINIMUM_NUMBER_OF_ALIENS 1

// Define the average number of aliens that invade in a single year
#define AVERAGE_NUMBER_OF_ALIENS 1000

// Define the standard deviation of the number of aliens that invade in a single year
#define STANDARD_DEVIATION_OF_NUMBER_OF_ALIENS 1000

// Define the seed for the random number generator
#define SEED 12345

// Generate a random number between 0 and 1
double generate_random_number() {
  return (double)rand() / (double)RAND_MAX;
}

// Generate the number of aliens that invade in a single year
int generate_number_of_aliens() {
  double random_number = generate_random_number();
  int number_of_aliens = (int)round(random_number * (MAXIMUM_NUMBER_OF_ALIENS - MINIMUM_NUMBER_OF_ALIENS) + MINIMUM_NUMBER_OF_ALIENS);
  return number_of_aliens;
}

// Simulate the alien invasion
int simulate_alien_invasion() {
  int number_of_invasions = 0;
  for (int year = 0; year < NUMBER_OF_YEARS; year++) {
    double random_number = generate_random_number();
    if (random_number < PROBABILITY_OF_INVASION) {
      int number_of_aliens = generate_number_of_aliens();
      printf("An alien invasion occurred in year %d with %d aliens.\n", year, number_of_aliens);
      number_of_invasions++;
    }
  }
  return number_of_invasions;
}

// Main function
int main() {
  // Initialize the random number generator
  srand(SEED);

  // Simulate the alien invasion
  int number_of_invasions = simulate_alien_invasion();

  // Print the results
  printf("The total number of alien invasions was %d.\n", number_of_invasions);

  return 0;
}