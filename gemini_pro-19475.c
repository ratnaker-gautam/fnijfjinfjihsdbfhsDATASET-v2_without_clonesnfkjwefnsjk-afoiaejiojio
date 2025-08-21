//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of time intervals
#define NUM_INTERVALS 10

// Define the minimum and maximum time values
#define MIN_TIME 0
#define MAX_TIME 100

// Define the probability of traveling to each time interval
#define PROBABILITIES {0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9, 1.0}

// Function to generate a random time interval
int generate_time_interval() {
  // Get a random number between 0 and 9
  int random_number = rand() % NUM_INTERVALS;

  // Return the corresponding time interval
  return random_number;
}

// Function to simulate time travel
void simulate_time_travel() {
  // Initialize the current time interval to 0
  int current_time_interval = 0;

  // Loop until the user decides to stop
  while (1) {
    // Get a random time interval
    int new_time_interval = generate_time_interval();

    // Check if the user wants to stop
    if (new_time_interval == -1) {
      break;
    }

    // Update the current time interval
    current_time_interval = new_time_interval;

    // Print the current time interval
    printf("Current time interval: %d\n", current_time_interval);
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Simulate time travel
  simulate_time_travel();

  return 0;
}