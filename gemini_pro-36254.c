//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the constants used in the calculation
#define NUM_STARS_IN_MILKY_WAY 100000000000
#define NUM_STARS_WITH_PLANETS 0.5
#define PROB_OF_LIFE_ON_PLANET 0.1
#define PROB_OF_INTELLIGENT_LIFE 0.01
#define PROB_OF_TECHNOLOGICAL_CIVILIZATION 0.001
#define PROB_OF_ALIENS_VISITING_EARTH 0.1

// Declare the functions used in the program
double calculate_prob_of_alien_invasion(void);
void print_result(double prob_of_alien_invasion);

// Define the main function
int main(void) {
  // Calculate the probability of an alien invasion
  double prob_of_alien_invasion = calculate_prob_of_alien_invasion();

  // Print the result
  print_result(prob_of_alien_invasion);

  return 0;
}

// Define the function to calculate the probability of an alien invasion
double calculate_prob_of_alien_invasion(void) {
  // Calculate the number of stars in the Milky Way with planets
  double num_stars_with_planets = NUM_STARS_IN_MILKY_WAY * NUM_STARS_WITH_PLANETS;

  // Calculate the number of stars with planets that have life
  double num_stars_with_life = num_stars_with_planets * PROB_OF_LIFE_ON_PLANET;

  // Calculate the number of stars with planets that have intelligent life
  double num_stars_with_intelligent_life = num_stars_with_life * PROB_OF_INTELLIGENT_LIFE;

  // Calculate the number of stars with planets that have technological civilizations
  double num_stars_with_technological_civilizations = num_stars_with_intelligent_life * PROB_OF_TECHNOLOGICAL_CIVILIZATION;

  // Calculate the probability of aliens visiting Earth
  double prob_of_aliens_visiting_earth = num_stars_with_technological_civilizations * PROB_OF_ALIENS_VISITING_EARTH;

  // Return the probability of an alien invasion
  return prob_of_aliens_visiting_earth;
}

// Define the function to print the result
void print_result(double prob_of_alien_invasion) {
  // Print the probability of an alien invasion
  printf("The probability of an alien invasion is %f\n", prob_of_alien_invasion);
}