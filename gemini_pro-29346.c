//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Declare the constants used in the calculation
#define NUM_PLANETS_IN_GALAXY 1000000000000
#define NUM_STARS_IN_GALAXY 1000000000000000000
#define PROBABILITY_OF_LIFE_PER_PLANET 0.1
#define PROBABILITY_OF_INTELLIGENT_LIFE_PER_PLANET 0.01
#define PROBABILITY_OF_TECHNOLOGICALLY_ADVANCED_LIFE_PER_PLANET 0.001
#define PROBABILITY_OF_INVASIVE_LIFE_PER_PLANET 0.0001

// Declare the functions used in the calculation
double calculateProbabilityOfAlienInvasion(void);
void printProbabilityOfAlienInvasion(double probability);

// Define the main function
int main(void) {
  // Seed the random number generator
  srand(time(NULL));

  // Calculate the probability of alien invasion
  double probability = calculateProbabilityOfAlienInvasion();

  // Print the probability of alien invasion
  printProbabilityOfAlienInvasion(probability);

  return 0;
}

// Define the function to calculate the probability of alien invasion
double calculateProbabilityOfAlienInvasion(void) {
  // Calculate the number of planets in the galaxy
  double numPlanets = NUM_PLANETS_IN_GALAXY;

  // Calculate the number of stars in the galaxy
  double numStars = NUM_STARS_IN_GALAXY;

  // Calculate the probability of life per planet
  double probabilityOfLife = PROBABILITY_OF_LIFE_PER_PLANET;

  // Calculate the probability of intelligent life per planet
  double probabilityOfIntelligentLife = PROBABILITY_OF_INTELLIGENT_LIFE_PER_PLANET;

  // Calculate the probability of technologically advanced life per planet
  double probabilityOfTechnologicallyAdvancedLife = PROBABILITY_OF_TECHNOLOGICALLY_ADVANCED_LIFE_PER_PLANET;

  // Calculate the probability of invasive life per planet
  double probabilityOfInvasiveLife = PROBABILITY_OF_INVASIVE_LIFE_PER_PLANET;

  // Calculate the probability of alien invasion
  double probability = numPlanets * probabilityOfLife * probabilityOfIntelligentLife * probabilityOfTechnologicallyAdvancedLife * probabilityOfInvasiveLife;

  return probability;
}

// Define the function to print the probability of alien invasion
void printProbabilityOfAlienInvasion(double probability) {
  // Print the probability of alien invasion
  printf("The probability of alien invasion is %f\n", probability);
}