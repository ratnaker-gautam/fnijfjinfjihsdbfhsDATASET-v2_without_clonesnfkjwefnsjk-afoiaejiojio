//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CHECK_IN_COUNTERS 5
#define NUM_BAGGAGE_CLAIM_BELTS 3

// Baggage status
typedef enum {
  CHECK_IN,
  IN_TRANSIT,
  BAGGAGE_CLAIM
} baggage_status;

// Baggage
typedef struct {
  int id;
  baggage_status status;
  int check_in_counter;
  int baggage_claim_belt;
} baggage;

// Airport simulation
typedef struct {
  baggage bags[NUM_BAGS];
  int check_in_counters[NUM_CHECK_IN_COUNTERS];
  int baggage_claim_belts[NUM_BAGGAGE_CLAIM_BELTS];
} airport;

// Initialize the airport simulation
void init_airport(airport *apt) {
  // Initialize the bags
  for (int i = 0; i < NUM_BAGS; i++) {
    apt->bags[i].id = i;
    apt->bags[i].status = CHECK_IN;
    apt->bags[i].check_in_counter = -1;
    apt->bags[i].baggage_claim_belt = -1;
  }

  // Initialize the check-in counters
  for (int i = 0; i < NUM_CHECK_IN_COUNTERS; i++) {
    apt->check_in_counters[i] = 0;
  }

  // Initialize the baggage claim belts
  for (int i = 0; i < NUM_BAGGAGE_CLAIM_BELTS; i++) {
    apt->baggage_claim_belts[i] = 0;
  }
}

// Check in a bag
void check_in_bag(airport *apt, baggage *bag) {
  // Find an available check-in counter
  int check_in_counter = -1;
  for (int i = 0; i < NUM_CHECK_IN_COUNTERS; i++) {
    if (apt->check_in_counters[i] == 0) {
      check_in_counter = i;
      break;
    }
  }

  // If no check-in counter is available, wait
  if (check_in_counter == -1) {
    return;
  }

  // Check in the bag
  bag->status = IN_TRANSIT;
  bag->check_in_counter = check_in_counter;
  apt->check_in_counters[check_in_counter]++;
}

// Move a bag to the baggage claim belt
void move_bag_to_baggage_claim(airport *apt, baggage *bag) {
  // Find an available baggage claim belt
  int baggage_claim_belt = -1;
  for (int i = 0; i < NUM_BAGGAGE_CLAIM_BELTS; i++) {
    if (apt->baggage_claim_belts[i] == 0) {
      baggage_claim_belt = i;
      break;
    }
  }

  // If no baggage claim belt is available, wait
  if (baggage_claim_belt == -1) {
    return;
  }

  // Move the bag to the baggage claim belt
  bag->status = BAGGAGE_CLAIM;
  bag->baggage_claim_belt = baggage_claim_belt;
  apt->baggage_claim_belts[baggage_claim_belt]++;
}

// Claim a bag
void claim_bag(airport *apt, baggage *bag) {
  // Find the baggage claim belt for the bag
  int baggage_claim_belt = bag->baggage_claim_belt;

  // If the bag is not on the baggage claim belt, wait
  if (apt->baggage_claim_belts[baggage_claim_belt] == 0) {
    return;
  }

  // Claim the bag
  bag->status = CHECK_IN;
  apt->baggage_claim_belts[baggage_claim_belt]--;
}

// Simulate the airport
void simulate_airport(airport *apt) {
  // Initialize the random number generator
  srand(time(NULL));

  // Simulate the airport for a period of time
  for (int i = 0; i < 1000; i++) {
    // Check in a bag
    int bag_id = rand() % NUM_BAGS;
    check_in_bag(apt, &apt->bags[bag_id]);

    // Move a bag to the baggage claim belt
    bag_id = rand() % NUM_BAGS;
    move_bag_to_baggage_claim(apt, &apt->bags[bag_id]);

    // Claim a bag
    bag_id = rand() % NUM_BAGS;
    claim_bag(apt, &apt->bags[bag_id]);
  }
}

// Print the airport simulation
void print_airport(airport *apt) {
  // Print the bags
  printf("Bags:\n");
  for (int i = 0; i < NUM_BAGS; i++) {
    printf("Bag %d: status = %d, check_in_counter = %d, baggage_claim_belt = %d\n",
           apt->bags[i].id, apt->bags[i].status, apt->bags[i].check_in_counter, apt->bags[i].baggage_claim_belt);
  }

  // Print the check-in counters
  printf("Check-in counters:\n");
  for (int i = 0; i < NUM_CHECK_IN_COUNTERS; i++) {
    printf("Check-in counter %d: %d bags\n", i, apt->check_in_counters[i]);
  }

  // Print the baggage claim belts
  printf("Baggage claim belts:\n");
  for (int i = 0; i < NUM_BAGGAGE_CLAIM_BELTS; i++) {
    printf("Baggage claim belt %d: %d bags\n", i, apt->baggage_claim_belts[i]);
  }
}

// Main function
int main() {
  // Initialize the airport simulation
  airport apt;
  init_airport(&apt);

  // Simulate the airport
  simulate_airport(&apt);

  // Print the airport simulation
  print_airport(&apt);

  return 0;
}