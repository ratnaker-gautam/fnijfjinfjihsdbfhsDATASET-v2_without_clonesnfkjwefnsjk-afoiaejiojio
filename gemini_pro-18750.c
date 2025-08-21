//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Global constants
const int NUM_STARS = 1000000000; // Estimated number of stars in the Milky Way
const int NUM_PLANETS = 10; // Estimated number of planets per star
const int NUM_INTELLIGENT_CIVILIZATIONS = 1; // Estimated number of intelligent civilizations per planet
const int NUM_YEARS_PER_INVASION = 1000000; // Estimated number of years between alien invasions

// Function to calculate the probability of an alien invasion
double calculate_invasion_probability(int num_stars, int num_planets, int num_intelligent_civilizations, int num_years_per_invasion) {
  // Calculate the number of intelligent civilizations in the Milky Way
  int num_intelligent_civilizations_milky_way = num_stars * num_planets * num_intelligent_civilizations;

  // Calculate the probability of an alien invasion in one year
  double probability_of_invasion_per_year = 1.0 / num_years_per_invasion;

  // Calculate the probability of an alien invasion in the next 100 years
  double probability_of_invasion_next_100_years = 1.0 - pow(1.0 - probability_of_invasion_per_year, 100);

  return probability_of_invasion_next_100_years;
}

// Function to print the results of the calculation
void print_results(double probability_of_invasion_next_100_years) {
  printf("The probability of an alien invasion in the next 100 years is: %.2f%%\n", probability_of_invasion_next_100_years * 100.0);
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Get the user's input
  int num_stars;
  printf("Enter the estimated number of stars in the Milky Way: ");
  scanf("%d", &num_stars);

  int num_planets;
  printf("Enter the estimated number of planets per star: ");
  scanf("%d", &num_planets);

  int num_intelligent_civilizations;
  printf("Enter the estimated number of intelligent civilizations per planet: ");
  scanf("%d", &num_intelligent_civilizations);

  int num_years_per_invasion;
  printf("Enter the estimated number of years between alien invasions: ");
  scanf("%d", &num_years_per_invasion);

  // Calculate the probability of an alien invasion
  double probability_of_invasion_next_100_years = calculate_invasion_probability(num_stars, num_planets, num_intelligent_civilizations, num_years_per_invasion);

  // Print the results of the calculation
  print_results(probability_of_invasion_next_100_years);

  return 0;
}