//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define some constants
#define MAX_STARS 1000000
#define MAX_PLANETS 10
#define MAX_ALIENS 100

// Declare some global variables
int num_stars;
int num_planets;
int num_aliens;
double prob_star_has_planets;
double prob_planet_has_aliens;

// Function to calculate the probability of an alien invasion
double calculate_invasion_probability() {
  // Calculate the probability that a star has at least one planet
  double prob_star_has_planets = 1 - pow((1 - prob_star_has_planets), num_stars);

  // Calculate the probability that a planet has at least one alien
  double prob_planet_has_aliens = 1 - pow((1 - prob_planet_has_aliens), num_planets);

  // Calculate the probability of an alien invasion
  double invasion_probability = prob_star_has_planets * prob_planet_has_aliens * num_aliens;

  return invasion_probability;
}

// Main function
int main() {
  // Get the input values from the user
  printf("Enter the number of stars: ");
  scanf("%d", &num_stars);

  printf("Enter the number of planets per star: ");
  scanf("%d", &num_planets);

  printf("Enter the number of aliens per planet: ");
  scanf("%d", &num_aliens);

  printf("Enter the probability that a star has at least one planet: ");
  scanf("%lf", &prob_star_has_planets);

  printf("Enter the probability that a planet has at least one alien: ");
  scanf("%lf", &prob_planet_has_aliens);

  // Calculate the probability of an alien invasion
  double invasion_probability = calculate_invasion_probability();

  // Print the results
  printf("The probability of an alien invasion is: %.2f%%\n", invasion_probability * 100);

  return 0;
}