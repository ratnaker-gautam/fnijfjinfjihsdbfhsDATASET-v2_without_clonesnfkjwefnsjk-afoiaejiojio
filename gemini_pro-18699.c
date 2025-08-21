//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the probability of an alien invasion as a function of the distance from Earth
double alienInvasionProbability(double distance) {
  return 1 / (1 + exp(-distance / 1000));
}

// Calculate the probability of an alien invasion given the distance from Earth
double calculateAlienInvasionProbability(double distance) {
  if (distance < 0) {
    fprintf(stderr, "Error: Distance must be non-negative.\n");
    exit(EXIT_FAILURE);
  }

  double probability = alienInvasionProbability(distance);

  printf("The probability of an alien invasion given the distance from Earth %f is %f.\n", distance, probability);

  return probability;
}

// Generate a random number between 0 and 1
double generateRandomNumber() {
  return (double)rand() / RAND_MAX;
}

// Simulate an alien invasion
int simulateAlienInvasion(double distance) {
  double probability = calculateAlienInvasionProbability(distance);

  // Generate a random number to determine if an invasion will occur
  double randomNumber = generateRandomNumber();

  if (randomNumber < probability) {
    printf("An alien invasion has occurred!\n");
    return 1;
  } else {
    printf("No alien invasion occurred.\n");
    return 0;
  }
}

// Main function
int main() {
  // Set the distance from Earth in light years
  double distance = 1000;

  // Simulate an alien invasion
  int invasionOccurred = simulateAlienInvasion(distance);

  return 0;
}