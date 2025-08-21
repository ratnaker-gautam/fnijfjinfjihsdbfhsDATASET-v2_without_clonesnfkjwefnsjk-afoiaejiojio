//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PLANETS 100000
#define NUM_STARS 200000
#define NUM_SIMULATIONS 10000

int main() {
  // Initialize random number generator
  srand(time(NULL));

  // Create arrays to store planet and star data
  int planets[NUM_PLANETS];
  int stars[NUM_STARS];

  // Initialize planet and star data
  for (int i = 0; i < NUM_PLANETS; i++) {
    planets[i] = rand() % 2; // 0 = no life, 1 = life
  }
  for (int i = 0; i < NUM_STARS; i++) {
    stars[i] = rand() % 1000; // Distance to Earth in light years
  }

  // Initialize simulation results
  int num_invasions = 0;
  int num_simulations = 0;

  // Run simulations
  while (num_simulations < NUM_SIMULATIONS) {
    // Choose a random planet
    int planet_index = rand() % NUM_PLANETS;

    // If the planet has life, choose a random star
    if (planets[planet_index] == 1) {
      int star_index = rand() % NUM_STARS;

      // If the star is close enough, an invasion occurs
      if (stars[star_index] < 100) {
        num_invasions++;
      }
    }

    // Increment simulation count
    num_simulations++;
  }

  // Calculate and print invasion probability
  double probability = (double)num_invasions / (double)num_simulations;
  printf("Invasion probability: %f\n", probability);

  return 0;
}