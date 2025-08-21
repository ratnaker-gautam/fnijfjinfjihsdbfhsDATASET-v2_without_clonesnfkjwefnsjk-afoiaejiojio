//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of bags that can be processed per hour
#define MAX_BAGS_PER_HOUR 1000

// Define the maximum number of hours that the simulation will run
#define MAX_HOURS 10

// Define the probability of a bag being delayed
#define DELAY_PROBABILITY 0.1

// Define the probability of a bag being lost
#define LOST_PROBABILITY 0.01

// Define the number of baggage handlers
#define NUM_HANDLERS 10

// Define the number of baggage claim areas
#define NUM_CLAIM_AREAS 5

// Define the maximum number of bags that can be stored in a baggage claim area
#define MAX_BAGS_IN_CLAIM_AREA 100

// Define the structure of a bag
typedef struct bag {
  int id;
  int flight_number;
  int claim_area;
  int status; // 0 = on time, 1 = delayed, 2 = lost
} bag;

// Define the structure of a baggage handler
typedef struct baggage_handler {
  int id;
  int num_bags_processed;
} baggage_handler;

// Define the structure of a baggage claim area
typedef struct baggage_claim_area {
  int id;
  int num_bags;
} baggage_claim_area;

// Create an array of bags
bag bags[MAX_BAGS_PER_HOUR * MAX_HOURS];

// Create an array of baggage handlers
baggage_handler baggage_handlers[NUM_HANDLERS];

// Create an array of baggage claim areas
baggage_claim_area baggage_claim_areas[NUM_CLAIM_AREAS];

// Initialize the simulation
void initialize_simulation() {
  // Set the random seed
  srand(time(NULL));

  // Initialize the bags
  for (int i = 0; i < MAX_BAGS_PER_HOUR * MAX_HOURS; i++) {
    bags[i].id = i;
    bags[i].flight_number = rand() % 1000;
    bags[i].claim_area = rand() % NUM_CLAIM_AREAS;
    bags[i].status = 0;
  }

  // Initialize the baggage handlers
  for (int i = 0; i < NUM_HANDLERS; i++) {
    baggage_handlers[i].id = i;
    baggage_handlers[i].num_bags_processed = 0;
  }

  // Initialize the baggage claim areas
  for (int i = 0; i < NUM_CLAIM_AREAS; i++) {
    baggage_claim_areas[i].id = i;
    baggage_claim_areas[i].num_bags = 0;
  }
}

// Run the simulation
void run_simulation() {
  // Loop through the hours of the simulation
  for (int hour = 0; hour < MAX_HOURS; hour++) {
    // Process the bags for the hour
    for (int i = 0; i < MAX_BAGS_PER_HOUR; i++) {
      // Get the bag
      bag *bag = &bags[i + hour * MAX_BAGS_PER_HOUR];

      // Check if the bag is delayed
      if (rand() < DELAY_PROBABILITY) {
        bag->status = 1;
      }

      // Check if the bag is lost
      if (rand() < LOST_PROBABILITY) {
        bag->status = 2;
      }

      // Assign the bag to a baggage handler
      baggage_handler *handler = &baggage_handlers[rand() % NUM_HANDLERS];

      // Increment the number of bags processed by the handler
      handler->num_bags_processed++;

      // Store the bag in the baggage claim area
      baggage_claim_area *claim_area = &baggage_claim_areas[bag->claim_area];

      // Increment the number of bags in the claim area
      claim_area->num_bags++;
    }

    // Print the status of the simulation
    printf("Hour %d:\n", hour + 1);
    printf("  Bags processed: %d\n", hour * MAX_BAGS_PER_HOUR + MAX_BAGS_PER_HOUR);
    printf("  Bags delayed: %d\n", hour * MAX_BAGS_PER_HOUR + MAX_BAGS_PER_HOUR * DELAY_PROBABILITY);
    printf("  Bags lost: %d\n", hour * MAX_BAGS_PER_HOUR + MAX_BAGS_PER_HOUR * LOST_PROBABILITY);
    printf("  Bags in claim areas:\n");
    for (int i = 0; i < NUM_CLAIM_AREAS; i++) {
      printf("    Claim area %d: %d bags\n", i + 1, baggage_claim_areas[i].num_bags);
    }
  }
}

// Main function
int main() {
  // Initialize the simulation
  initialize_simulation();

  // Run the simulation
  run_simulation();

  return 0;
}