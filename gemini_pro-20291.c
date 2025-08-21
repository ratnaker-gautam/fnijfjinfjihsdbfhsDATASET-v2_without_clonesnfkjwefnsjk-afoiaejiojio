//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the constants used in the calculation
#define NUM_STARS_IN_GALAXY 1000000000000
#define NUM_PLANETS_PER_STAR 10
#define PROB_LIFE_PER_PLANET 0.1
#define PROB_INTELLIGENT_LIFE_PER_PLANET 0.01
#define PROB_TECHNOLOGICAL_LIFE_PER_PLANET 0.001
#define PROB_HOSTILE_LIFE_PER_PLANET 0.0001

// Calculate the probability of an alien invasion
double calculate_invasion_probability() {
  // Calculate the number of planets in the galaxy
  double num_planets = NUM_STARS_IN_GALAXY * NUM_PLANETS_PER_STAR;

  // Calculate the number of planets with life
  double num_planets_with_life = num_planets * PROB_LIFE_PER_PLANET;

  // Calculate the number of planets with intelligent life
  double num_planets_with_intelligent_life = num_planets_with_life * PROB_INTELLIGENT_LIFE_PER_PLANET;

  // Calculate the number of planets with technological life
  double num_planets_with_technological_life = num_planets_with_intelligent_life * PROB_TECHNOLOGICAL_LIFE_PER_PLANET;

  // Calculate the number of planets with hostile life
  double num_planets_with_hostile_life = num_planets_with_technological_life * PROB_HOSTILE_LIFE_PER_PLANET;

  // Calculate the probability of an alien invasion
  double invasion_probability = num_planets_with_hostile_life / num_planets;

  return invasion_probability;
}

// Print the results of the calculation
void print_results(double invasion_probability) {
  printf("The probability of an alien invasion is %f\n", invasion_probability);
}

// Main function
int main() {
  // Calculate the invasion probability
  double invasion_probability = calculate_invasion_probability();

  // Print the results
  print_results(invasion_probability);

  return 0;
}