//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of years to travel
#define MAX_YEARS 100

// Define the minimum number of years to travel
#define MIN_YEARS 1

// Define the number of possible destinations
#define NUM_DESTINATIONS 4

// Define the possible destinations
const char *destinations[] = {"Ancient Egypt", "The Middle Ages", "The Victorian Era", "The Future"};

// Define the probability of traveling to each destination
const double probabilities[] = {0.25, 0.25, 0.25, 0.25};

// Get a random number between two values
double get_random_number(double min, double max) {
  return (double)rand() / (double)RAND_MAX * (max - min) + min;
}

// Choose a destination based on the probabilities
const char *choose_destination() {
  // Get a random number between 0 and 1
  double random_number = get_random_number(0.0, 1.0);

  // Loop through the destinations and probabilities
  for (int i = 0; i < NUM_DESTINATIONS; i++) {
    // If the random number is less than the cumulative probability of the current destination,
    // then return the current destination
    if (random_number < probabilities[i]) {
      return destinations[i];
    }

    // Add the probability of the current destination to the cumulative probability
    random_number -= probabilities[i];
  }

  // If no destination is chosen, then return NULL
  return NULL;
}

// Get the number of years to travel
int get_num_years() {
  // Get a random number between the minimum and maximum number of years
  int num_years = (int)get_random_number(MIN_YEARS, MAX_YEARS);

  return num_years;
}

// Print the time travel simulation results
void print_results(const char *destination, int num_years) {
  // Print the destination
  printf("Destination: %s\n", destination);

  // Print the number of years
  printf("Number of years: %d\n", num_years);
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Get the destination
  const char *destination = choose_destination();

  // Get the number of years
  int num_years = get_num_years();

  // Print the results
  print_results(destination, num_years);

  // Return 0
  return 0;
}