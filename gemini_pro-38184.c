//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of bags that can be processed per hour
#define MAX_BAGS_PER_HOUR 100

// Define the maximum number of hours that the simulation can run
#define MAX_HOURS 10

// Define the probability that a bag will be lost
#define PROBABILITY_OF_LOST_BAG 0.05

// Define the probability that a bag will be delayed
#define PROBABILITY_OF_DELAYED_BAG 0.10

// Define the average time (in minutes) that it takes to process a bag
#define AVERAGE_PROCESSING_TIME 10

// Define the standard deviation of the processing time
#define STANDARD_DEVIATION_OF_PROCESSING_TIME 2

// Define the maximum time (in minutes) that a bag can be delayed
#define MAX_DELAY_TIME 60

// Define the number of bags that are currently being processed
int num_bags_being_processed = 0;

// Define the number of bags that have been lost
int num_bags_lost = 0;

// Define the number of bags that have been delayed
int num_bags_delayed = 0;

// Define the total time (in minutes) that all bags have been delayed
int total_delay_time = 0;

// Define the random number generator
time_t t;

// Define the main function
int main() {
  // Initialize the random number generator
  srand((unsigned) time(&t));

  // Run the simulation for the specified number of hours
  for (int i = 0; i < MAX_HOURS; i++) {
    // Generate a random number of bags that arrive at the airport
    int num_bags_arriving = rand() % MAX_BAGS_PER_HOUR;

    // Process the bags that arrived at the airport
    for (int j = 0; j < num_bags_arriving; j++) {
      // Determine whether the bag will be lost
      if (rand() < PROBABILITY_OF_LOST_BAG) {
        num_bags_lost++;
      } else {
        // Determine whether the bag will be delayed
        if (rand() < PROBABILITY_OF_DELAYED_BAG) {
          // Generate a random delay time
          int delay_time = rand() % MAX_DELAY_TIME;

          total_delay_time += delay_time;

          // Increment the number of bags that have been delayed
          num_bags_delayed++;
        }

        // Increment the number of bags that are being processed
        num_bags_being_processed++;

        // Generate a random processing time
        int processing_time = rand() % AVERAGE_PROCESSING_TIME;

        // Wait for the bag to be processed
        sleep(processing_time);

        // Decrement the number of bags that are being processed
        num_bags_being_processed--;
      }
    }
  }

  // Print the results of the simulation
  printf("Number of bags processed: %d\n", num_bags_being_processed);
  printf("Number of bags lost: %d\n", num_bags_lost);
  printf("Number of bags delayed: %d\n", num_bags_delayed);
  printf("Total delay time: %d minutes\n", total_delay_time);

  return 0;
}