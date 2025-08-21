//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CHECKIN_COUNTERS 5
#define NUM_BAGGAGE_CLAIM_CONVEYORS 3

// Baggage status
enum bag_status {
  CHECKED_IN,
  IN_TRANSIT,
  CLAIMED
};

// Baggage type
enum bag_type {
  REGULAR,
  OVERSIZE,
  FRAGILE
};

// Baggage struct
struct baggage {
  int id;
  enum bag_status status;
  enum bag_type type;
  int weight;
};

// Check-in counter struct
struct checkin_counter {
  int id;
  int num_bags_checked_in;
};

// Baggage claim conveyor struct
struct baggage_claim_conveyor {
  int id;
  int num_bags_claimed;
};

// Airport baggage handling simulation
int main() {
  // Initialize random number generator
  srand(time(NULL));

  // Create baggage
  struct baggage bags[NUM_BAGS];
  for (int i = 0; i < NUM_BAGS; i++) {
    bags[i].id = i;
    bags[i].status = CHECKED_IN;
    bags[i].type = rand() % 3;
    bags[i].weight = rand() % 50 + 1;
  }

  // Create check-in counters
  struct checkin_counter checkin_counters[NUM_CHECKIN_COUNTERS];
  for (int i = 0; i < NUM_CHECKIN_COUNTERS; i++) {
    checkin_counters[i].id = i;
    checkin_counters[i].num_bags_checked_in = 0;
  }

  // Create baggage claim conveyors
  struct baggage_claim_conveyor baggage_claim_conveyors[NUM_BAGGAGE_CLAIM_CONVEYORS];
  for (int i = 0; i < NUM_BAGGAGE_CLAIM_CONVEYORS; i++) {
    baggage_claim_conveyors[i].id = i;
    baggage_claim_conveyors[i].num_bags_claimed = 0;
  }

  // Simulate baggage handling
  for (int i = 0; i < NUM_BAGS; i++) {
    // Check in baggage
    int checkin_counter_id = rand() % NUM_CHECKIN_COUNTERS;
    checkin_counters[checkin_counter_id].num_bags_checked_in++;
    bags[i].status = IN_TRANSIT;

    // Transport baggage to baggage claim conveyor
    int baggage_claim_conveyor_id = rand() % NUM_BAGGAGE_CLAIM_CONVEYORS;
    bags[i].status = CLAIMED;
    baggage_claim_conveyors[baggage_claim_conveyor_id].num_bags_claimed++;
  }

  // Print statistics
  printf("Baggage handling statistics:\n");
  printf("----------------------------\n");
  printf("Total number of bags: %d\n", NUM_BAGS);
  printf("Total number of check-in counters: %d\n", NUM_CHECKIN_COUNTERS);
  printf("Total number of baggage claim conveyors: %d\n", NUM_BAGGAGE_CLAIM_CONVEYORS);
  printf("\n");
  printf("Check-in counter statistics:\n");
  printf("----------------------------\n");
  for (int i = 0; i < NUM_CHECKIN_COUNTERS; i++) {
    printf("Check-in counter %d: %d bags checked in\n", checkin_counters[i].id, checkin_counters[i].num_bags_checked_in);
  }
  printf("\n");
  printf("Baggage claim conveyor statistics:\n");
  printf("-----------------------------\n");
  for (int i = 0; i < NUM_BAGGAGE_CLAIM_CONVEYORS; i++) {
    printf("Baggage claim conveyor %d: %d bags claimed\n", baggage_claim_conveyors[i].id, baggage_claim_conveyors[i].num_bags_claimed);
  }

  return 0;
}