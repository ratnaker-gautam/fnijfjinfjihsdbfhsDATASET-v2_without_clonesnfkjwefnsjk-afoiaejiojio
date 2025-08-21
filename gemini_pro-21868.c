//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the probabilities of various events
#define PROB_LIFE_IN_UNIVERSE 0.2
#define PROB_INTELLIGENT_LIFE 0.1
#define PROB_TECH_CIVILIZATION 0.05
#define PROB_VISIT_EARTH 0.01

// Function to calculate the probability of an alien invasion
double alien_invasion_probability() {
  // Calculate the probability of life in the universe
  double prob_life = PROB_LIFE_IN_UNIVERSE;

  // Calculate the probability of intelligent life
  double prob_intelligent = prob_life * PROB_INTELLIGENT_LIFE;

  // Calculate the probability of a technological civilization
  double prob_tech = prob_intelligent * PROB_TECH_CIVILIZATION;

  // Calculate the probability of an alien visit to Earth
  double prob_visit = prob_tech * PROB_VISIT_EARTH;

  // Return the probability of an alien invasion
  return prob_visit;
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Calculate the probability of an alien invasion
  double prob_invasion = alien_invasion_probability();

  // Print the probability of an alien invasion
  printf("The probability of an alien invasion is: %.2f%%\n", prob_invasion * 100);

  // Generate a random number to determine if an invasion will occur
  int invasion_roll = rand() % 100;

  // Check if an invasion will occur
  if (invasion_roll < prob_invasion * 100) {
    printf("Prepare for an alien invasion!\n");
  } else {
    printf("Whew! No alien invasion today.\n");
  }

  return 0;
}