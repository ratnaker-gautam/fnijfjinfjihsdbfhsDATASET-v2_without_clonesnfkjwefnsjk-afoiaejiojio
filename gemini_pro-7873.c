//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Declare the function prototypes
double calculateProbability(double, double, double, double);
void printResults(double);

// Define the main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Declare the variables
  double distanceToNearestStarSystem;
  double starSystemDensity;
  double probabilityOfIntelligentLife;
  double probabilityOfAlienInvasion;

  // Get the user input
  printf("Enter the distance to the nearest star system (in light years): ");
  scanf("%lf", &distanceToNearestStarSystem);
  printf("Enter the star system density (in systems per cubic parsec): ");
  scanf("%lf", &starSystemDensity);
  printf("Enter the probability of intelligent life (as a percentage): ");
  scanf("%lf", &probabilityOfIntelligentLife);
  printf("Enter the probability of alien invasion (as a percentage): ");
  scanf("%lf", &probabilityOfAlienInvasion);

  // Calculate the probability of alien invasion
  double probability = calculateProbability(distanceToNearestStarSystem, starSystemDensity, probabilityOfIntelligentLife, probabilityOfAlienInvasion);

  // Print the results
  printResults(probability);

  return 0;
}

// Define the function to calculate the probability of alien invasion
double calculateProbability(double distanceToNearestStarSystem, double starSystemDensity, double probabilityOfIntelligentLife, double probabilityOfAlienInvasion) {
  // Calculate the volume of a sphere with the given radius
  double volume = (4.0 / 3.0) * M_PI * pow(distanceToNearestStarSystem, 3);

  // Calculate the number of star systems in the given volume
  double numberOfStarSystems = volume * starSystemDensity;

  // Calculate the number of star systems with intelligent life
  double numberOfIntelligentStarSystems = numberOfStarSystems * probabilityOfIntelligentLife / 100.0;

  // Calculate the probability of alien invasion
  double probability = numberOfIntelligentStarSystems * probabilityOfAlienInvasion / 100.0;

  return probability;
}

// Define the function to print the results
void printResults(double probability) {
  // Print the probability of alien invasion
  printf("The probability of alien invasion is: %f%%\n", probability * 100.0);
}