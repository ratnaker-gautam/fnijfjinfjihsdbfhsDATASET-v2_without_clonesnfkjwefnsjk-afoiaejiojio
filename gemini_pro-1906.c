//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

// Baggage types
#define REGULAR 0
#define FRAGILE 1
#define OVERSIZED 2
#define HAZARDOUS 3

// Baggage status
#define CHECKED_IN 0
#define IN_TRANSIT 1
#define DELIVERED 2

// Simulation parameters
#define NUM_BAGS 1000
#define NUM_FLIGHTS 10
#define NUM_CONVEYOR_BELTS 5

// Baggage structure
typedef struct baggage {
  int type;
  int status;
  int flight_num;
} baggage_t;

// Conveyor belt structure
typedef struct conveyor_belt {
  baggage_t* bags[100];
  int num_bags;
} conveyor_belt_t;

// Flight structure
typedef struct flight {
  int num_bags;
  baggage_t* bags[100];
} flight_t;

// Airport structure
typedef struct airport {
  conveyor_belt_t conveyor_belts[NUM_CONVEYOR_BELTS];
  flight_t flights[NUM_FLIGHTS];
  baggage_t bags[NUM_BAGS];
} airport_t;

// Initialize the airport
void init_airport(airport_t* airport) {
  // Initialize the conveyor belts
  for (int i = 0; i < NUM_CONVEYOR_BELTS; i++) {
    airport->conveyor_belts[i].num_bags = 0;
  }

  // Initialize the flights
  for (int i = 0; i < NUM_FLIGHTS; i++) {
    airport->flights[i].num_bags = 0;
  }

  // Initialize the bags
  for (int i = 0; i < NUM_BAGS; i++) {
    airport->bags[i].type = rand() % 4;
    airport->bags[i].status = CHECKED_IN;
    airport->bags[i].flight_num = rand() % NUM_FLIGHTS;
  }
}

// Simulate the baggage handling process
void simulate_baggage_handling(airport_t* airport) {
  // Check in the bags
  for (int i = 0; i < NUM_BAGS; i++) {
    if (airport->bags[i].status == CHECKED_IN) {
      // Move the bag to a conveyor belt
      conveyor_belt_t* conveyor_belt = &airport->conveyor_belts[rand() % NUM_CONVEYOR_BELTS];
      conveyor_belt->bags[conveyor_belt->num_bags++] = &airport->bags[i];

      // Update the bag's status
      airport->bags[i].status = IN_TRANSIT;
    }
  }

  // Transport the bags to the flights
  for (int i = 0; i < NUM_CONVEYOR_BELTS; i++) {
    conveyor_belt_t* conveyor_belt = &airport->conveyor_belts[i];

    for (int j = 0; j < conveyor_belt->num_bags; j++) {
      baggage_t* bag = conveyor_belt->bags[j];

      // Move the bag to the flight
      flight_t* flight = &airport->flights[bag->flight_num];
      flight->bags[flight->num_bags++] = bag;

      // Update the bag's status
      bag->status = DELIVERED;
    }

    // Clear the conveyor belt
    conveyor_belt->num_bags = 0;
  }
}

// Print the results of the simulation
void print_results(airport_t* airport) {
  // Print the number of bags for each flight
  for (int i = 0; i < NUM_FLIGHTS; i++) {
    printf("Flight %d: %d bags\n", i, airport->flights[i].num_bags);
  }

  // Print the number of bags for each conveyor belt
  for (int i = 0; i < NUM_CONVEYOR_BELTS; i++) {
    printf("Conveyor belt %d: %d bags\n", i, airport->conveyor_belts[i].num_bags);
  }
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the airport
  airport_t airport;
  init_airport(&airport);

  // Simulate the baggage handling process
  simulate_baggage_handling(&airport);

  // Print the results of the simulation
  print_results(&airport);

  return 0;
}