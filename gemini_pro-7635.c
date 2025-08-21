//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of bags and the number of conveyor belts
#define NUM_BAGS 1000
#define NUM_CONVEYORS 5

// Define the probability of a bag being placed on each conveyor belt
double conveyor_probs[NUM_CONVEYORS] = {0.2, 0.3, 0.25, 0.15, 0.1};

// Define the probability of a bag being delayed on each conveyor belt
double delay_probs[NUM_CONVEYORS] = {0.05, 0.1, 0.075, 0.025, 0.0};

// Define the maximum delay time for each conveyor belt
int max_delays[NUM_CONVEYORS] = {10, 15, 12, 5, 0};

// Define the time it takes for a bag to travel on each conveyor belt
int travel_times[NUM_CONVEYORS] = {10, 12, 11, 8, 6};

// Generate a random number between 0 and 1
double rand_double() {
  return (double)rand() / RAND_MAX;
}

// Generate a random integer between 0 and n-1
int rand_int(int n) {
  return rand() % n;
}

// Simulate the movement of a single bag through the baggage handling system
void simulate_bag(int bag_num) {
  // Choose a conveyor belt for the bag to be placed on
  int conveyor_num = rand_int(NUM_CONVEYORS);

  // Determine if the bag will be delayed on the conveyor belt
  double delay_prob = delay_probs[conveyor_num];
  int delay = 0;
  if (rand_double() < delay_prob) {
    delay = rand_int(max_delays[conveyor_num]);
  }

  // Calculate the total time it takes for the bag to travel through the system
  int total_time = travel_times[conveyor_num] + delay;

  // Print the results for the bag
  printf("Bag %d: Conveyor %d, Delay %d, Total Time %d\n", bag_num, conveyor_num, delay, total_time);
}

// Simulate the movement of all the bags through the baggage handling system
void simulate_all_bags() {
  for (int i = 0; i < NUM_BAGS; i++) {
    simulate_bag(i);
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Simulate the movement of all the bags
  simulate_all_bags();

  return 0;
}