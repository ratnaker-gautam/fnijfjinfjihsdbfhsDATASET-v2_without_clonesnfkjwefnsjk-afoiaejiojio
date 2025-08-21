//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: excited
// Buckle up, it's time for an exhilarating airport baggage handling simulation!

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

// Define our airport's conveyor belt system
#define NUM_CONVEYORS 5
#define NUM_BAGS_PER_CONVEYOR 10

// Create our airport's baggage conveyor system
int conveyor_belts[NUM_CONVEYORS][NUM_BAGS_PER_CONVEYOR];

// Initialize our airport's conveyor system with some random baggage
void initialize_conveyor_system() {
  srand(time(NULL));
  for (int i = 0; i < NUM_CONVEYORS; i++) {
    for (int j = 0; j < NUM_BAGS_PER_CONVEYOR; j++) {
      conveyor_belts[i][j] = rand() % 100;
    }
  }
}

// Simulate the movement of baggage through our airport's system
void simulate_baggage_handling() {
  // Loop until all bags have reached their destinations
  while (true) {
    // Move bags from each conveyor belt to the next
    for (int i = 0; i < NUM_CONVEYORS; i++) {
      for (int j = 0; j < NUM_BAGS_PER_CONVEYOR - 1; j++) {
        conveyor_belts[i][j] = conveyor_belts[i][j + 1];
      }
    }

    // Check if any bags have reached their destinations
    for (int i = 0; i < NUM_CONVEYORS; i++) {
      if (conveyor_belts[i][NUM_BAGS_PER_CONVEYOR - 1] == 0) {
        // Bag has reached its destination! Remove it from the system.
        conveyor_belts[i][NUM_BAGS_PER_CONVEYOR - 1] = -1;
      }
    }

    // Check if all bags have reached their destinations
    bool all_bags_delivered = true;
    for (int i = 0; i < NUM_CONVEYORS; i++) {
      if (conveyor_belts[i][NUM_BAGS_PER_CONVEYOR - 1] != -1) {
        all_bags_delivered = false;
        break;
      }
    }

    // If all bags have reached their destinations, stop the simulation
    if (all_bags_delivered) {
      break;
    }
  }
}

// Display the current state of our airport's conveyor system
void display_conveyor_system() {
  printf("Current state of the baggage handling system:\n");
  for (int i = 0; i < NUM_CONVEYORS; i++) {
    printf("Conveyor belt %d: ", i + 1);
    for (int j = 0; j < NUM_BAGS_PER_CONVEYOR; j++) {
      if (conveyor_belts[i][j] == -1) {
        printf("D ");
      } else {
        printf("%d ", conveyor_belts[i][j]);
      }
    }
    printf("\n");
  }
  printf("\n");
}

int main() {
  // Initialize our airport's baggage handling system
  initialize_conveyor_system();

  // Display the initial state of the system
  display_conveyor_system();

  // Simulate the movement of baggage through the system
  simulate_baggage_handling();

  // Display the final state of the system
  display_conveyor_system();

  return 0;
}