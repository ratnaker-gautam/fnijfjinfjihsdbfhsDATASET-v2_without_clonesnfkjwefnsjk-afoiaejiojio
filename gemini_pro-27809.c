//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define NUM_BAGS 100
#define NUM_CHECK_IN_COUNTERS 5
#define NUM_BAGGAGE_CLAIM_CONVEYORS 3
#define MAX_FLIGHT_DELAY 30 // in minutes
#define MAX_BAG_WEIGHT 50 // in kilograms

// Data structures
typedef struct Bag {
  int id;
  int weight;
  int flight_number;
  int check_in_counter;
  int baggage_claim_conveyor;
  int status; // 0 = checked in, 1 = on conveyor, 2 = claimed
} Bag;

typedef struct CheckInCounter {
  int id;
  int num_bags;
  int total_weight;
} CheckInCounter;

typedef struct BaggageClaimConveyor {
  int id;
  int num_bags;
  int total_weight;
} BaggageClaimConveyor;

typedef struct Airport {
  Bag bags[NUM_BAGS];
  CheckInCounter check_in_counters[NUM_CHECK_IN_COUNTERS];
  BaggageClaimConveyor baggage_claim_conveyors[NUM_BAGGAGE_CLAIM_CONVEYORS];
} Airport;

// Function declarations
void initialize_airport(Airport *airport);
void check_in_bags(Airport *airport);
void move_bags_to_conveyors(Airport *airport);
void claim_bags(Airport *airport);
void print_airport_status(Airport *airport);

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the airport
  Airport airport;
  initialize_airport(&airport);

  // Check in the bags
  check_in_bags(&airport);

  // Move the bags to the conveyors
  move_bags_to_conveyors(&airport);

  // Claim the bags
  claim_bags(&airport);

  // Print the airport status
  print_airport_status(&airport);

  return 0;
}

// Function definitions
void initialize_airport(Airport *airport) {
  // Initialize the bags
  for (int i = 0; i < NUM_BAGS; i++) {
    airport->bags[i].id = i;
    airport->bags[i].weight = rand() % MAX_BAG_WEIGHT + 1;
    airport->bags[i].flight_number = rand() % 1000 + 1;
    airport->bags[i].check_in_counter = rand() % NUM_CHECK_IN_COUNTERS;
    airport->bags[i].baggage_claim_conveyor = rand() % NUM_BAGGAGE_CLAIM_CONVEYORS;
    airport->bags[i].status = 0;
  }

  // Initialize the check-in counters
  for (int i = 0; i < NUM_CHECK_IN_COUNTERS; i++) {
    airport->check_in_counters[i].id = i;
    airport->check_in_counters[i].num_bags = 0;
    airport->check_in_counters[i].total_weight = 0;
  }

  // Initialize the baggage claim conveyors
  for (int i = 0; i < NUM_BAGGAGE_CLAIM_CONVEYORS; i++) {
    airport->baggage_claim_conveyors[i].id = i;
    airport->baggage_claim_conveyors[i].num_bags = 0;
    airport->baggage_claim_conveyors[i].total_weight = 0;
  }
}

void check_in_bags(Airport *airport) {
  // For each bag, check it in
  for (int i = 0; i < NUM_BAGS; i++) {
    // Find the check-in counter for the bag
    CheckInCounter *check_in_counter = &airport->check_in_counters[airport->bags[i].check_in_counter];

    // Increment the number of bags checked in at the counter
    check_in_counter->num_bags++;

    // Increment the total weight of bags checked in at the counter
    check_in_counter->total_weight += airport->bags[i].weight;

    // Update the status of the bag
    airport->bags[i].status = 1;
  }
}

void move_bags_to_conveyors(Airport *airport) {
  // For each bag, move it to the conveyor
  for (int i = 0; i < NUM_BAGS; i++) {
    // Find the baggage claim conveyor for the bag
    BaggageClaimConveyor *baggage_claim_conveyor = &airport->baggage_claim_conveyors[airport->bags[i].baggage_claim_conveyor];

    // Increment the number of bags on the conveyor
    baggage_claim_conveyor->num_bags++;

    // Increment the total weight of bags on the conveyor
    baggage_claim_conveyor->total_weight += airport->bags[i].weight;

    // Update the status of the bag
    airport->bags[i].status = 2;
  }
}

void claim_bags(Airport *airport) {
  // For each bag, claim it
  for (int i = 0; i < NUM_BAGS; i++) {
    // Update the status of the bag
    airport->bags[i].status = 3;
  }
}

void print_airport_status(Airport *airport) {
  // Print the status of the airport
  printf("Airport status:\n");

  // Print the status of the bags
  printf("Bags:\n");
  for (int i = 0; i < NUM_BAGS; i++) {
    printf("  Bag %d: weight = %d kg, flight number = %d, check-in counter = %d, baggage claim conveyor = %d, status = %d\n",
      airport->bags[i].id, airport->bags[i].weight, airport->bags[i].flight_number, airport->bags[i].check_in_counter, airport->bags[i].baggage_claim_conveyor, airport->bags[i].status);
  }

  // Print the status of the check-in counters
  printf("Check-in counters:\n");
  for (int i = 0; i < NUM_CHECK_IN_COUNTERS; i++) {
    printf("  Check-in counter %d: num bags = %d, total weight = %d kg\n",
      airport->check_in_counters[i].id, airport->check_in_counters[i].num_bags, airport->check_in_counters[i].total_weight);
  }

  // Print the status of the baggage claim conveyors
  printf("Baggage claim conveyors:\n");
  for (int i = 0; i < NUM_BAGGAGE_CLAIM_CONVEYORS; i++) {
    printf("  Baggage claim conveyor %d: num bags = %d, total weight = %d kg\n",
      airport->baggage_claim_conveyors[i].id, airport->baggage_claim_conveyors[i].num_bags, airport->baggage_claim_conveyors[i].total_weight);
  }
}