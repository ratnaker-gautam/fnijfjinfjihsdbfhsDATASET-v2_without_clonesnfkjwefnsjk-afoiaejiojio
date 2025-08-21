//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the constants used in the program.
#define NUM_STARS 10000000000000000000000000000000000000000000000000000000000000000000000000000000
#define NUM_GALAXIES 10000000000000000000000000000000000000000000000000000000000000000000000000000000
#define NUM_UNIVERSES 10000000000000000000000000000000000000000000000000000000000000000000000000000000

// Define the structure used to store the data for each universe.
typedef struct {
  long long num_stars;
  long long num_galaxies;
  long long num_universes;
  double probability_of_alien_life;
} universe_data;

// Define the function used to calculate the probability of alien life in a given universe.
double calculate_probability_of_alien_life(universe_data universe) {
  // Calculate the probability of alien life in the universe.
  double probability_of_alien_life = 1.0;
  probability_of_alien_life *= pow(universe.probability_of_alien_life, universe.num_stars);
  probability_of_alien_life *= pow(universe.probability_of_alien_life, universe.num_galaxies);
  probability_of_alien_life *= pow(universe.probability_of_alien_life, universe.num_universes);

  // Return the probability of alien life in the universe.
  return probability_of_alien_life;
}

// Define the main function of the program.
int main() {
  // Define the variables used in the program.
  long long num_universes_with_alien_life;
  double probability_of_alien_life_in_the_universe;

  // Initialize the variables used in the program.
  num_universes_with_alien_life = 0;
  probability_of_alien_life_in_the_universe = 0.0;

  // Loop through each universe in the multiverse.
  for (long long i = 0; i < NUM_UNIVERSES; i++) {
    // Define the data for the current universe.
    universe_data universe;
    universe.num_stars = NUM_STARS;
    universe.num_galaxies = NUM_GALAXIES;
    universe.num_universes = NUM_UNIVERSES;
    universe.probability_of_alien_life = 1.0 / NUM_UNIVERSES;

    // Calculate the probability of alien life in the current universe.
    double probability_of_alien_life = calculate_probability_of_alien_life(universe);

    // Increment the number of universes with alien life if the probability of alien life in the current universe is greater than 0.5.
    if (probability_of_alien_life > 0.5) {
      num_universes_with_alien_life++;
    }

    // Add the probability of alien life in the current universe to the total probability of alien life in the universe.
    probability_of_alien_life_in_the_universe += probability_of_alien_life;
  }

  // Calculate the probability of alien life in the universe.
  probability_of_alien_life_in_the_universe /= NUM_UNIVERSES;

  // Print the results of the program.
  printf("The number of universes with alien life is %lld.\n", num_universes_with_alien_life);
  printf("The probability of alien life in the universe is %f.\n", probability_of_alien_life_in_the_universe);

  // Return the exit code of the program.
  return 0;
}