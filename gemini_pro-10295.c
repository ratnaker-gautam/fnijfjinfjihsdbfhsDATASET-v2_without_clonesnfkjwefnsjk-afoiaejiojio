//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: scientific
#include <stdio.h>
#include <math.h>

// Define the probability of an alien invasion as a function of the number of stars in the Milky Way galaxy.
double alienInvasionProbability(int numStars) {
  // The probability of an alien invasion is proportional to the number of stars in the galaxy.
  return numStars * 1e-12;
}

// Define the probability of a star having a habitable planet as a function of its spectral type.
double habitablePlanetProbability(char spectralType) {
  // The probability of a star having a habitable planet is dependent on its spectral type.
  switch (spectralType) {
    case 'G':
      return 0.1;
    case 'K':
      return 0.05;
    case 'M':
      return 0.01;
    default:
      return 0.0;
  }
}

// Define the probability of an alien civilization developing on a habitable planet as a function of the planet's age.
double alienCivilizationProbability(int planetAge) {
  // The probability of an alien civilization developing on a habitable planet is dependent on the planet's age.
  return 1 - exp(-planetAge / 1e9);
}

// Define the probability of an alien civilization being hostile as a function of its technological level.
double hostileAlienCivilizationProbability(int techLevel) {
  // The probability of an alien civilization being hostile is dependent on its technological level.
  return techLevel / 10;
}

// Define the probability of an alien invasion given the probability of an alien civilization being hostile.
double alienInvasionProbabilityGivenHostility(double hostilityProbability) {
  // The probability of an alien invasion is proportional to the probability of an alien civilization being hostile.
  return hostilityProbability * 0.5;
}

// Main function.
int main() {
  // Define the number of stars in the Milky Way galaxy.
  int numStars = 1000000000000;

  // Define the spectral type of the star.
  char spectralType = 'G';

  // Define the age of the planet in years.
  int planetAge = 1e9;

  // Define the technological level of the alien civilization.
  int techLevel = 5;

  // Calculate the probability of an alien invasion.
  double invasionProbability = alienInvasionProbability(numStars) * habitablePlanetProbability(spectralType) * alienCivilizationProbability(planetAge) * hostileAlienCivilizationProbability(techLevel) * alienInvasionProbabilityGivenHostility(hostileAlienCivilizationProbability(techLevel));

  // Print the probability of an alien invasion.
  printf("The probability of an alien invasion is %f.\n", invasionProbability);

  return 0;
}